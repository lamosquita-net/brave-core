#!/usr/bin/env python3
# Copyright (c) 2026 lamosquita. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.

"""Run from script/: python3 -m unittest lib.l10n.flyweb_google_test"""

import unittest

from lib.l10n.flyweb_google import flyweb_restore_google


class FlywebGoogleTest(unittest.TestCase):

    def check(self, english, text, expected, original=None):
        result = flyweb_restore_google(english, text, original)
        self.assertEqual(result, expected)
        self.assertEqual(flyweb_restore_google(english, result, original),
                         expected)

    def test_only_google(self):
        self.check('Sends URLs to Google', 'Env\xeda a FlyWeb las URL',
                   'Env\xeda a Google las URL',
                   ('Sends URLs to Google', 'Env\xeda a Google las URL'))

    def test_inflection_comes_from_chromium(self):
        self.check('Google Drive, from FlyWeb',
                   'FlyWebin Drive, FlyWebist\xe4',
                   'Googlen Drive, FlyWebist\xe4',
                   ('Google Drive, from Chrome',
                    'Googlen Drive, Chromesta'))
        self.check('Saved to FlyWeb, not to Google Wallet',
                   'do Pen\u011b\u017eenky FlyWeb. Do FlyWebu',
                   'do Pen\u011b\u017eenky Google. Do FlyWebu',
                   ('Saved to Chrome, not to Google Wallet',
                    'do Pen\u011b\u017eenky Google. Do Chromu'))

    def test_some_google_became_flyweb(self):
        # By product, whatever the order.
        self.check('In Google Wallet, for FlyWeb products',
                   'Produits FlyWeb, dans FlyWeb\xa0Wallet',
                   'Produits FlyWeb, dans Google\xa0Wallet',
                   ('In Google Wallet, for Google products',
                    'Produits Google, dans Google\xa0Wallet'))

    def test_safe_browsing_is_googles(self):
        self.check('FlyWeb protects you with Google Safe Browsing',
                   'FlyWeb te protege con Navegaci\xf3n segura de FlyWeb',
                   'FlyWeb te protege con Navegaci\xf3n segura de Google',
                   ('Chrome protects you with Google Safe Browsing',
                    'Chrome te protege con Navegaci\xf3n segura de Google'))

    def test_sync_passphrase_is_not_googles(self):
        self.check('Your sync passphrase, not Google Pay',
                   'Tu contrase\xf1a de FlyWeb, no Google Pay',
                   'Tu contrase\xf1a de FlyWeb, no Google Pay',
                   ('Your sync passphrase, not Google Pay',
                    'Tu contrase\xf1a de Google, no Google Pay'))

    def test_untouched(self):
        text = 'Tu cuenta de FlyWeb'
        self.check('Your FlyWeb account', text, text,
                   ('Your Google account', 'Tu cuenta de Google'))

    def test_without_chromium(self):
        self.check('Learn how to use Google Drive', 'Usar Drive de FlyWeb',
                   'Usar Drive de Google')
        self.check('FlyWeb and Google Wallet', 'FlyWeb y FlyWeb\xa0Wallet',
                   'FlyWeb y Google\xa0Wallet')
        self.check('FlyWeb and Google Wallet', 'FlyWeb y Cartera FlyWeb',
                   'FlyWeb y Cartera FlyWeb')


if __name__ == '__main__':
    unittest.main()
