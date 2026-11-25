/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

// FlyWeb: PulseAudio application icon name and stream/context name.
constexpr char kBrowserDisplayName[] = "flyweb";
#define PRODUCT_STRING "FlyWeb"
#include "src/media/audio/pulse/pulse_util.cc"
#undef PRODUCT_STRING
