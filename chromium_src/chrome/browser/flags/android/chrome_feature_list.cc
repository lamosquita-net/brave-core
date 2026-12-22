/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "brave/browser/android/safe_browsing/features.h"
#include "brave/browser/android/youtube_script_injector/features.h"
#include "brave/browser/brave_browser_features.h"


#include "brave/components/brave_shields/core/common/features.h"
#include "brave/components/debounce/core/common/features.h"
#include "brave/components/google_sign_in_permission/features.h"
#include "brave/components/request_otr/common/features.h"
#include "brave/components/webcompat/features.h"  // FlyWeb A1: our path
#include "net/base/features.h"
#include "third_party/blink/public/common/features.h"






// CHROMIUM_SRC_INTERNAL_USE
// FlyWeb: there is no AI chat.
#define BRAVE_AI_CHAT_FLAGS


// FlyWeb: there are no Brave Ads.
// CHROMIUM_SRC_INTERNAL_USE
#define BRAVE_NEW_TAB_PAGE_AD_FLAG


// FlyWeb A1: no Web Discovery, VPN or email aliases.
// CHROMIUM_SRC_INTERNAL_USE
#define BRAVE_WEB_DISCOVERY_FLAG
// CHROMIUM_SRC_INTERNAL_USE
#define BRAVE_VPN_FLAG
// CHROMIUM_SRC_INTERNAL_USE
#define EMAIL_ALIASES_FLAG

// clang-format off
#define kForceWebContentsDarkMode kForceWebContentsDarkMode,                   \
    BRAVE_AI_CHAT_FLAGS                                                        \
    BRAVE_NEW_TAB_PAGE_AD_FLAG                                                 \
    BRAVE_WEB_DISCOVERY_FLAG                                                   \
    BRAVE_VPN_FLAG                                                             \
    EMAIL_ALIASES_FLAG                                                         \
    &download::features::kParallelDownloading,                                 \
    &preferences::features::kBraveBackgroundVideoPlayback,                     \
    &preferences::features::kBravePictureInPictureForYouTubeVideos,            \
    &request_otr::features::kBraveRequestOTRTab,                               \
    &safe_browsing::features::kBraveAndroidSafeBrowsing,                       \
    &debounce::features::kBraveDebounce,                                       \
    &webcompat::features::kBraveWebcompatExceptionsService,                    \
    &net::features::kBraveHttpsByDefault,                                      \
    &net::features::kBraveFallbackDoHProvider,                                 \
    &google_sign_in_permission::features::kBraveGoogleSignInPermission,        \
    &net::features::kBraveForgetFirstPartyStorage,                             \
    &brave_shields::features::kBraveShowStrictFingerprintingMode,              \
    &brave_shields::features::kBlockAllCookiesToggle,                          \
    &brave_shields::features::kBraveShieldsElementPicker,                      \
    &features::kBraveAndroidDynamicColorsByDefault,                            \
    &features::kBraveFreshNtpAfterIdleExperiment,                              \
    &brave_shields::features::kBraveShredFeature,                              \
    &features::kBraveCustomSearchEngines,                                      \
    &features::kBraveAndroidTabGroupsSettings

// clang-format on

#include <chrome/browser/flags/android/chrome_feature_list.cc>
#undef kForceWebContentsDarkMode
#undef BRAVE_AI_CHAT_FLAGS
#undef BRAVE_NEW_TAB_PAGE_AD_FLAG
#undef BRAVE_WEB_DISCOVERY_FLAG
#undef BRAVE_VPN_FLAG
#undef EMAIL_ALIASES_FLAG
