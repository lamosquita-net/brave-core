#!/usr/bin/env python3
# Copyright (c) 2026 lamosquita. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.

"""Run from script/: python3 -m unittest lib.l10n.flyweb_inflections_test"""

import unittest

from lib.l10n.flyweb_inflections import (flyweb_rebrand_inflected,
                                        flyweb_restore_brave)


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

    def test_no_brave_where_english_says_flyweb(self):
        for lang, english, text, expected in (
            ('ja', 'FlyWeb ad', 'Brave\u5e83\u544a', 'FlyWeb\u5e83\u544a'),
            ('pa', 'Used in FlyWeb search', 'Brave Search', 'FlyWeb Search'),
            ('cs', "FlyWeb's VPN", 's\xedt\u011b Brave VPN',
             's\xedt\u011b FlyWeb VPN'),
            ('cs', "FlyWeb's VPN", 'BraveVPN', 'FlyWebVPN'),
            ('pt-BR', 'Welcome to FlyWeb', 'Bem-vindo ao Brave Software FlyWeb',
             'Bem-vindo ao FlyWeb'),
            ('es', 'FlyWeb wallet', 'Brave Wallet', 'FlyWeb Wallet'),
        ):
            self.check(lang, english, text, expected)

    def test_brave_products(self):
        for english, text, expected in (
            ('Use Brave Rewards', 'Usar Recompensas de FlyWeb',
             'Usar Recompensas de Brave'),
            ('Ask Brave Search', 'Ricerca FlyWeb', 'Ricerca Brave'),
            ('Locked by BraveVPN', 'La VPN de FlyWeb', 'La VPN de Brave'),
            ('Use Brave\nLeo', 'Leo de FlyWeb', 'Leo de Brave'),
            # Which is which?
            ('Brave Rewards, from FlyWeb', 'FlyWeb, Recompensas de FlyWeb',
             'FlyWeb, Recompensas de FlyWeb'),
            ('Use Brave Leo', 'Leo de FlyWeb, en FlyWeb',
             'Leo de FlyWeb, en FlyWeb'),
            ('Open in FlyWeb', 'Abrir en FlyWeb', 'Abrir en FlyWeb'),
            ('Rewards', 'Recompensas de FlyWeb', 'Recompensas de FlyWeb'),
        ):
            result = flyweb_restore_brave(english, text)
            self.assertEqual(result, expected)
            self.assertEqual(flyweb_restore_brave(english, result), expected)


if __name__ == '__main__':
    unittest.main()
