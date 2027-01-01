/* Copyright (c) 2027 lamosquita. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#ifndef BRAVE_CHROMIUM_SRC_MEDIA_FILTERS_STREAM_PARSER_FACTORY_H_
#define BRAVE_CHROMIUM_SRC_MEDIA_FILTERS_STREAM_PARSER_FACTORY_H_

#include <string>
#include <string_view>

#include "base/containers/span.h"
#include "base/feature_list.h"
#include "media/base/media_export.h"
#include "media/base/mime_util.h"

// FlyWeb: Chromium's StreamParserFactory::IsTypeSupported() becomes
// IsTypeSupported_ChromiumImpl(); FlyWeb's version (see the .cc) wraps it.
#define IsTypeSupported                                   \
  IsTypeSupported_ChromiumImpl(                           \
      std::string_view type,                              \
      base::span<const std::string> codecs);              \
  static SupportsType IsTypeSupported

#include "src/media/filters/stream_parser_factory.h"  // IWYU pragma: export

#undef IsTypeSupported

namespace media {

// FlyWeb: VP9 and AV1 decode in software on the older Intel Macs (measured,
// softmac FlyWeb/docs/multimedia.md), which makes 1080p video stutter. Unless
// this feature is enabled, pages are told that Media Source Extensions does
// not support those codecs, in MediaSource.isTypeSupported(),
// addSourceBuffer() and MediaCapabilities of type media-source, so sites such
// as YouTube serve H.264. Everything else plays them: <video> files,
// canPlayType() and WebRTC.
MEDIA_EXPORT BASE_DECLARE_FEATURE(kFlyWebSoftwareVp9Av1);

}  // namespace media

#endif  // BRAVE_CHROMIUM_SRC_MEDIA_FILTERS_STREAM_PARSER_FACTORY_H_
