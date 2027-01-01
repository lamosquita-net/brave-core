/* Copyright (c) 2027 lamosquita. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "media/filters/stream_parser_factory.h"

#define IsTypeSupported IsTypeSupported_ChromiumImpl
#include "src/media/filters/stream_parser_factory.cc"
#undef IsTypeSupported

namespace media {

#if BUILDFLAG(IS_ANDROID)
// On: the reason to hide them is the old Intel Macs.
BASE_FEATURE(kFlyWebSoftwareVp9Av1,
             "FlyWebSoftwareVp9Av1",
             base::FEATURE_ENABLED_BY_DEFAULT);
#else
// Off: pages get H.264. --enable-features=FlyWebSoftwareVp9Av1 brings VP9 and
// AV1 back.
BASE_FEATURE(kFlyWebSoftwareVp9Av1,
             "FlyWebSoftwareVp9Av1",
             base::FEATURE_DISABLED_BY_DEFAULT);
#endif

// static
SupportsType StreamParserFactory::IsTypeSupported(
    std::string_view type,
    base::span<const std::string> codecs) {
  if (!base::FeatureList::IsEnabled(kFlyWebSoftwareVp9Av1)) {
    for (const auto& codec : codecs) {
      const auto video =
          ParseVideoCodecString(type, codec, /*allow_ambiguous_matches=*/true);
      if (video && (video->codec == VideoCodec::kVP9 ||
                    video->codec == VideoCodec::kAV1)) {
        return SupportsType::kNotSupported;
      }
    }
  }
  return IsTypeSupported_ChromiumImpl(type, codecs);
}

}  // namespace media
