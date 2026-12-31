/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

package org.chromium.chrome.browser.ntp_background_images.util;

import android.content.Context;
import android.content.res.Configuration;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.net.Uri;
import android.os.Build;
import android.view.View;

import org.chromium.base.Callback;
import org.chromium.base.ContextUtils;
import org.chromium.base.Log;
import org.chromium.chrome.browser.ntp_background_images.NTPBackgroundImagesBridge;
import org.chromium.chrome.browser.ntp_background_images.model.BackgroundImage;
import org.chromium.chrome.browser.ntp_background_images.model.NTPImage;
import org.chromium.chrome.browser.ntp_background_images.model.Wallpaper;
import org.chromium.chrome.browser.preferences.ChromeSharedPreferences;
import org.chromium.chrome.browser.util.ImageUtils;
import org.chromium.ui.base.DeviceFormFactor;

import java.io.IOException;
import java.io.InputStream;
import java.lang.ref.SoftReference;
import java.util.HashMap;
import java.util.HashSet;
import java.util.Set;

public class NTPImageUtil {
    private static final String TAG = "NTPUtil";

    private static final String REMOVED_SITES = "removed_sites";

    public static HashMap<String, SoftReference<Bitmap>> imageCache =
            new HashMap<String, SoftReference<Bitmap>>();

    public static Bitmap getWallpaperBitmap(NTPImage ntpImage, int layoutWidth, int layoutHeight) {
        Context mContext = ContextUtils.getApplicationContext();

        BitmapFactory.Options options = new BitmapFactory.Options();
        options.inScaled = false;
        options.inSampleSize = ImageUtils.calculateInSampleSize(options, layoutWidth, layoutHeight);
        options.inJustDecodeBounds = false;

        Bitmap imageBitmap = null;
        float centerPointX;
        float centerPointY;

        if (ntpImage instanceof Wallpaper) {
            Wallpaper mWallpaper = (Wallpaper) ntpImage;
            imageBitmap = getBitmapFromImagePath(mWallpaper.getImagePath(), options);
            if (imageBitmap == null) return null;

            centerPointX = mWallpaper.getFocalPointX() == 0 ? (imageBitmap.getWidth() / 2)
                                                            : mWallpaper.getFocalPointX();
            centerPointY = mWallpaper.getFocalPointY() == 0 ? (imageBitmap.getHeight() / 2)
                                                            : mWallpaper.getFocalPointY();
        } else {
            BackgroundImage mBackgroundImage = (BackgroundImage) ntpImage;
            // FlyWeb: phones in portrait have their own photos.
            if (mBackgroundImage.getPortrait() != null && isPhoneInPortrait(mContext)) {
                mBackgroundImage = mBackgroundImage.getPortrait();
            }
            String imagePath = mBackgroundImage.getImagePath();

            // Bundled Background Images
            if (imagePath == null) {
                imageBitmap = BitmapFactory.decodeResource(
                        mContext.getResources(), mBackgroundImage.getImageDrawable(), options);

                // FlyWeb: 0 is the middle, as for the images below.
                centerPointX = mBackgroundImage.getCenterPointX() == 0
                        ? (imageBitmap.getWidth() / 2)
                        : mBackgroundImage.getCenterPointX();
                centerPointY = mBackgroundImage.getCenterPointY() == 0
                        ? (imageBitmap.getHeight() / 2)
                        : mBackgroundImage.getCenterPointY();
            } else {
                imageBitmap = getBitmapFromImagePath(imagePath, options);
                if (imageBitmap == null) return null;

                centerPointX = mBackgroundImage.getCenterPointX() == 0
                        ? (imageBitmap.getWidth() / 2)
                        : mBackgroundImage.getCenterPointX();
                centerPointY = mBackgroundImage.getCenterPointY() == 0
                        ? (imageBitmap.getHeight() / 2)
                        : mBackgroundImage.getCenterPointY();
            }
        }
        return getCalculatedBitmap(
                imageBitmap, centerPointX, centerPointY, layoutWidth, layoutHeight);
    }

    // FlyWeb: from the configuration, not from the size of the page, which the keyboard changes.
    private static boolean isPhoneInPortrait(Context context) {
        return context.getResources().getConfiguration().orientation
                        == Configuration.ORIENTATION_PORTRAIT
                && !DeviceFormFactor.isNonMultiDisplayContextOnTablet(context);
    }

    private static Bitmap getBitmapFromImagePath(String imagePath, BitmapFactory.Options options) {
        Context mContext = ContextUtils.getApplicationContext();
        Bitmap imageBitmap = null;
        Uri imageFileUri = Uri.parse("file://" + imagePath);
        try (InputStream inputStream =
                mContext.getContentResolver().openInputStream(imageFileUri)) {
            imageBitmap = BitmapFactory.decodeStream(inputStream, null, options);
        } catch (IOException exc) {
            Log.e(TAG, "getBitmapFromImagePath: IOException: " + exc.getMessage());
        } catch (IllegalArgumentException exc) {
            Log.e(TAG, "getBitmapFromImagePath: IllegalArgumentException: " + exc.getMessage());
        } catch (OutOfMemoryError exc) {
            Log.e(TAG, "getBitmapFromImagePath: OutOfMemoryError: " + exc.getMessage());
        }
        return imageBitmap;
    }

