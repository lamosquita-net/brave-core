/* Copyright (c) 2018 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "chrome/common/channel_info.h"

#include <string_view>

#include "base/environment.h"
#include "base/strings/strcat.h"
#include "base/strings/string_util.h"
#include "brave/common/brave_channel_info_posix.h"
#include "build/build_config.h"
#include "components/version_info/version_info.h"

namespace chrome {

std::string GetChannelName(WithExtendedStable with_extended_stable) {
  std::string modifier;
  brave::GetChannelImpl(&modifier, nullptr);
  return modifier;
}

std::string GetChannelSuffixForDataDir() {
  return std::string();
}

#if BUILDFLAG(IS_LINUX)
std::string GetChannelSuffixForExtraFlagsEnvVarName() {
#if defined(OFFICIAL_BUILD)
  version_info::Channel product_channel(chrome::GetChannel());
  switch (product_channel) {
    case version_info::Channel::DEV:
      return "_DEV";
    case version_info::Channel::BETA:
      return "_BETA";
    case version_info::Channel::CANARY:
      return "_NIGHTLY";
    case version_info::Channel::STABLE:
      return "_STABLE";
    default:
      return std::string();
  }
#else   // defined(OFFICIAL_BUILD)
  const char* const channel_name = getenv("CHROME_VERSION_EXTRA");
  return channel_name
             ? base::StrCat(
                   {"_", base::ToUpperASCII(std::string_view(channel_name))})
             : std::string();
#endif  // defined(OFFICIAL_BUILD)
}
#endif  // BUILDFLAG(IS_LINUX)

#if BUILDFLAG(IS_LINUX)
// FlyWeb: the .desktop name gives the window class (WM_CLASS «flyweb» /
// «Flyweb») and is what xdg-settings is asked about; it must match the
// package (flyweb.desktop, StartupWMClass=flyweb). Other channels:
// flyweb-<channel>.desktop.
std::string GetDesktopName(base::Environment* env) {
  if (auto brave_snap = env->GetVar("BRAVE_SNAP");
      brave_snap && *brave_snap == "1") {
    return "brave.desktop";
  }
#if defined(OFFICIAL_BUILD)
  version_info::Channel product_channel(chrome::GetChannel());
  switch (product_channel) {
    case version_info::Channel::DEV:
      return "flyweb-dev.desktop";
    case version_info::Channel::BETA:
      return "flyweb-beta.desktop";
    case version_info::Channel::CANARY:
      return "flyweb-nightly.desktop";
    default:
      return "flyweb.desktop";
  }
#else  // defined(OFFICIAL_BUILD)
  // Allow $CHROME_DESKTOP to override the built-in value, so that development
  // versions can set themselves as the default without interfering with
  // non-official, packaged versions using the built-in value.
  if (std::string name = env->GetVar("CHROME_DESKTOP").value_or(std::string());
      !name.empty()) {
    return name;
  }
  return "flyweb.desktop";
#endif
}
#endif  // BUILDFLAG(IS_LINUX)

version_info::Channel GetChannel() {
  return brave::GetChannelImpl(nullptr, nullptr);
}

bool IsExtendedStableChannel() {
  // No extended stable channel for Brave.
  return false;
}

}  // namespace chrome
