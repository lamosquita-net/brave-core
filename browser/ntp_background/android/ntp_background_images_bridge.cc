/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "brave/browser/ntp_background/android/ntp_background_images_bridge.h"

#include <stddef.h>
#include <stdint.h>

#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "base/android/callback_android.h"
#include "base/check.h"
#include "base/no_destructor.h"
#include "chrome/android/chrome_jni_headers/NTPBackgroundImagesBridge_jni.h"
#include "chrome/browser/profiles/profile.h"
#include "components/keyed_service/content/browser_context_dependency_manager.h"
#include "content/public/browser/browser_context.h"
#include "content/public/browser/browser_thread.h"

using base::android::AttachCurrentThread;
using base::android::JavaRef;
using base::android::ScopedJavaLocalRef;
using content::BrowserThread;

namespace ntp_background_images {

NTPBackgroundImagesBridgeFactory::NTPBackgroundImagesBridgeFactory()
    : BrowserContextKeyedServiceFactory(
          "NTPBackgroundImagesBridge",
          BrowserContextDependencyManager::GetInstance()) {}
NTPBackgroundImagesBridgeFactory::~NTPBackgroundImagesBridgeFactory() {}

// static
NTPBackgroundImagesBridge* NTPBackgroundImagesBridgeFactory::GetForProfile(
    Profile* profile) {
  return static_cast<NTPBackgroundImagesBridge*>(
      GetInstance()->GetServiceForBrowserContext(profile, true));
}

// static
NTPBackgroundImagesBridgeFactory*
NTPBackgroundImagesBridgeFactory::GetInstance() {
  static base::NoDestructor<NTPBackgroundImagesBridgeFactory> instance;
  return instance.get();
}

std::unique_ptr<KeyedService>
NTPBackgroundImagesBridgeFactory::BuildServiceInstanceForBrowserContext(
    content::BrowserContext* context) const {
  return std::make_unique<NTPBackgroundImagesBridge>(
      Profile::FromBrowserContext(context));
}

bool NTPBackgroundImagesBridgeFactory::ServiceIsCreatedWithBrowserContext()
    const {
  return true;
}

}  // namespace ntp_background_images

NTPBackgroundImagesBridge::NTPBackgroundImagesBridge(Profile* profile)
    : profile_(profile) {
  DCHECK_CURRENTLY_ON(BrowserThread::UI);

  java_object_.Reset(Java_NTPBackgroundImagesBridge_create(
      AttachCurrentThread(), reinterpret_cast<intptr_t>(this)));
}

NTPBackgroundImagesBridge::~NTPBackgroundImagesBridge() {
  Java_NTPBackgroundImagesBridge_destroy(AttachCurrentThread(), java_object_);
}

static base::android::ScopedJavaLocalRef<jobject>
JNI_NTPBackgroundImagesBridge_GetInstance(JNIEnv* env,
                                          const JavaRef<jobject>& j_profile) {
  auto* profile = Profile::FromJavaObject(j_profile);
  return ntp_background_images::NTPBackgroundImagesBridgeFactory::GetInstance()
      ->GetForProfile(profile)
      ->GetJavaObject();
}

base::android::ScopedJavaLocalRef<jobject>
NTPBackgroundImagesBridge::GetJavaObject() {
  return base::android::ScopedJavaLocalRef<jobject>(java_object_);
}

void NTPBackgroundImagesBridge::WallpaperLogoClicked(
    JNIEnv* env,
    const base::android::JavaRef<jobject>& obj,
    const base::android::JavaRef<jstring>& jwallpaperId,
    const base::android::JavaRef<jstring>& jcreativeInstanceId,
    const base::android::JavaRef<jstring>& jdestinationUrl,
    int metricType) {
  // FlyWeb A1: sponsored new tab images (brave_ads) are removed in FlyWeb;
  // there is no ad click to record.
}

void NTPBackgroundImagesBridge::GetCurrentWallpaper(
    JNIEnv* env,
    const JavaRef<jobject>& obj,
    const JavaRef<jobject>& jcallback,
    bool allow_sponsored_content) {
  DCHECK_CURRENTLY_ON(BrowserThread::UI);
  // FlyWeb A1 PENDING: FlyWeb has no Brave wallpapers or sponsored images
  // (its new tab page ships its own backgrounds and the user's custom one
  // comes from ViewCounterService::GetCurrentWallpaper() as a chrome:// URL,
  // not a file path). Answer "no wallpaper" so Java keeps its default.
  base::android::RunObjectCallbackAndroid(jcallback, /*wallpaper=*/nullptr);
}

DEFINE_JNI(NTPBackgroundImagesBridge)
