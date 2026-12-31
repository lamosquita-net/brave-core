/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

// Chromium 156 privacy plugin (settings-privacy-page-index): as in Brave
// 1.98, hide the privacy guide promo and add the site settings subpages
// FlyWeb keeps (autoplay, Google sign-in, Shields status) as views. There is
// no data collection card: its only switch was the one for crash reports, and
// FlyWeb never uploads them. Chromium's auto-verify (anti-abuse) view goes
// with its route (brave_routes.ts).
//
// Every view of a privacy child route must carry slot="view" and a
// route-path equal to the route's path: getViewIdsForRoute_() looks the view
// up by route-path and asserts that it exists before calling switchViews().

import '../settings_page/settings_section.js'
import '../site_settings/site_settings_autoplay.js'
import '../site_settings/site_settings_google.js'
import '../site_settings/site_settings_shields.js'

import {
  html,
  RegisterPolymerPrototypeModification,
  RegisterPolymerTemplateModifications
} from 'chrome://resources/brave/polymer_overriding.js'

import {loadTimeData} from '../i18n_setup.js'
import {ContentSettingsTypes} from '../site_settings/constants.js'

RegisterPolymerPrototypeModification({
  'settings-privacy-page-index': (prototype) => {
    const oldGetDefaultViews = prototype.getDefaultViews_
    prototype.getDefaultViews_ = function () {
      return oldGetDefaultViews.call(this)
        // Hide the privacy guide promo view.
        .filter((v: string) => v !== 'privacyGuidePromo')
    }
  }
})

RegisterPolymerTemplateModifications({
  'settings-privacy-page-index': (templateContent) => {
    const viewManager = templateContent.querySelector('#viewManager')
    if (!viewManager) {
      console.error(
        '[Settings] Missing view manager on settings-privacy-page-index')
      return
    }

    // Hide the privacy guide promo
    const privacyGuidePromoTemplate = templateContent.querySelector(
      'template[is=dom-if][if="[[isPrivacyGuideAvailable]]"]')
    if (privacyGuidePromoTemplate) {
      privacyGuidePromoTemplate.remove()
    } else {
      console.error('[Settings] Missing privacyGuidePromoTemplate')
    }

    // FlyWeb: the route of this view is deleted in brave_routes.ts (Private
    // State Tokens are off), so drop the view as well: in search mode
    // renderView_() would still stamp it.
    let antiAbuseRemoved = false
    for (const t of templateContent.querySelectorAll('template[is=dom-if]')) {
      if (t.content.querySelector('settings-anti-abuse-page')) {
        t.remove()
        antiAbuseRemoved = true
      }
    }
    if (!antiAbuseRemoved) {
      console.error('[Settings] Missing settings-anti-abuse-page template')
    }

    // FlyWeb: Brave's site settings subpages, as in Brave 1.98 (not the
    // localhost access one, whose permission is gone).
    if (loadTimeData.getBoolean('isGoogleSignInFeatureEnabled')) {
      viewManager.appendChild(html`
        <template is="dom-if" if="[[renderView_(
            routes_.SITE_SETTINGS_GOOGLE_SIGN_IN, currentRoute,
            inSearchMode)]]" update-when-false>
          <site-settings-google-page
              id="${ContentSettingsTypes.GOOGLE_SIGN_IN}"
              route-path$="[[routes_.SITE_SETTINGS_GOOGLE_SIGN_IN.path]]"
              data-parent-view-id="privacy"
              slot="view">
          </site-settings-google-page>
        </template>
      `)
    }
    viewManager.appendChild(html`
      <template is="dom-if" if="[[renderView_(
          routes_.SITE_SETTINGS_SHIELDS_STATUS, currentRoute,
          inSearchMode)]]" update-when-false>
        <site-settings-shields-page
            id="${ContentSettingsTypes.BRAVE_SHIELDS}"
            route-path$="[[routes_.SITE_SETTINGS_SHIELDS_STATUS.path]]"
            data-parent-view-id="privacy"
            slot="view">
        </site-settings-shields-page>
      </template>
    `)

    viewManager.appendChild(html`
      <template is="dom-if" if="[[renderView_(
          routes_.SITE_SETTINGS_AUTOPLAY, currentRoute,
          inSearchMode)]]" update-when-false>
        <site-settings-autoplay-page
            id="${ContentSettingsTypes.AUTOPLAY}"
            route-path$="[[routes_.SITE_SETTINGS_AUTOPLAY.path]]"
            data-parent-view-id="privacy"
            slot="view">
        </site-settings-autoplay-page>
      </template>
    `)
  }
})
