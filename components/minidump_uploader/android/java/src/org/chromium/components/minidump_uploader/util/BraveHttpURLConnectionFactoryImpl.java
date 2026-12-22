/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

package org.chromium.components.minidump_uploader.util;

import org.chromium.base.version_info.VersionInfo;
import org.chromium.build.annotations.NullMarked;
import org.chromium.build.annotations.Nullable;

import java.net.HttpURLConnection;

@NullMarked
public class BraveHttpURLConnectionFactoryImpl extends HttpURLConnectionFactoryImpl {
    // FlyWeb: crash reports stay on the device and are never uploaded, as on
    // desktop (empty Crashpad upload URL). No connection means MinidumpUploader
    // fails the upload without sending anything.
    @Override
    public @Nullable HttpURLConnection createHttpURLConnection(String url) {
        return null;
    }
}
