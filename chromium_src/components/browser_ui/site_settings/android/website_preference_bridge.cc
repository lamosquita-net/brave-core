/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "base/strings/strcat.h"
#include "components/content_settings/core/common/content_settings_types.h"
#include "components/permissions/permission_manager.h"
#include "third_party/blink/public/common/permissions/permission_utils.h"
#include "url/url_constants.h"

// Must come after all headers that specialize FromJniType() / ToJniType().
#include "components/browser_ui/site_settings/android/site_settings_jni_headers/WebsitePreferenceBridge_jni.h"

// Default is ALLOW
#define BACKGROUND_SYNC \
  AUTOPLAY:             \
  case ContentSettingsType::BACKGROUND_SYNC

// Default is ASK
#define CLIPBOARD_READ_WRITE \
  BRAVE_GOOGLE_SIGN_IN:      \
  case ContentSettingsType::CLIPBOARD_READ_WRITE

#define JNI_WebsitePreferenceBridge_ClearCookieData \
  JNI_WebsitePreferenceBridge_ClearCookieData_ChromiumImpl
// Suppress DEFINE_JNI in included file - we call it ourselves at the end
#pragma push_macro("DEFINE_JNI")
#undef DEFINE_JNI
#define DEFINE_JNI(...)
#include <components/browser_ui/site_settings/android/website_preference_bridge.cc>
#undef DEFINE_JNI
#pragma pop_macro("DEFINE_JNI")
#undef BACKGROUND_SYNC
#undef CLIPBOARD_READ_WRITE
#undef JNI_WebsitePreferenceBridge_ClearCookieData

static void JNI_WebsitePreferenceBridge_ClearCookieData(
    JNIEnv* env,
    const jni_zero::JavaRef<jobject>& jbrowser_context_handle,
    const jni_zero::JavaRef<jstring>& jorigin) {
  JNI_WebsitePreferenceBridge_ClearCookieData_ChromiumImpl(
      env, jbrowser_context_handle, jorigin);

  // FlyWeb A1 PENDING: 1.98.63 also clears the per-site
  // ContentSettingsType::BRAVE_SHIELDS_METADATA website setting here (http and
  // https origins). FlyWeb's ContentSettingsType has no such type (it backs
  // AutoShred in BraveShieldsSettingsService), so there is nothing to clear.
}

DEFINE_JNI(GeolocationSetting)
DEFINE_JNI(WebsitePreferenceBridge)
