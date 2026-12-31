#!/usr/bin/env python3
# Copyright (c) 2026 lamosquita. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.

"""Run from script/: python3 -m unittest lib.l10n.flyweb_inflections_test"""

import unittest

from lib.l10n.flyweb_inflections import flyweb_rebrand_inflected


class FlywebInflectionsTest(unittest.TestCase):

    def check(self, lang, english, text, expected):
        result = flyweb_rebrand_inflected(lang, english, text)
        self.assertEqual(result, expected)
        self.assertEqual(flyweb_rebrand_inflected(lang, english, result),
                         expected)

    def test_inflected(self):
        for lang, text, expected in (
            ('fi', 'Bravessa, Braven', 'FlyWebiss\xe4, FlyWebin'),
            ('hu', 'Braveban', 'FlyWebben'),
            ('hr', 'u Braveu', 'u FlyWebu'),
            ('cs', 'v\xa0Chromu, s\xa0Bravem', 'v\xa0FlyWebu, s\xa0FlyWebem'),
            ('sl', 'v Chromovih nastavitvah', 'v FlyWebovih nastavitvah'),
            ('ko', 'Brave\ub97c Brave\uc5d0\uc11c', 'FlyWeb\uc744 FlyWeb\uc5d0\uc11c'),
            ('ta', 'Brave\u0bae\u0bbf\u0bb2\u0bcd', 'FlyWeb-\u0b87\u0bb2\u0bcd'),
            ('zu', 'kuBrave', 'kuFlyWeb'),
            ('fi', 'Bravexyz', 'FlyWeb'),
        ):
            self.check(lang, 'Open in FlyWeb', text, expected)

    def test_names_of_others(self):
        for lang, english, text in (
            ('cs', 'FlyWeb imports from Google Chrome', 'z\xa0Google Chromu'),
            ('cs', 'Sign in to Google', 'v\xa0Chromu'),
            ('ja', 'FlyWeb ad', 'Brave\u5e83\u544a'),
            ('fi', 'FlyWeb and Brave Search', 'Brave Searchin'),
            ('es', 'Open in FlyWeb', 'Braves'),
        ):
            self.check(lang, english, text, text)

    def test_chromeos_in_english(self):
        self.check('cs', 'Opens in FlyWeb. FlyWeb and ChromeOS notice',
                   'v\xa0Chromu. FlyWeb a ChromeOS',
                   'v\xa0FlyWebu. FlyWeb a ChromeOS')

    def test_google_wallet(self):
        self.check('fr', 'Open Google Wallet', 'Ouvrir Brave\xa0Wallet',
                   'Ouvrir Google\xa0Wallet')
        self.check('fr', 'Open Brave Wallet', 'Ouvrir Brave\xa0Wallet',
                   'Ouvrir Brave\xa0Wallet')


if __name__ == '__main__':
    unittest.main()
