/* Copyright (c) 2019 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */
package org.chromium.chrome.browser.notifications;

import android.content.Intent;
import android.graphics.Bitmap;

import androidx.annotation.VisibleForTesting;

import org.chromium.chrome.browser.notifications.NotificationPlatformBridge.NotificationIdentifyingAttributes;

public class BraveNotificationPlatformBridge {
    public static boolean dispatchNotificationEvent(Intent intent) {
        // FlyWeb: no Brave Ads, so no ads notification click to bring the app forward.
        return NotificationPlatformBridge.dispatchNotificationEvent(intent);
    }

    public static NotificationBuilderBase prepareNotificationBuilder(
            NotificationIdentifyingAttributes identifyingAttributes,
            boolean vibrateEnabled,
            String title,
            String body,
            Bitmap image,
            Bitmap icon,
            Bitmap badge,
            int[] vibrationPattern,
            long timestamp,
            boolean renotify,
            boolean silent,
            ActionInfo[] actions) {
        // FlyWeb: no Brave Ads notifications, so no special vibration or Brave flag.
        NotificationBuilderBase result =
                NotificationPlatformBridge.prepareNotificationBuilder(
                        identifyingAttributes,
                        vibrateEnabled,
                        title,
                        body,
                        image,
                        icon,
                        badge,
                        vibrationPattern,
                        timestamp,
                        renotify,
                        silent,
                        actions);

        assert result instanceof BraveNotificationBuilder
                : "Bytecode changes for BraveNotificationBuilder were not applied!";

        return result;
    }

    @VisibleForTesting
    public static Class<ActionInfo[]> getActionInfoArrayClass() {
        return ActionInfo[].class;
    }
}
