/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "extensions/buildflags/buildflags.h"

#if BUILDFLAG(ENABLE_EXTENSIONS)
#include "brave/browser/extensions/brave_extensions_browser_client_impl.h"
#define ChromeExtensionsBrowserClient BraveExtensionsBrowserClientImpl
#endif
#include "build/build_config.h"

#if BUILDFLAG(IS_MAC)
#include "brave/components/flyweb_os_crypt/fw1_key_provider_mac.h"
// FlyWeb `fw1` (FS.25): AES-256-GCM key in the classic keychain. Precedence
// 20, above upstream's `v10` KeychainKeyProvider (10): `fw1` encrypts.
#define BRAVE_BROWSER_PROCESS_IMPL_ADD_OS_CRYPT_ASYNC_PROVIDERS \
  providers.emplace_back(std::make_pair(                        \
      os_crypt_async::Fw1KeyProvider::kPrecedence,              \
      std::make_unique<os_crypt_async::Fw1KeyProvider>()));
#elif BUILDFLAG(IS_LINUX)
#include "base/path_service.h"
#include "brave/components/flyweb_os_crypt/fw1_file_key_provider_linux.h"
#include "chrome/common/chrome_paths.h"
// FlyWeb `fw1` on Linux (U3, Titín 25-11): the same key in a 0600 file of the
// user data dir; the keyring is never asked (no unlock dialog). Precedence
// 20, above `v10` (5), which is only registered with --password-store=basic.
#define BRAVE_BROWSER_PROCESS_IMPL_ADD_OS_CRYPT_ASYNC_PROVIDERS          \
  providers.emplace_back(std::make_pair(                                 \
      os_crypt_async::Fw1FileKeyProvider::kPrecedence,                   \
      std::make_unique<os_crypt_async::Fw1FileKeyProvider>(              \
          base::PathService::CheckedGet(chrome::DIR_USER_DATA)           \
              .Append(os_crypt_async::Fw1FileKeyProvider::kKeyFileName))));
#else
#define BRAVE_BROWSER_PROCESS_IMPL_ADD_OS_CRYPT_ASYNC_PROVIDERS
#endif

#if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
#include "base/functional/bind.h"
#include "base/task/sequenced_task_runner.h"
#include "base/task/thread_pool.h"
#include "chrome/browser/profiles/profile.h"
#include "content/public/browser/storage_partition.h"
#include "mojo/public/cpp/bindings/pending_remote.h"
#include "mojo/public/cpp/bindings/remote.h"
#include "services/network/public/mojom/cookie_manager.mojom.h"
#include "services/network/public/mojom/network_context.mojom.h"

namespace flyweb {
namespace {

// FlyWeb (Titín 25-11, DIRECTIVAS #1243): SIGTERM (logout, shutdown, update,
// `kill`) ends in EndSession(), which only writes the prefs and Local State
// before the process is terminated. The cookies of the pending batch (written
// every 30 s) were lost. Flush them too, under the same rundown counter and
// the same timeout as the prefs.
//
// The UI thread is blocked in RundownTaskCounter::TimedWait(), so the reply
// can't be delivered there: the flush goes through a CookieManager pipe of
// its own, bound on a thread pool sequence.
class EndSessionCookieFlusher {
 public:
  static void Start(mojo::PendingRemote<network::mojom::CookieManager> pending,
                    base::OnceClosure done) {
    // Owns itself until Finish().
    auto* flusher =
        new EndSessionCookieFlusher(std::move(pending), std::move(done));
    flusher->cookie_manager_->FlushCookieStore(base::BindOnce(
        &EndSessionCookieFlusher::Finish, base::Unretained(flusher)));
  }

  EndSessionCookieFlusher(const EndSessionCookieFlusher&) = delete;
  EndSessionCookieFlusher& operator=(const EndSessionCookieFlusher&) = delete;
  ~EndSessionCookieFlusher() = default;

 private:
  EndSessionCookieFlusher(
      mojo::PendingRemote<network::mojom::CookieManager> pending,
      base::OnceClosure done)
      : cookie_manager_(std::move(pending)), done_(std::move(done)) {
    // Without a network service there is nothing to wait for.
    cookie_manager_.set_disconnect_handler(base::BindOnce(
        &EndSessionCookieFlusher::Finish, base::Unretained(this)));
  }

  // The reply or the disconnection, whichever comes first.
  void Finish() {
    if (!done_) {
      return;
    }
    std::move(done_).Run();
    base::SequencedTaskRunner::GetCurrentDefault()->DeleteSoon(FROM_HERE,
                                                               this);
  }

  mojo::Remote<network::mojom::CookieManager> cookie_manager_;
  base::OnceClosure done_;
};

void FlushCookieStoreForEndSession(Profile* profile, base::OnceClosure done) {
  mojo::PendingRemote<network::mojom::CookieManager> cookie_manager;
  profile->GetDefaultStoragePartition()->GetNetworkContext()->GetCookieManager(
      cookie_manager.InitWithNewPipeAndPassReceiver());
  base::ThreadPool::CreateSequencedTaskRunner(
      {base::TaskPriority::USER_BLOCKING})
      ->PostTask(FROM_HERE, base::BindOnce(&EndSessionCookieFlusher::Start,
                                           std::move(cookie_manager),
                                           std::move(done)));
}

}  // namespace
}  // namespace flyweb

#define BRAVE_BROWSER_PROCESS_IMPL_END_SESSION_FLUSH_COOKIES \
  flyweb::FlushCookieStoreForEndSession(                      \
      profile, rundown_counter->GetRundownClosure());
#else
#define BRAVE_BROWSER_PROCESS_IMPL_END_SESSION_FLUSH_COOKIES
#endif

#include "src/chrome/browser/browser_process_impl.cc"
#undef BRAVE_BROWSER_PROCESS_IMPL_ADD_OS_CRYPT_ASYNC_PROVIDERS
#undef BRAVE_BROWSER_PROCESS_IMPL_END_SESSION_FLUSH_COOKIES
#if BUILDFLAG(ENABLE_EXTENSIONS)
#undef ChromeExtensionsBrowserClient
#endif
