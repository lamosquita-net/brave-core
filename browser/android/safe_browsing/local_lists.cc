/* Copyright (c) 2026 lamosquita. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "brave/browser/android/safe_browsing/local_lists.h"

#include <memory>

#include "base/time/time.h"
#include "components/prefs/pref_registry_simple.h"
#include "components/prefs/pref_service.h"
#include "components/safe_browsing/core/browser/db/database_manager.h"
#include "components/safe_browsing/core/browser/db/sb_protocol_manager_util.h"

namespace safe_browsing {

namespace {

constexpr char kLastUpdatePref[] = "flyweb.safe_browsing.lists_last_update";
constexpr base::TimeDelta kLocalListsStaleAfter = base::Days(7);

bool HasData(const StoreStateMap& states, const ListIdentifier& id) {
  auto it = states.find(id);
  return it != states.end() && !it->second.empty();
}

}  // namespace

void RegisterLocalListsPrefs(PrefRegistrySimple* registry) {
  registry->RegisterTimePref(kLastUpdatePref, base::Time());
}

bool HasLocalLists(const StoreStateMap& states) {
  return HasData(states, GetUrlSocEngId()) &&
         HasData(states, GetUrlMalwareId());
}

LocalListsState GetLocalListsState(const StoreStateMap& states,
                                   base::Time last_update,
                                   base::Time now) {
  if (!HasLocalLists(states)) {
    return LocalListsState::kMissing;
  }
  return now - last_update > kLocalListsStaleAfter ? LocalListsState::kStale
                                                   : LocalListsState::kReady;
}

LocalListsState GetLocalListsState(SafeBrowsingDatabaseManager* manager,
                                   PrefService* local_state) {
  if (!manager || !manager->IsDatabaseReady()) {
    return LocalListsState::kMissing;
  }
  const std::unique_ptr<StoreStateMap> states = manager->GetStoreStateMap();
  return states ? GetLocalListsState(*states,
                                     GetLocalListsLastUpdate(local_state),
                                     base::Time::Now())
                : LocalListsState::kMissing;
}

base::Time GetLocalListsLastUpdate(PrefService* local_state) {
  return local_state->GetTime(kLastUpdatePref);
}

void OnLocalListsUpdated(SafeBrowsingDatabaseManager* manager,
                         PrefService* local_state) {
  if (!manager->IsDatabaseReady()) {
    return;
  }
  const std::unique_ptr<StoreStateMap> states = manager->GetStoreStateMap();
  if (states && HasLocalLists(*states)) {
    local_state->SetTime(kLastUpdatePref, base::Time::Now());
  }
}

}  // namespace safe_browsing
