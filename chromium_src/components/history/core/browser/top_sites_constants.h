/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef BRAVE_CHROMIUM_SRC_COMPONENTS_HISTORY_CORE_BROWSER_TOP_SITES_CONSTANTS_H_
#define BRAVE_CHROMIUM_SRC_COMPONENTS_HISTORY_CORE_BROWSER_TOP_SITES_CONSTANTS_H_

#include "build/build_config.h"

// Needs 12 items for our NTP top site tiles.
// FlyWeb A1: 15 on Android, as in brave-core 1.98.63 (a 4x4 grid minus the
// plus button).
#if BUILDFLAG(IS_ANDROID)
#define kTopSitesNumber \
  kTopSitesNumber = 15; \
  static constexpr size_t kTopSitesNumber_Unused
#else
#define kTopSitesNumber \
  kTopSitesNumber = 12; \
  static constexpr size_t kTopSitesNumber_Unused
#endif


#include "src/components/history/core/browser/top_sites_constants.h"  // IWYU pragma: export

#undef kTopSitesNumber

#endif  // BRAVE_CHROMIUM_SRC_COMPONENTS_HISTORY_CORE_BROWSER_TOP_SITES_CONSTANTS_H_
