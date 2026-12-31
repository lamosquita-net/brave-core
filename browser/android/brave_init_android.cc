// Copyright (c) 2023 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

#include "base/android/jni_android.h"
#include "brave/browser/brave_browser_process.h"

#include "chrome/android/chrome_jni_headers/BraveActivity_jni.h"

namespace chrome {
namespace android {

// FlyWeb: there is no stats updater (brave_stats is gone); kept as a no-op for
// the Java declaration.
static void JNI_BraveActivity_RestartStatsUpdater(JNIEnv* env) {}

}  // namespace android
}  // namespace chrome

DEFINE_JNI(BraveActivity)
