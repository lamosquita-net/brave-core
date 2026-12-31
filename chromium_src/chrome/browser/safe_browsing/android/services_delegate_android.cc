/* Copyright (c) 2026 lamosquita. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "chrome/browser/safe_browsing/android/services_delegate_android.h"

#include "base/callback_list.h"
#include "base/command_line.h"
#include "base/functional/bind.h"
#include "base/time/time.h"
#include "brave/browser/android/safe_browsing/local_lists.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/safe_browsing/safe_browsing_service.h"
#include "components/safe_browsing/android/remote_database_manager.h"
#include "components/safe_browsing/core/browser/db/sb_local_database_manager.h"
#include "components/safe_browsing/core/common/safe_browsing_prefs.h"
#include "components/safe_browsing/core/common/safebrowsing_switches.h"
#include "content/public/browser/browser_task_traits.h"
#include "content/public/browser/browser_thread.h"

namespace safe_browsing {

// FlyWeb A1: the lists live on the device and come through FlyWeb's server, as
// on desktop. Upstream asks Google Play Services instead.
class FlyWebLocalDatabaseManager : public SBLocalDatabaseManager {
 public:
  FlyWebLocalDatabaseManager()
      : SBLocalDatabaseManager(
            SafeBrowsingServiceImpl::GetBaseFilename(),
            base::BindRepeating([] {
              return ExtendedReportingLevel::SBER_LEVEL_OFF;
            }),
            content::GetUIThreadTaskRunner({}),
            content::GetIOThreadTaskRunner({}),
            /*task_runner_for_tests=*/nullptr) {}

  void StartOnUIThread(
      scoped_refptr<network::SharedURLLoaderFactory> url_loader_factory,
      const SBProtocolConfig& config) override {
    // The first update normally waits from one to five minutes. Android may
    // end the app sooner, so do not wait when the lists are missing or old.
    if (base::Time::Now() -
            GetLocalListsLastUpdate(g_browser_process->local_state()) >
        base::Days(1)) {
      base::CommandLine::ForCurrentProcess()->AppendSwitch(
          switches::kSbFastInitialListsUpdate);
    }
    // Google answers 403 ("ThreatType is not accessible") to the Android lists
    // asked for as "chromium-a", so ask for the same lists as desktop Linux.
    // See also GetCurrentPlatformType().
    SBProtocolConfig desktop_config(config);
    desktop_config.client_name = "chromium";
    SBLocalDatabaseManager::StartOnUIThread(url_loader_factory, desktop_config);
    updated_ = RegisterDatabaseUpdatedCallback(base::BindRepeating(
        [](FlyWebLocalDatabaseManager* manager) {
          OnLocalListsUpdated(manager, g_browser_process->local_state());
        },
        base::Unretained(this)));
  }

  void StopOnUIThread(bool shutdown) override {
    updated_ = {};
    SBLocalDatabaseManager::StopOnUIThread(shutdown);
  }

 private:
  ~FlyWebLocalDatabaseManager() override = default;

  base::CallbackListSubscription updated_;
};

}  // namespace safe_browsing

#define RemoteSafeBrowsingDatabaseManager FlyWebLocalDatabaseManager
#include "src/chrome/browser/safe_browsing/android/services_delegate_android.cc"
#undef RemoteSafeBrowsingDatabaseManager
