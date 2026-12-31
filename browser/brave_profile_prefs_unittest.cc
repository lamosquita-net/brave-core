// Copyright (c) 2026 lamosquita. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "chrome/browser/feedback/show_feedback_page.h"
#include "chrome/common/pref_names.h"
#include "chrome/test/base/testing_profile.h"
#include "components/prefs/pref_service.h"
#include "content/public/test/browser_task_environment.h"
#include "testing/gtest/include/gtest/gtest.h"

// FlyWeb: the feedback form has nowhere to send its reports, so nothing may
// offer it in a new profile. Chromium's tests for this default are disabled in
// test/filters/unit_tests.filter.
TEST(BraveProfilePrefsTest, FeedbackIsOffByDefault) {
  content::BrowserTaskEnvironment task_environment;
  TestingProfile profile;

  EXPECT_FALSE(profile.GetPrefs()->GetBoolean(prefs::kUserFeedbackAllowed));
  EXPECT_FALSE(chrome::CanSubmitFeedback(&profile));
  EXPECT_FALSE(chrome::CanShowFeedback(&profile));
}
