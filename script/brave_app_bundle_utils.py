# Copyright (c) 2026 FlyWeb. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at https://mozilla.org/MPL/2.0/.

# FlyWeb A1: imported by //build/android/gyp/create_app_bundle.py, only when
# building an .aab. The services listed here may live outside the base module.


def extend_allowlisted_non_base_services(allowlisted_non_base_services):
    # Declared by the Room library, which only the playlist library uses.
    # FlyWeb has no playlist, so nothing starts it.
    allowlisted_non_base_services.add(
        'androidx.room.MultiInstanceInvalidationService')
    return allowlisted_non_base_services
