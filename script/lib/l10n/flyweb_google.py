#!/usr/bin/env python3
# Copyright (c) 2026 lamosquita. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.

"""Gives Google's name back to translations.

branding_replacements turns every "Google" into the browser's name, and
fixup_replacements restores Google's products by their literal English form
("Brave Drive"). Translations order and inflect those names differently
("Disku Google", "IA de Google"), so they were left saying FlyWeb, even about
who receives the user's data.

Here the English message decides (Google stays where it says Google) and
Chromium's own translation tells which of the names was Google's and how it is
inflected. Without it (Brave's own strings) only the clear cases are restored.
"""

import html
import os
import re
import subprocess
from collections import Counter

import lxml.etree  # pylint: disable=import-error

_MARKUP_RE = re.compile(r'<ph\b[^>]*/>|<ph\b[^>]*>.*?</ph>|<[^>]*>', re.S)

# Safe Browsing goes to Google through FlyWeb's proxy on desktop and straight
# to Google on Android: its wording is pending a decision, leave it alone.
_PENDING_RE = re.compile(r'Google\s+Safe\s+Browsing')

# The sync passphrase is FlyWeb's, even where Chromium's translators call it
# Google's: in these messages only Google's products are restored.
_PASSPHRASE_RE = re.compile(r'\bpassphrase\b')

# Letters that can be glued to a name as its inflection. Not Chinese, Japanese
# or the South East Asian scripts, which do not put spaces between words.
_L = (r'(?:[^\W\d_\u0e00-\u109f\u1780-\u17ff\u3040-\u30ff\u3400-\u9fff]'
      r'|[\u0900-\u0dff])*')
_ORIGINAL_RE = re.compile(
    _L + r'(?:(?P<google>Google(?!\sChrome(?!\s?OS|book|cast|Vox)))'
    r'|Google\sChrome|Chromium|Chrome(?!\s?OS|book|cast|Vox)'
    r'|\u0915\u094d\u0930\u094b\u092e\u093f\u092f\u092e'
    r'|Chrom(?=(?:i?u|i?a|i?em|i?om|ov\w*)(?!\w)))' + _L)
# The Tamil and Azerbaijani suffixes flyweb_inflections adds with a hyphen are
# part of the name.
_CURRENT_RE = re.compile(
    _L + r'(?:(?P<google>Google)|FlyWeb|Brave)' + _L +
    r'(?:-[\u0b80-\u0bff]+|-\u0259(?!\w))?')


def _plain(text):
    return _MARKUP_RE.sub(' ', text)


def _skeleton(regex, text):
    """The text without the names, to compare two texts."""
    text = regex.sub('\0', html.unescape(text))
    text = text.replace('chrome://', 'flyweb://').replace(' />', '/>')
    return ' '.join(text.split())


def _kept(english, original_english):
    """[bool] for each Google in Chromium's English: does ours keep it?, and
    the words that follow the kept ones; or None if they do not match."""
    original_english = _plain(original_english)
    old = list(_ORIGINAL_RE.finditer(original_english))
    new = list(_CURRENT_RE.finditer(_plain(english)))
    if len(old) != len(new):
        return None
    kept, products = [], Counter()
    for o, n in zip(old, new):
        if o.group('google'):
            kept.append(bool(n.group('google')))
            word = re.match(r'\s+(\w+)', original_english[o.end():])
            if kept[-1] and word:
                products[word.group(1)] += 1
    return kept, products


