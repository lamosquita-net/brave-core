/* Copyright (c) 2026 lamosquita. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "brave/browser/android/safe_browsing/local_lists.h"

#include <string_view>

#include "base/time/time.h"
#include "brave/browser/safebrowsing/buildflags.h"
#include "components/safe_browsing/core/browser/db/sb_protocol_manager_util.h"
#include "testing/gtest/include/gtest/gtest.h"

namespace safe_browsing {

// A port that loses the build argument leaves Safe Browsing without a server.
// The key is not in the app: FlyWeb's server adds it.
TEST(FlyWebLocalListsTest, HasServer) {
  EXPECT_FALSE(std::string_view(BUILDFLAG(SAFEBROWSING_ENDPOINT)).empty());
}

// Google refuses the Android lists to FlyWeb; the desktop Linux ones work.
TEST(FlyWebLocalListsTest, AsksForDesktopLists) {
  EXPECT_EQ(LINUX_PLATFORM, GetUrlSocEngId().platform_type());
  EXPECT_EQ(LINUX_PLATFORM, GetUrlMalwareId().platform_type());
}

TEST(FlyWebLocalListsTest, State) {
  const base::Time now = base::Time::Now();
  StoreStateMap states;
  EXPECT_EQ(LocalListsState::kMissing, GetLocalListsState(states, now, now));

  states[GetUrlSocEngId()] = "state";
  states[GetUrlMalwareId()] = "";
  EXPECT_EQ(LocalListsState::kMissing, GetLocalListsState(states, now, now));

  states[GetUrlMalwareId()] = "state";
  EXPECT_EQ(LocalListsState::kReady, GetLocalListsState(states, now, now));
  EXPECT_EQ(LocalListsState::kReady,
            GetLocalListsState(states, now - base::Days(6), now));
  EXPECT_EQ(LocalListsState::kStale,
            GetLocalListsState(states, now - base::Days(8), now));
  EXPECT_EQ(LocalListsState::kStale,
            GetLocalListsState(states, base::Time(), now));
}

}  // namespace safe_browsing
