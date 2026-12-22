/* Copyright (c) 2026 lamosquita. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "src/components/security_interstitials/core/features.cc"

#include "build/build_config.h"

// FlyWeb A1: on Android the HTTPS-First warning is a full page, not a dialog,
// as in brave-core 1.98.63 and on desktop. The whole override is Android-only
// so the desktop object stays the same.
#if BUILDFLAG(IS_ANDROID)
#include "base/feature_override.h"

namespace security_interstitials::features {

OVERRIDE_FEATURE_DEFAULT_STATES({{
    {kHttpsFirstDialogUi, base::FEATURE_DISABLED_BY_DEFAULT},
}});

}  // namespace security_interstitials::features
#endif  // BUILDFLAG(IS_ANDROID)
