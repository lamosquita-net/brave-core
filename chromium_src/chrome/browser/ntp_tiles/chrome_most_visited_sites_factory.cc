/* Copyright (c) 2026 lamosquita. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

#include "chrome/browser/ntp_tiles/chrome_most_visited_sites_factory.h"

#include <memory>

#include "chrome/browser/ntp_tiles/chrome_popular_sites_factory.h"
#include "components/ntp_tiles/popular_sites.h"

class Profile;

namespace {

// FlyWeb A1: no Popular Sites on Android, as on desktop, where this factory
// already passes nullptr. As soon as an empty new tab page opened they
// downloaded suggested_sites_*.json from www.gstatic.com and then the icon of
// every suggested site from the site itself. MostVisitedSites works without
// them: "Add new" and the user's own most visited sites stay.
class FlyWebNoPopularSitesFactory {
 public:
  static std::unique_ptr<ntp_tiles::PopularSites> NewForProfile(Profile*) {
    return nullptr;
  }
};

}  // namespace

#define ChromePopularSitesFactory FlyWebNoPopularSitesFactory
#include "src/chrome/browser/ntp_tiles/chrome_most_visited_sites_factory.cc"
#undef ChromePopularSitesFactory
