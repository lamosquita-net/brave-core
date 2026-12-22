/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "src/components/safe_browsing/core/common/features.cc"

#include "base/feature_override.h"
#include "build/build_config.h"

namespace safe_browsing {

OVERRIDE_FEATURE_DEFAULT_STATES({{
    // Antivirus telemetry about downloads sent to Google.
    {kAntivirusTelemetryForDownloads, base::FEATURE_DISABLED_BY_DEFAULT},
    {kClientSideDetectionClipboardCopyApi, base::FEATURE_DISABLED_BY_DEFAULT},
    {kGooglePlayProtectInApkTelemetry, base::FEATURE_DISABLED_BY_DEFAULT},
    // Telemetry about notifications sent to Google.
    {kNotificationTelemetry, base::FEATURE_DISABLED_BY_DEFAULT},
#if BUILDFLAG(IS_ANDROID)
    // FlyWeb A1: no Google "Enhanced protection" synced across devices. On
    // Android this shows an "Enhanced protection is off / Turn on" message
    // whenever the Safe Browsing pref changes (it does on the first run),
    // stacked under other messages such as "Save password?".
    {kEsbAsASyncedSetting, base::FEATURE_DISABLED_BY_DEFAULT},
#endif
}});


}  // namespace safe_browsing
