/* Copyright (c) 2026 lamosquita. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#define IsDefaultDecoderSupportedVideoType \
  IsDefaultDecoderSupportedVideoType_ChromiumImpl
#define IsDecoderSupportedVideoType IsDecoderSupportedVideoType_ChromiumImpl
#include "src/media/base/supported_types.cc"
#undef IsDecoderSupportedVideoType
#undef IsDefaultDecoderSupportedVideoType

#include "build/build_config.h"

namespace media {

#if BUILDFLAG(IS_ANDROID)
// FlyWeb A1: on. The reason to hide them is the old Intel Macs; Android has
// required a VP9 decoder since version 10, and sites such as Wikipedia only
// offer VP9 here.
BASE_FEATURE(kFlyWebSoftwareVp9Av1,
             "FlyWebSoftwareVp9Av1",
             base::FEATURE_ENABLED_BY_DEFAULT);
#else
// Off: pages get H.264. --enable-features=FlyWebSoftwareVp9Av1 brings VP9 and
// AV1 back (software decoding).
BASE_FEATURE(kFlyWebSoftwareVp9Av1,
             "FlyWebSoftwareVp9Av1",
             base::FEATURE_DISABLED_BY_DEFAULT);
#endif

namespace {
bool FlyWebHidesCodec(const VideoType& type) {
  return (type.codec == VideoCodec::kVP9 || type.codec == VideoCodec::kAV1) &&
         !base::FeatureList::IsEnabled(kFlyWebSoftwareVp9Av1);
}
}  // namespace

// Both: renderers ask through their media client (ContentRendererClient ->
// IsDefaultDecoderSupportedVideoType), other processes through
// IsDecoderSupportedVideoType.
bool IsDecoderSupportedVideoType(const VideoType& type) {
  return !FlyWebHidesCodec(type) &&
         IsDecoderSupportedVideoType_ChromiumImpl(type);
}

bool IsDefaultDecoderSupportedVideoType(const VideoType& type) {
  return !FlyWebHidesCodec(type) &&
         IsDefaultDecoderSupportedVideoType_ChromiumImpl(type);
}

}  // namespace media
