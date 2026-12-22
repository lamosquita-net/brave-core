/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

package org.chromium.chrome.browser.notifications.retention;

import android.app.Notification;
import android.app.PendingIntent;
import android.content.Context;
import android.content.Intent;
import android.util.Pair;

import androidx.core.app.NotificationCompat;

import org.chromium.base.ContextUtils;
import org.chromium.base.IntentUtils;
import org.chromium.chrome.R;
import org.chromium.chrome.browser.brave_stats.BraveStatsUtil;
import org.chromium.chrome.browser.local_database.DatabaseHelper;
import org.chromium.chrome.browser.notifications.channels.BraveChannelDefinitions;
import org.chromium.chrome.browser.onboarding.OnboardingPrefManager;

import java.util.Map;

public class RetentionNotificationUtil {
    public static String NOTIFICATION_TYPE = "notification_type";
    private static final String BRAVE_BROWSER = "Brave Browser";

    public static final String HOUR_3 = "hour_3";
    public static final String HOUR_24 = "hour_24";
    public static final String DAY_6 = "day_6";
    public static final String EVERY_SUNDAY = "every_sunday";
    public static final String DAY_10 = "day_10";
    public static final String DAY_30 = "day_30";
    public static final String DAY_35 = "day_35";

    public static final String DORMANT_USERS_DAY_14 = "dormant_users_days_14";
    public static final String DORMANT_USERS_DAY_25 = "dormant_users_days_25";
    public static final String DORMANT_USERS_DAY_40 = "dormant_users_days_40";

    private static final Map<String, RetentionNotification> sNotificationMap =
            Map.ofEntries(
                    Map.entry(
                            HOUR_3,
                            new RetentionNotification(
                                    3,
                                    3 * 60,
                                    BraveChannelDefinitions.ChannelId.BRAVE_BROWSER,
                                    BRAVE_BROWSER)),
                    Map.entry(
                            HOUR_24,
                            new RetentionNotification(
                                    24,
                                    24 * 60,
                                    BraveChannelDefinitions.ChannelId.BRAVE_BROWSER,
                                    BRAVE_BROWSER)),
                    Map.entry(
                            DAY_6,
                            new RetentionNotification(
                                    6,
                                    6 * 24 * 60,
                                    BraveChannelDefinitions.ChannelId.BRAVE_BROWSER,
                                    BRAVE_BROWSER)),
                    Map.entry(
                            EVERY_SUNDAY,
                            new RetentionNotification(
                                    7,
                                    -1,
                                    BraveChannelDefinitions.ChannelId.BRAVE_BROWSER,
                                    BRAVE_BROWSER)),
                    Map.entry(
                            DAY_10,
                            new RetentionNotification(
                                    10,
                                    10 * 24 * 60,
                                    BraveChannelDefinitions.ChannelId.BRAVE_BROWSER,
                                    BRAVE_BROWSER)),
                    Map.entry(
                            DAY_30,
                            new RetentionNotification(
                                    30,
                                    30 * 24 * 60,
                                    BraveChannelDefinitions.ChannelId.BRAVE_BROWSER,
                                    BRAVE_BROWSER)),
                    Map.entry(
                            DAY_35,
                            new RetentionNotification(
                                    35,
                                    35 * 24 * 60,
                                    BraveChannelDefinitions.ChannelId.BRAVE_BROWSER,
                                    BRAVE_BROWSER)),
                    Map.entry(
                            DORMANT_USERS_DAY_14,
                            new RetentionNotification(
                                    20,
                                    14 * 24 * 60,
                                    BraveChannelDefinitions.ChannelId.BRAVE_BROWSER,
                                    ContextUtils.getApplicationContext()
                                            .getResources()
                                            .getString(
                                                    R.string
                                                            .dormant_users_engagement_notification_text_1))),
                    Map.entry(
                            DORMANT_USERS_DAY_25,
                            new RetentionNotification(
                                    21,
                                    25 * 24 * 60,
                                    BraveChannelDefinitions.ChannelId.BRAVE_BROWSER,
                                    ContextUtils.getApplicationContext()
                                            .getResources()
                                            .getString(
                                                    R.string
                                                            .dormant_users_engagement_notification_text_2))),
                    Map.entry(
                            DORMANT_USERS_DAY_40,
                            new RetentionNotification(
                                    22,
                                    40 * 24 * 60,
                                    BraveChannelDefinitions.ChannelId.BRAVE_BROWSER,
                                    ContextUtils.getApplicationContext()
                                            .getResources()
                                            .getString(
                                                    R.string
                                                            .dormant_users_engagement_notification_text_3))));

