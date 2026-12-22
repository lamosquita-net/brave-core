/* Copyright (c) 2023 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "base/feature_override.h"
#include "build/build_config.h"

#include "src/components/omnibox/common/omnibox_features.cc"

namespace omnibox {

OVERRIDE_FEATURE_DEFAULT_STATES({{
    // No warm-up connection to the search provider.
    {kAblateSearchProviderWarmup, base::FEATURE_ENABLED_BY_DEFAULT},
    {kMlUrlScoring, base::FEATURE_DISABLED_BY_DEFAULT},
    {kRichAutocompletion, base::FEATURE_DISABLED_BY_DEFAULT},
    {kStarterPackExpansion, base::FEATURE_DISABLED_BY_DEFAULT},
#if BUILDFLAG(IS_ANDROID)
    // FlyWeb A1: keep the omnibox look of brave-core 1.98.63 on Android.
    {kOmniboxMobileParityUpdateV2, base::FEATURE_DISABLED_BY_DEFAULT},
#endif
}});


BASE_FEATURE(kOmniboxTabSwitchByDefault,
             "OmniboxTabSwitchByDefault",
             base::FEATURE_DISABLED_BY_DEFAULT);

}  // namespace omnibox
