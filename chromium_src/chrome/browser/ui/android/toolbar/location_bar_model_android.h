/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef BRAVE_CHROMIUM_SRC_CHROME_BROWSER_UI_ANDROID_TOOLBAR_LOCATION_BAR_MODEL_ANDROID_H_
#define BRAVE_CHROMIUM_SRC_CHROME_BROWSER_UI_ANDROID_TOOLBAR_LOCATION_BAR_MODEL_ANDROID_H_

#include <string>

#include "base/strings/string_util.h"
#include "chrome/browser/ui/toolbar/chrome_location_bar_model_delegate.h"
#include "url/gurl.h"

// FlyWeb A1: FlyWeb's BraveLocationBarModelDelegate derives from the
// desktop-only BrowserLocationBarModelDelegate (needs a TabStripModel and is
// only built with toolkit_views), so it cannot be the base of
// LocationBarModelAndroid as in 1.98.63. Use this Android-only delegate that
// keeps the same location bar formatting (chrome:// shown as flyweb://, as in
// BraveLocationBarModelDelegate::FormattedStringFromURL on desktop).
class FlyWebAndroidLocationBarModelDelegate
    : public ChromeLocationBarModelDelegate {
 public:
  FlyWebAndroidLocationBarModelDelegate() = default;
  ~FlyWebAndroidLocationBarModelDelegate() override = default;

  std::u16string FormattedStringWithEquivalentMeaning(
      const GURL& url,
      const std::u16string& formatted_url) const override;
};

inline std::u16string
FlyWebAndroidLocationBarModelDelegate::FormattedStringWithEquivalentMeaning(
    const GURL& url,
    const std::u16string& formatted_url) const {
  std::u16string new_formatted_url =
      ChromeLocationBarModelDelegate::FormattedStringWithEquivalentMeaning(
          url, formatted_url);
  if (url.SchemeIs("chrome")) {
    base::ReplaceFirstSubstringAfterOffset(&new_formatted_url, 0, u"chrome://",
                                           u"flyweb://");
  }
  return new_formatted_url;
}

#define ChromeLocationBarModelDelegate FlyWebAndroidLocationBarModelDelegate

#include <chrome/browser/ui/android/toolbar/location_bar_model_android.h>  // IWYU pragma: export

#undef ChromeLocationBarModelDelegate

#endif  // BRAVE_CHROMIUM_SRC_CHROME_BROWSER_UI_ANDROID_TOOLBAR_LOCATION_BAR_MODEL_ANDROID_H_
