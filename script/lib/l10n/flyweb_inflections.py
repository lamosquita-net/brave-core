#!/usr/bin/env python3
# Copyright (c) 2026 lamosquita. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.

"""Rebrands what flyweb_replacements cannot see in translations: the browser's
name glued to other letters, as in Finnish "Braven", Korean "Brave\uc5d0\uc11c",
Zulu "kuBrave" or Czech "Chromu".

The English message decides, so that names of others survive: "Brave" is only
replaced where the English text says FlyWeb, and "Chrome" where it says FlyWeb
and does not mention Chrome or Chromium (Google Chrome, Chrome Web Store...).
ChromeOS, Chromebook, Chromecast and ChromeVox are not inflected forms, so they
are never matched. Brave's own products keep their name where the English
message names them, and only there. Idempotent.
"""

import re

# Languages whose translations are left alone: they do not inflect names and
# flyweb_replacements already covers them.
SKIPPED_LANGS = {'ca', 'es', 'fr', 'it', 'pt'}

# Brave's products and company, also when a suffix follows ("Brave Searchin")
# or when Chinese, Japanese and Korean write them without a space.
_NOT_PRODUCT = (
    r'(?!\s*(?:Wallet|Rewards|News|VPN|Vpn|Search|Talk|Ads|Software|Authors'
    r'|Today|Leo|Origin|Premium|Firewall)'
    '|\\s*(?:\u5e83\u544a|\u30a6\u30a9\u30ec\u30c3\u30c8|\u691c\u7d22|\u30b5\u30fc\u30c1|\u30ea\u30ef\u30fc\u30c9|\u30cb\u30e5\u30fc\u30b9|\u30c8\u30fc\u30af'
    '|\u5e7f\u544a|\u5ee3\u544a|\u641c\u7d22|\u641c\u5c0b|\u65b0\u95fb|\u65b0\u805e|\u94b1\u5305|\u9322\u5305|\u5956\u52b1|\u734e\u52f5'
    '|\uad11\uace0|\uac80\uc0c9|\ub9ac\uc6cc\ub4dc|\ub274\uc2a4|\uc6d4\ub81b|\uc9c0\uac11))')

# Letters, plus the vowel signs of the Indic and South East Asian scripts,
# which \w does not match.
_LETTER = r'(?:[^\W\d_]|[\u0900-\u0dff\u0e00-\u109f\u1780-\u17ff])'
_BRAVE_RE = re.compile(r'Brave' + _NOT_PRODUCT + r'(' + _LETTER + r'*)')
# Without exceptions, for messages whose English text never says "Brave".
_ANY_BRAVE_RE = re.compile(r'Brave(' + _LETTER + r'*)')
# Translators' "Brave Software" for the browser, sometimes with its name too.
_BRAVE_SOFTWARE_RE = re.compile(r'\bBrave\s+Software(?:\s+FlyWeb)?\b')
# One of Brave's products in an English message.
_PRODUCT_RE = re.compile(
    r'\bBrave\s*(?:Wallet|Rewards|News|VPN|Vpn|Search|Talk|Ads|Today|Leo'
    r'|Origin|Premium|Firewall)\b')
_GOOGLE_WALLET_RE = re.compile(r'\b(?:Brave|FlyWeb)(\s+Wallet)(?![A-Za-z])')
_MARKUP_RE = re.compile(r'<ph\b[^>]*/>|<ph\b[^>]*>.*?</ph>|<[^>]*>', re.S)

# "Brave" ends in a vowel (or, read as "Chrome", in m or l) and "FlyWeb" in a
# consonant, so in these languages the suffix changes. Elsewhere it is kept
# as is. A suffix missing here is dropped: "FlyWeb" uninflected is safe.
_BRAVE_SUFFIXES = {
    'cs': {'m': 'em'},
    'eu': {'k': 'ek', 'ko': 'eko', 'ra': 'era', 'ren': 'en', 'ri': 'i'},
    'fi': {
        'a': 'i\xe4', 'ia': 'i\xe4', 'en': 'iin', 'iin': 'iin', 'n': 'in',
        'in': 'in', 'isi': 'isi', 'lla': 'ill\xe4', 'illa': 'ill\xe4',
        'lle': 'ille', 'ille': 'ille', 'lta': 'ilt\xe4', 'ilta': 'ilt\xe4',
        'ssa': 'iss\xe4', 'issa': 'iss\xe4', 'sta': 'ist\xe4', 'ista': 'ist\xe4',
    },
    'hu': {
        'ba': 'be', 'ban': 'ben', 'b\xf3l': 'b\u0151l', 'hoz': 'hez', 'ja': 'je',
        'mal': 'bel', 'nak': 'nek', 'on': 'en', 'ot': 'et', 'ra': 're',
    },
    'az': {'a': '-\u0259'},
    'sv': {'s': 's', 'f\xf6nster': '-f\xf6nster', 'f\xe4rger': '-f\xe4rger'},
}

