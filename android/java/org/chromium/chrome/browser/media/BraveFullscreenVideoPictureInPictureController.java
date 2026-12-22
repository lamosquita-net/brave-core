/* Copyright (c) 2025 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

package org.chromium.chrome.browser.media;

import android.app.Activity;
import android.app.KeyguardManager;
import android.app.PictureInPictureParams;
import android.content.Context;
import android.graphics.Rect;
import android.os.PowerManager;

import org.chromium.base.CommandLine;
import org.chromium.base.ContextUtils;
import org.chromium.build.annotations.Nullable;
import org.chromium.content_public.browser.WebContents;

public class BraveFullscreenVideoPictureInPictureController {
    /**
     * This variable will be used instead of {@link FullscreenVideoPictureInPictureController}'s
     * variable, that will be deleted in bytecode.
     */
    protected boolean mDismissPending;

    // Records a screen-lock stop so onResume() can keep the PiP window open.
    private boolean mStoppedForScreenLock;

    /**
     * Hook in upstream's attemptPictureInPicture. Returns false so upstream enters PiP itself.
     */
    protected boolean braveAttemptPictureInPicture(
            final Activity activity,
            final WebContents webContents,
            final PictureInPictureParams.Builder builder,
            @Nullable final Rect bounds) {
        // FlyWeb: no script_injector, so no Brave-managed YouTube PiP; keep upstream's behavior.
        return false;
    }

    /**
     * Same check as isScreenOffOrLocked() in the removed YouTube PiP controller:
     * the screen is off or the keyguard is locked.
     */
    private static boolean isScreenOffOrLocked() {
        Context context = ContextUtils.getApplicationContext();
        PowerManager powerManager = (PowerManager) context.getSystemService(Context.POWER_SERVICE);
        if (powerManager != null && !powerManager.isInteractive()) {
            return true;
        }

        KeyguardManager keyguardManager =
                (KeyguardManager) context.getSystemService(Context.KEYGUARD_SERVICE);
        return keyguardManager != null && keyguardManager.isKeyguardLocked();
    }

    public static boolean shouldPreservePlaybackOnScreenLock() {
        // Chromium 153 added media suspension when the PiP activity stops.
        // Allow playback through screen lock when Background play is enabled.
        // FlyWeb: the YouTube PiP controller is gone; same check kept locally.
        return isScreenOffOrLocked()
                && CommandLine.getInstance().hasSwitch("disable-background-media-suspend");
    }

    protected boolean maybeHandleStopForScreenLock(boolean shouldSuspendMediaOnStop) {
        if (!shouldSuspendMediaOnStop) return false;

        // Skip suspension on screen lock without clearing the upstream stop flag.
        // Closing PiP after unlocking must still suspend playback.
        mStoppedForScreenLock = shouldPreservePlaybackOnScreenLock();
        return mStoppedForScreenLock;
    }

    protected boolean maybeHandleResumeAfterScreenLock(Activity activity) {
        // Normal onResume() dismisses PiP and clears the upstream stop flag.
        // Skip that cleanup when unlocking leaves the activity in PiP.
        boolean wasStoppedForScreenLock = mStoppedForScreenLock;
        mStoppedForScreenLock = false;
        return wasStoppedForScreenLock && activity.isInPictureInPictureMode();
    }

    protected boolean maybeHandleDismissActivityForYouTubePictureInPicture(
            Activity activity,
            boolean isStart,
            boolean isResume,
            boolean isLeftFullscreen,
            boolean isWebContentsLeftFullscreen,
            boolean isNewTab) {
        // FlyWeb: no script_injector, so no YouTube PiP session; upstream dismisses as usual.
        return false;
    }
}
