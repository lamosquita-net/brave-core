/* Copyright (c) 2026 lamosquita. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

package org.chromium.chrome.browser.safe_browsing;

import android.content.Context;

import org.jni_zero.NativeMethods;

/** FlyWeb A1: what Settings may say about the Safe Browsing lists stored on the device. */
public final class BraveSafeBrowsingLists {
    private BraveSafeBrowsingLists() {}

    /** The warning to show when standard protection is on, or null when the lists work. */
    public static String getWarning(Context context) {
        switch (BraveSafeBrowsingListsJni.get().getState()) {
            case BraveSafeBrowsingListsState.READY:
                return null;
            case BraveSafeBrowsingListsState.STALE:
                return context.getString(R.string.flyweb_safe_browsing_lists_stale);
            default:
                return context.getString(R.string.flyweb_safe_browsing_lists_missing);
        }
    }

    @NativeMethods
    public interface Natives {
        @BraveSafeBrowsingListsState
        int getState();
    }
}