# Korean particles that depend on the last sound; the rest are kept.
_KOREAN = {
    '\ub97c': '\uc744', '\uac00': '\uc774', '\ub294': '\uc740', '\ub85c': '\uc73c\ub85c',
    '\uc640': '\uacfc', '\ub098': '\uc774\ub098',
}

# Tamil vowel signs and their independent letters.
_TAMIL_VOWELS = {
    '\u0bbe': '\u0b86', '\u0bbf': '\u0b87', '\u0bc0': '\u0b88', '\u0bc1': '\u0b89',
    '\u0bc6': '\u0b8e', '\u0bc8': '\u0b90',
}
_TAMIL_TO = '\u0b95\u0bcd\u0b95\u0bc1'  # dative -kku

# Inflected "Chrome", or "Chromium" used for it.
_CHROME_FORMS = {
    'cs': [(r'Chrom(?:iu|ia|u)', 'FlyWebu'), (r'Chrom(?:i)?em', 'FlyWebem')],
    'hy': [('Chrom[e\u0435](?=-)', 'FlyWeb')],
    'sk': [(r'Chrom(?:iu|u)', 'FlyWebu'), (r'Chrom(?:i)?om', 'FlyWebom')],
    'sl': [(r'Chrom(?=(?:a|u|om|ov' + _LETTER + r'*)(?!\w))', 'FlyWeb')],
}

_OTHER_CHROME_RE = re.compile(r'Chrom(?!e\s?OS|ebook|ecast|eVox)')


def _tamil_suffix(suffix):
    if suffix[0] in '\u0bae\u0bb3' and len(suffix) > 1:  # m, l: end of the old name
        suffix = _TAMIL_VOWELS.get(suffix[1], suffix[1]) + suffix[2:]
        if suffix.startswith('\u0b89' + _TAMIL_TO[:2]):
            suffix = suffix[1:]
    elif suffix.startswith('\u0bb2\u0bcd'):
        suffix = '\u0b87' + suffix
    return '-' + suffix


def _brave_suffix(lang, suffix):
    if not suffix:
        return ''
    if lang == 'ko':
        return _KOREAN.get(suffix, suffix)
    if lang == 'ta':
        return _tamil_suffix(suffix)
    if lang in _BRAVE_SUFFIXES:
        return _BRAVE_SUFFIXES[lang].get(suffix, '')
    return suffix


def flyweb_rebrand_inflected(lang, english, text):
    """Rebrands the names left in a translation into lang of the (already
    rebranded) English message."""
    english = _MARKUP_RE.sub(' ', english)
    if re.search(r'\bGoogle\s+Wallet\b', english):
        # The replacements only know it with a plain space.
        text = _GOOGLE_WALLET_RE.sub(r'Google\1', text)
    lang = lang.split('-')[0]
    if 'FlyWeb' not in english:
        return text
    mixed = 'Brave' in english
    if not mixed:
        text = _BRAVE_SOFTWARE_RE.sub('FlyWeb', text)
    if lang in SKIPPED_LANGS:
        return text if mixed else re.sub(r'\bBrave\b', 'FlyWeb', text)

    def brave(m):
        if mixed and not m.group(1):
            return m.group(0)  # may be the other Brave of the message
        if m.group(1)[:1].isupper():
            return 'FlyWeb' + m.group(1)  # another word: "BraveVPN"
        return 'FlyWeb' + _brave_suffix(lang, m.group(1))

    text = (_BRAVE_RE if mixed else _ANY_BRAVE_RE).sub(brave, text)
    if not _OTHER_CHROME_RE.search(english):
        for (pattern, to) in _CHROME_FORMS.get(lang, []):
            tail = '' if '(?=' in pattern else r'(?!\w)'
            text = re.sub(r'(?<!\w)' + pattern + tail, to, text)
    return text


def flyweb_restore_brave(english, text):
    """Gives their name back to Brave's products in the translation of the
    (already rebranded) English message. flyweb_replacements keeps them by
    their literal English form ("Brave Rewards"), but translations say
    "Recompensas de Brave".

    Only where every name in the English message is one of those products: if
    it also says FlyWeb, the translation does not tell which is which."""
    english = _MARKUP_RE.sub(' ', english)
    names = len(_PRODUCT_RE.findall(english))
    if ('FlyWeb' in english or not names or names != english.count('Brave')
            or len(re.findall('FlyWeb|Brave', text)) > names):
        return text
    return text.replace('FlyWeb', 'Brave')
