/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "chrome/browser/themes/theme_service_factory.h"

// FlyWeb A1: as in 1.98.63, BraveThemeService is not built on Android (see
// brave/browser/themes/sources.gni), so Android keeps Chromium's ThemeService.
#if !BUILDFLAG(IS_LINUX) && !BUILDFLAG(IS_ANDROID)
#include "brave/browser/themes/brave_theme_service.h"

#define BRAVE_THEMESERVICEFACTORY_BUILDSERVICEINSTANCEFOR \
  using ThemeService = BraveThemeService;
#else
// On Linux ThemeServiceAuraLinux derives from BraveThemeService instead.
#define BRAVE_THEMESERVICEFACTORY_BUILDSERVICEINSTANCEFOR
#endif

#include "src/chrome/browser/themes/theme_service_factory.cc"
#undef BRAVE_THEMESERVICEFACTORY_BUILDSERVICEINSTANCEFOR
