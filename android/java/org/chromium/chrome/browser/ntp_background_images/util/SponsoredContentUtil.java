/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

package org.chromium.chrome.browser.ntp_background_images.util;

import android.content.res.TypedArray;

import org.chromium.base.ContextUtils;
import org.chromium.build.annotations.NullMarked;
import org.chromium.build.annotations.Nullable;
import org.chromium.chrome.R;
import org.chromium.chrome.browser.ntp_background_images.model.BackgroundImage;
import org.chromium.chrome.browser.ntp_background_images.model.ImageCredit;

import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.List;
import java.util.Random;

@NullMarked
public class SponsoredContentUtil {

    public static final String NTP_TYPE = "ntp_type";

    public static final int BR_INVALID_OPTION = -1;
    public static final int BR_OFF = 1;
    public static final int BR_ON_ADS_OFF = 2;
    public static final int BR_ON_ADS_OFF_BG_IMAGE = 3;
    public static final int BR_ON_ADS_ON = 4;

    public static final int MAX_TABS = 10;

    // FlyWeb: the photos of the new tab page, each with the point to keep in view when it is
    // cropped, in pixels of the photo. Phones in portrait have their own photos, which are not
    // versions of these: see R.array.flyweb_fondos_verticales.
    private static final ImageCredit sFlyWebCredit =
            new ImageCredit("© fotografía @lamosquita", "https://www.lamosquita.net/");

    private static final List<BackgroundImage> sBackgroundImages =
            new ArrayList<BackgroundImage>(
                    Arrays.asList(
                            new BackgroundImage(
                                    R.drawable.flyweb_fondo_1, 922, 680, sFlyWebCredit),
                            new BackgroundImage(
                                    R.drawable.flyweb_fondo_2, 1536, 850, sFlyWebCredit),
                            new BackgroundImage(
                                    R.drawable.flyweb_fondo_3, 1690, 816, sFlyWebCredit),
                            new BackgroundImage(
                                    R.drawable.flyweb_fondo_4, 1792, 884, sFlyWebCredit),
                            new BackgroundImage(
                                    R.drawable.flyweb_fondo_5, 1178, 935, sFlyWebCredit),
                            new BackgroundImage(
                                    R.drawable.flyweb_fondo_6, 1055, 517, sFlyWebCredit),
                            new BackgroundImage(
                                    R.drawable.flyweb_fondo_7, 1587, 1020, sFlyWebCredit)));

    private static int sBackgroundImageIndex = getRandomIndex(sBackgroundImages.size());

    // FlyWeb: photos for phones in portrait, in random order; empty until the first one is needed.
    private static final List<BackgroundImage> sPortraitImages = new ArrayList<>();
    private static int sPortraitImageIndex;

    private static int sTabIndex = 1;

    public static List<BackgroundImage> getBackgroundImages() {
        return sBackgroundImages;
    }

    public static int getTabIndex() {
        return sTabIndex;
    }

    public static void incrementTabIndex(int count) {
        sTabIndex = sTabIndex + count;
    }

    private static int getRandomIndex(int count) {
        Random rand = new Random();
        return rand.nextInt(count);
    }

    public static BackgroundImage getBackgroundImage() {
        if (sBackgroundImageIndex >= sBackgroundImages.size()) {
            sBackgroundImageIndex = 0;
        }

        BackgroundImage backgroundImage = sBackgroundImages.get(sBackgroundImageIndex);
        sBackgroundImageIndex++;

        // FlyWeb: each new tab gets both photos, so that it keeps them when the phone is rotated.
        BackgroundImage portrait = getPortraitImage();
        return portrait == null ? backgroundImage : backgroundImage.withPortrait(portrait);
    }

    /** FlyWeb: the next photo for phones in portrait, or null if there are none. */
    private static @Nullable BackgroundImage getPortraitImage() {
        if (sPortraitImages.isEmpty()) {
            TypedArray ids =
                    ContextUtils.getApplicationContext()
                            .getResources()
                            .obtainTypedArray(R.array.flyweb_fondos_verticales);
            for (int i = 0; i < ids.length(); i++) {
                sPortraitImages.add(
                        new BackgroundImage(ids.getResourceId(i, 0), 0, 0, sFlyWebCredit));
            }
            ids.recycle();
            Collections.shuffle(sPortraitImages);
        }
        if (sPortraitImages.isEmpty()) return null;

        BackgroundImage portrait = sPortraitImages.get(sPortraitImageIndex);
        sPortraitImageIndex = (sPortraitImageIndex + 1) % sPortraitImages.size();
        return portrait;
    }
}