    public static RetentionNotification getNotificationObject(String notificationType) {
        return sNotificationMap.get(notificationType);
    }

    public static Notification getNotification(
            Context context, String notificationType, String notificationText) {
        RetentionNotification retentionNotification = getNotificationObject(notificationType);
        NotificationCompat.Builder builder =
                new NotificationCompat.Builder(context, retentionNotification.getChannelId());
        builder.setContentTitle(retentionNotification.getNotificationTitle());
        builder.setContentText(notificationText);
        builder.setStyle(new NotificationCompat.BigTextStyle().bigText(notificationText));
        builder.setSmallIcon(R.drawable.ic_chrome);
        builder.setAutoCancel(true);

        Intent launchIntent =
                context.getPackageManager().getLaunchIntentForPackage(context.getPackageName());
        launchIntent.putExtra(NOTIFICATION_TYPE, notificationType);
        launchIntent.setFlags(Intent.FLAG_ACTIVITY_NEW_TASK);

        PendingIntent resultPendingIntent =
                PendingIntent.getActivity(
                        context,
                        retentionNotification.getNotificationId(),
                        launchIntent,
                        PendingIntent.FLAG_UPDATE_CURRENT
                                | IntentUtils.getPendingIntentMutabilityFlag(false));

        builder.setContentIntent(resultPendingIntent);

        return builder.build();
    }

    public static String getNotificationText(Context context, String notificationType) {
        DatabaseHelper mDatabaseHelper = DatabaseHelper.getInstance();
        switch (notificationType) {
            case HOUR_3:
                if (OnboardingPrefManager.getInstance().isBraveStatsEnabled()) {
                    long adsTrackersCount = mDatabaseHelper.getAllStats().size();
                    if (adsTrackersCount >= 5) {
                        return String.format(
                                context.getResources()
                                        .getString(R.string.notification_hour_3_text_1),
                                adsTrackersCount);
                    } else {
                        return context.getResources()
                                .getString(R.string.notification_hour_3_text_2);
                    }
                } else {
                    return context.getResources().getString(R.string.notification_hour_3_text_3);
                }
            case HOUR_24:
                if (OnboardingPrefManager.getInstance().isBraveStatsEnabled()) {
                    Pair<String, String> dataSavedPair =
                            BraveStatsUtil.getBraveStatsStringFormNumberPair(
                                    mDatabaseHelper.getTotalSavedBandwidth(), true);
                    return String.format(
                            context.getResources().getString(R.string.notification_hour_24_text_1),
                            dataSavedPair.first,
                            dataSavedPair.second);
                } else {
                    return context.getResources().getString(R.string.notification_hour_24_text_2);
                }
            case EVERY_SUNDAY:
                long adsTrackersCountWeekly =
                        mDatabaseHelper
                                .getAllStatsWithDate(
                                        BraveStatsUtil.getCalculatedDate("yyyy-MM-dd", -7),
                                        BraveStatsUtil.getCalculatedDate("yyyy-MM-dd", 0))
                                .size();
                return String.format(
                        context.getResources().getString(R.string.notification_weekly_stats),
                        adsTrackersCountWeekly);
            case DAY_6:
                return context.getResources().getString(R.string.notification_marketing);
            case DAY_10:
            case DAY_30:
            case DAY_35:
                return context.getResources().getString(R.string.notification_rewards);
            case DORMANT_USERS_DAY_14:
                return context.getResources()
                        .getString(R.string.dormant_users_engagement_notification_body_1);
            case DORMANT_USERS_DAY_25:
                return context.getResources()
                        .getString(R.string.dormant_users_engagement_notification_body_2);
            case DORMANT_USERS_DAY_40:
                return context.getResources()
                        .getString(R.string.dormant_users_engagement_notification_body_3);
        }
        return "";
    }

    // FlyWeb A1: FlyWeb sends no notifications to bring people back (Brave's retention ones at 3 h,
    // 24 h and 6, 10, 30 and 35 days, the weekly stats one and the dormant users ones). Every
    // caller goes through these, so no alarm is ever set, also after an upgrade.
    public static void scheduleNotification(Context context, String notificationType) {}

    public static void scheduleNotificationWithTime(
            Context context, String notificationType, long timeInMilliseconds) {}

    public static void scheduleNotificationForEverySunday(
            Context context, String notificationType) {}

    // FlyWeb A1: no "come back" notifications for dormant users. Every caller (first run, package
    // upgrade, the dialog and the QA switch) goes through here, so nothing is ever scheduled.
    public static void scheduleDormantUsersNotifications(Context context) {}
}
