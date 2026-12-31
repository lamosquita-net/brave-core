/* Copyright (c) 2026 lamosquita. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef BRAVE_BROWSER_ANDROID_SAFE_BROWSING_LOCAL_LISTS_H_
#define BRAVE_BROWSER_ANDROID_SAFE_BROWSING_LOCAL_LISTS_H_

#include "components/safe_browsing/core/browser/db/util.h"

class PrefRegistrySimple;
class PrefService;

namespace base {
class Time;
}

namespace safe_browsing {

class SafeBrowsingDatabaseManager;

// FlyWeb A1: Safe Browsing on Android uses lists stored on the device, as on
// desktop, and not Google Play Services. This is what Settings may say about
// them.
// GENERATED_JAVA_ENUM_PACKAGE: org.chromium.chrome.browser.safe_browsing
// GENERATED_JAVA_CLASS_NAME_OVERRIDE: BraveSafeBrowsingListsState
enum class LocalListsState {
  // The phishing or the malware list is missing: nothing is protected yet.
  kMissing = 0,
  // The lists work, but have not been updated for kLocalListsStaleAfter.
  kStale = 1,
  kReady = 2,
};

void RegisterLocalListsPrefs(PrefRegistrySimple* registry);

// `states` holds the state of each list; it is empty until a list has data.
bool HasLocalLists(const StoreStateMap& states);

LocalListsState GetLocalListsState(const StoreStateMap& states,
                                   base::Time last_update,
                                   base::Time now);
LocalListsState GetLocalListsState(SafeBrowsingDatabaseManager* manager,
                                   PrefService* local_state);

base::Time GetLocalListsLastUpdate(PrefService* local_state);

// Called after each update answered by the server.
void OnLocalListsUpdated(SafeBrowsingDatabaseManager* manager,
                         PrefService* local_state);

}  // namespace safe_browsing

#endif  // BRAVE_BROWSER_ANDROID_SAFE_BROWSING_LOCAL_LISTS_H_