def _from_original(english, text, original_english, original_text):
    match = _kept(english, original_english)
    if not match:
        return None
    kept, products = match
    # A slightly different wording (another Chromium version) will do if every
    # Google stays: the names are then only told from Chrome by their order.
    if not all(kept) and _skeleton(_CURRENT_RE, text) != _skeleton(
            _ORIGINAL_RE, original_text):
        return None
    old = list(_ORIGINAL_RE.finditer(original_text))
    new = list(_CURRENT_RE.finditer(text))
    if len(old) != len(new):
        return None
    googles = [i for i, o in enumerate(old) if o.group('google')]
    if all(kept) and not (len(googles) > len(kept)
                          and _PASSPHRASE_RE.search(english)):
        restore = googles
    elif not any(kept):
        restore = []
    else:
        # Some Google became FlyWeb in English too ("Google Account"): find
        # the others by their product, or else by their position.
        near = r'(?:%s)' % '|'.join(map(re.escape, products))
        restore = [
            i for i in googles
            if products and (
                re.match(r'\s+' + near, original_text[old[i].end():]) or
                re.search(r'(?<!\w)' + near + r'\w*\s+(?:\w{1,3}\s+)?$',
                          original_text[:old[i].start()]))]
        if len(restore) != sum(kept):
            if len(googles) != len(kept):
                return None
            restore = [i for i, k in zip(googles, kept) if k]
    out, pos = [], 0
    for i, n in enumerate(new):
        if i in restore and not n.group('google'):
            out += [text[pos:n.start()], old[i].group(0)]
            pos = n.end()
    return ''.join(out) + text[pos:]


def _from_english(english, text):
    if 'FlyWeb' not in english and 'Brave' not in english:
        return re.sub(r'FlyWeb' + _L, 'Google', text)
    products = set(re.findall(r'\bGoogle\s+([A-Z]\w+)', english))
    if not products:
        return text
    return re.sub(r'\b(?:FlyWeb|Brave)(?=\s+(?:%s)(?![A-Za-z]))' %
                  '|'.join(sorted(products)), 'Google', text)


def flyweb_restore_google(english, text, original=None):
    """Returns the translation text of the (already rebranded) English message
    with Google's name back. original: Chromium's (English, translation)."""
    plain = _plain(english)
    if (not re.search(r'\bGoogle\b', plain) or _PENDING_RE.search(plain)
            or not re.search('FlyWeb|Brave', text)):
        return text
    if original and original[1] is not None:
        result = _from_original(english, text, *original)
        if result is not None:
            return result
    return _from_english(plain, text)


class ChromiumStrings:
    """Chromium's messages and translations, read from its git HEAD:
    updateBranding overwrites the files in the working tree."""

    def __init__(self, src_root):
        self._src_root = src_root

    def _read(self, paths):
        paths = [os.path.normpath(p) for p in paths]
        out = subprocess.run(
            ['git', '-c', 'safe.directory=*', '-C', self._src_root,
             'cat-file', '--batch'],
            input=''.join(f'HEAD:{p}\n' for p in paths).encode(),
            stdout=subprocess.PIPE, check=True).stdout
        files, pos = [], 0
        for _ in paths:
            end = out.index(b'\n', pos)
            header = out[pos:end].split()
            if header[-1] == b'missing':
                files.append(None)
                pos = end + 1
            else:
                size = int(header[2])
                files.append(out[end + 1:end + 1 + size])
                pos = end + size + 2
        return files

    def _messages(self, path, fingerprint, messages, count):
        content = self._read([path])[0]
        if not content:
            return None
        root = lxml.etree.fromstring(
            content, lxml.etree.XMLParser(resolve_entities=False,
                                          remove_comments=True))
        for elem in root.iter('message'):
            name = elem.get('name')
            count[name] += 1
            messages[(name, count[name])] = (
                (elem.text or '') + ''.join(
                    lxml.etree.tostring(c, encoding='unicode') for c in elem),
                fingerprint(elem))
        for part in root.iter('part'):
            self._messages(
                os.path.join(os.path.dirname(path), part.get('file')),
                fingerprint, messages, count)
        return root

    def load(self, grd, fingerprint):
        """({(name, nth): (English, fingerprint)},
        {lang: {fingerprint: translation}}) of a .grd, relative to src/."""
        messages = {}
        root = self._messages(grd, fingerprint, messages, Counter())
        if root is None:
            return {}, {}
        xtbs = [(f.get('lang'), os.path.join(os.path.dirname(grd),
                                             f.get('path')))
                for f in root.iter('file')
                if f.get('path', '').endswith('.xtb')]
        contents = self._read([p for _, p in xtbs]) if xtbs else []
        return messages, {
            lang: dict(re.findall(
                r'<translation id="(\d+)"[^>]*>(.*?)</translation>',
                (content or b'').decode('utf-8'), re.S))
            for (lang, _), content in zip(xtbs, contents)}