    public static Bitmap getCalculatedBitmap(Bitmap imageBitmap, float centerPointX,
            float centerPointY, int layoutWidth, int layoutHeight) {
        float imageWidth = imageBitmap.getWidth();
        float imageHeight = imageBitmap.getHeight();

        float centerRatioX = centerPointX / imageWidth;

        float imageWHRatio = imageWidth / imageHeight;
        float imageHWRatio = imageHeight / imageWidth;

        int newImageWidth = (int) (layoutHeight * imageWHRatio);
        int newImageHeight = layoutHeight;

        if (newImageWidth < layoutWidth) {
            // Image is now too small so we need to adjust width and height based on
            // This covers landscape and strange tablet sizes.
            newImageWidth = layoutWidth;
            newImageHeight = (int) (newImageWidth * imageHWRatio);
        }

        int newCenterX = (int) (newImageWidth * centerRatioX);
        int startX = (int) (newCenterX - (layoutWidth / 2));
        if (newCenterX < layoutWidth / 2) {
            // Need to crop starting at 0 to newImageWidth - left aligned image
            startX = 0;
        } else if (newImageWidth - newCenterX < layoutWidth / 2) {
            // Need to crop right side of image - right aligned
            startX = newImageWidth - layoutWidth;
        }

        int startY = (newImageHeight - layoutHeight) / 2;
        if (centerPointY > 0) {
            float centerRatioY = centerPointY / imageHeight;
            newImageWidth = layoutWidth;
            newImageHeight = (int) (layoutWidth * imageHWRatio);

            if (newImageHeight < layoutHeight) {
                newImageHeight = layoutHeight;
                newImageWidth = (int) (newImageHeight * imageWHRatio);
            }

            int newCenterY = (int) (newImageHeight * centerRatioY);
            startY = (int) (newCenterY - (layoutHeight / 2));
            if (newCenterY < layoutHeight / 2) {
                // Need to crop starting at 0 to newImageWidth - left aligned image
                startY = 0;
            } else if (newImageHeight - newCenterY < layoutHeight / 2) {
                // Need to crop right side of image - right aligned
                startY = newImageHeight - layoutHeight;
            }
        }

        // FlyWeb: no gradient over the photo; the texts go on cards.
        Bitmap scaledBitmap = null;
        Bitmap newBitmap = null;
        try {
            scaledBitmap =
                    Bitmap.createScaledBitmap(imageBitmap, newImageWidth, newImageHeight, true);
            newBitmap =
                    Bitmap.createBitmap(
                            scaledBitmap,
                            (startX + layoutWidth) <= scaledBitmap.getWidth() ? startX : 0,
                            (startY + layoutHeight) <= scaledBitmap.getHeight() ? startY : 0,
                            layoutWidth,
                            layoutHeight);
            return newBitmap;
        } catch (Exception exc) {
            Log.e(TAG, "getCalculatedBitmap: " + exc.getMessage());
            return null;
        } finally {
            // Both calls may return their own source when there is nothing to change.
            if (scaledBitmap != null && scaledBitmap != newBitmap) scaledBitmap.recycle();
            if (imageBitmap != newBitmap && !imageBitmap.isRecycled()) imageBitmap.recycle();
        }
    }

    public static Bitmap getTopSiteBitmap(String iconPath) {
        Context mContext = ContextUtils.getApplicationContext();
        InputStream inputStream = null;
        Bitmap topSiteIcon = null;
        try {
            Uri imageFileUri = Uri.parse("file://" + iconPath);
            inputStream = mContext.getContentResolver().openInputStream(imageFileUri);
            topSiteIcon = BitmapFactory.decodeStream(inputStream);
            inputStream.close();
        } catch (IOException exc) {
            exc.printStackTrace();
            Log.e(TAG, "getTopSiteBitmap IOException: " + exc.getMessage());
            topSiteIcon = null;
        } finally {
            try {
                if (inputStream != null) {
                    inputStream.close();
                }
            } catch (IOException exception) {
                exception.printStackTrace();
                Log.e(TAG, "getTopSiteBitmap IOException in finally: " + exception.getMessage());
                topSiteIcon = null;
            }
        }
        return topSiteIcon;
    }

    private static Set<String> getRemovedTopSiteUrls() {
        return ChromeSharedPreferences.getInstance()
                .readStringSet(REMOVED_SITES, new HashSet<String>());
    }

    public static boolean isInRemovedTopSite(String url) {
        Set<String> urlSet = getRemovedTopSiteUrls();
        if (urlSet.contains(url)) {
            return true;
        }
        return false;
    }

    public static void addToRemovedTopSite(String url) {
        Set<String> urlSet = getRemovedTopSiteUrls();
        if (!urlSet.contains(url)) {
            urlSet.add(url);
        }

        ChromeSharedPreferences.getInstance().writeStringSet(REMOVED_SITES, urlSet);
    }

    public static boolean shouldEnableNTPFeature() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.M) {
            return true;
        }
        return false;
    }

    public static void getNTPImage(
            NTPBackgroundImagesBridge mNTPBackgroundImagesBridge,
            boolean allowSponsoredContent,
            Callback<NTPImage> callback) {
        // FlyWeb: always our own photos, never sponsored or downloaded wallpapers.
        callback.onResult(SponsoredContentUtil.getBackgroundImage());
    }

    /** Height of `view` when it is `width` pixels wide (0: as wide as it wants). */
    public static int getViewHeight(View view, int width) {
        view.measure(
                width > 0
                        ? View.MeasureSpec.makeMeasureSpec(width, View.MeasureSpec.EXACTLY)
                        : View.MeasureSpec.UNSPECIFIED,
                View.MeasureSpec.UNSPECIFIED);
        return view.getMeasuredHeight();
    }
}
