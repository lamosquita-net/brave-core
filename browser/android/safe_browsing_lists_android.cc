/* Copyright (c) 2026 lamosquita. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "brave/browser/android/safe_browsing/local_lists.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/safe_browsing/safe_browsing_service.h"  // nogncheck

// Must come after headers that provide symbols used by @JniType.
#include "brave/browser/safe_browsing/android/jni_headers/BraveSafeBrowsingLists_jni.h"

static int32_t JNI_BraveSafeBrowsingLists_GetState(JNIEnv* env) {
  auto* service = g_browser_process->safe_browsing_service();
  return static_cast<int32_t>(
      service ? safe_browsing::GetLocalListsState(
                    service->database_manager().get(),
                    g_browser_process->local_state())
              : safe_browsing::LocalListsState::kMissing);
}

DEFINE_JNI(BraveSafeBrowsingLists)
