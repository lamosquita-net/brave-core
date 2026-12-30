/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

package org.chromium.chrome.browser.ntp;

import static org.chromium.ui.base.ViewUtils.dpToPx;

import android.app.Activity;
import android.graphics.Bitmap;
import android.util.Pair;
import android.view.LayoutInflater;
import android.view.View;
import android.view.ViewGroup;
import android.widget.LinearLayout;
import android.widget.TextView;

import androidx.annotation.NonNull;
import androidx.recyclerview.widget.RecyclerView;

import org.chromium.base.Log;
import org.chromium.base.task.PostTask;
import org.chromium.base.task.TaskTraits;
import org.chromium.chrome.R;
import org.chromium.chrome.browser.brave_stats.BraveStatsUtil;
import org.chromium.chrome.browser.ntp_background_images.NTPBackgroundImagesBridge;
import org.chromium.chrome.browser.ntp_background_images.model.BackgroundImage;
import org.chromium.chrome.browser.ntp_background_images.model.ImageCredit;
import org.chromium.chrome.browser.ntp_background_images.model.NTPImage;
import org.chromium.chrome.browser.ntp_background_images.model.SponsoredTab;
import org.chromium.chrome.browser.ntp_background_images.model.Wallpaper;
import org.chromium.chrome.browser.ntp_background_images.util.NTPImageUtil;
import org.chromium.chrome.browser.preferences.BravePref;
import org.chromium.chrome.browser.profiles.ProfileManager;
import org.chromium.chrome.browser.settings.BackgroundImagesPreferences;
import org.chromium.chrome.browser.settings.SettingsNavigationFactory;
import org.chromium.chrome.browser.util.BraveTouchUtils;
import org.chromium.chrome.browser.util.TabUtils;
import org.chromium.components.user_prefs.UserPrefs;

import java.util.List;

public class BraveNtpAdapter extends RecyclerView.Adapter<RecyclerView.ViewHolder> {
    private final Activity mActivity;
    private final View mMvTilesContainerLayout;
    private NTPImage mNtpImage;
    private final SponsoredTab mSponsoredTab;
    private Bitmap mSponsoredLogo;
    private Wallpaper mWallpaper;
    private final NTPBackgroundImagesBridge mNTPBackgroundImagesBridge;
    private final OnBraveNtpListener mOnBraveNtpListener;
    private boolean mIsTopSitesEnabled;
    private boolean mIsBraveStatsEnabled;
    private int mRecyclerViewHeight;
    private int mStatsHeight;
    private int mTopSitesHeight;
    private int mTopMarginImageCredit;
    private float mImageCreditAlpha = 1f;
    private RecyclerView mRecyclerView;

    // FlyWeb: no Brave News; the NTP list is stats, top sites and image credit only.
    private static final int TYPE_STATS = 1;
    private static final int TYPE_TOP_SITES = 2;
    private static final int TYPE_IMAGE_CREDIT = 4;

    private static final int ONE_ITEM_SPACE = 1;
    private static final String TAG = "BraveNtpAdapter";

    static final int CARD_MARGIN_DP = 12;
    // FlyWeb: space between the two cards, and how wide they get in landscape and on tablets.
    private static final int CARD_GAP_DP = 8;
    private static final int CARD_MAX_WIDTH_DP = 480;

    public BraveNtpAdapter(
            Activity activity,
            OnBraveNtpListener onBraveNtpListener,
            View mvTilesContainerLayout,
            NTPImage ntpImage,
            SponsoredTab sponsoredTab,
            Wallpaper wallpaper,
            Bitmap sponsoredLogo,
            NTPBackgroundImagesBridge nTPBackgroundImagesBridge,
            int recyclerViewHeight,
            boolean isTopSitesEnabled,
            boolean isBraveStatsEnabled) {
        mActivity = activity;
        mOnBraveNtpListener = onBraveNtpListener;
        mMvTilesContainerLayout = mvTilesContainerLayout;
        mNtpImage = ntpImage;
        mSponsoredTab = sponsoredTab;
        mWallpaper = wallpaper;
        mSponsoredLogo = sponsoredLogo;
        mNTPBackgroundImagesBridge = nTPBackgroundImagesBridge;
        mRecyclerViewHeight = recyclerViewHeight;
        mIsTopSitesEnabled = isTopSitesEnabled;
        mIsBraveStatsEnabled = isBraveStatsEnabled;
    }

    @Override
    public void onBindViewHolder(@NonNull RecyclerView.ViewHolder holder, int position) {
        if (holder instanceof StatsViewHolder) {
            StatsViewHolder statsViewHolder = (StatsViewHolder) holder;

            List<Pair<String, String>> statsPairs = BraveStatsUtil.getStatsPairs();

            statsViewHolder.mAdsBlockedCountTv.setText(statsPairs.get(0).first);
            statsViewHolder.mDataSavedValueTv.setText(statsPairs.get(1).first);
            statsViewHolder.mEstTimeSavedCountTv.setText(statsPairs.get(2).first);
            statsViewHolder.mAdsBlockedCountTextTv.setText(statsPairs.get(0).second);
            statsViewHolder.mDataSavedValueTextTv.setText(statsPairs.get(1).second);
            statsViewHolder.mEstTimeSavedCountTextTv.setText(statsPairs.get(2).second);

            int width = setCardLayout(statsViewHolder.mNtpStatsLayout, CARD_MARGIN_DP);
            statsViewHolder.mNtpStatsLayout.setOnClickListener(
                    view -> {
                        mOnBraveNtpListener.checkForBraveStats();
                    });

            mStatsHeight =
                    NTPImageUtil.getViewHeight(statsViewHolder.itemView, width)
                            + dpToPx(mActivity, CARD_MARGIN_DP);

        } else if (holder instanceof TopSitesViewHolder) {
            int topMarginDp = isStatsEnabled() ? CARD_GAP_DP : CARD_MARGIN_DP;
            int width = setCardLayout(mMvTilesContainerLayout, topMarginDp);
            mMvTilesContainerLayout.setBackgroundResource(R.drawable.flyweb_ntp_tarjeta);
            mTopSitesHeight =
                    NTPImageUtil.getViewHeight(holder.itemView, width)
                            + dpToPx(mActivity, topMarginDp);

        } else if (holder instanceof ImageCreditViewHolder) {
            ImageCreditViewHolder imageCreditViewHolder = (ImageCreditViewHolder) holder;

            if (UserPrefs.get(ProfileManager.getLastUsedRegularProfile())
                            .getBoolean(BravePref.NEW_TAB_PAGE_SHOW_BACKGROUND_IMAGE)
                    && mSponsoredTab != null
                    && NTPImageUtil.shouldEnableNTPFeature()) {
                if (mNtpImage instanceof BackgroundImage) {
                    ImageCredit credit = ((BackgroundImage) mNtpImage).getImageCredit();
                    if (credit != null) {
                        imageCreditViewHolder.mCreditTv.setText(credit.getName());
                        imageCreditViewHolder.mCreditTv.setVisibility(View.VISIBLE);
                        imageCreditViewHolder.mCreditTv.setOnClickListener(
                                view -> TabUtils.openUrlInSameTab(credit.getUrl()));
                    }
                }
            }
            imageCreditViewHolder.mCustomizeTv.setOnClickListener(
                    view ->
                            SettingsNavigationFactory.createSettingsNavigation()
                                    .startSettings(mActivity, BackgroundImagesPreferences.class));

            if (mRecyclerViewHeight > 0) {
                LinearLayout.LayoutParams layoutParams =
                        new LinearLayout.LayoutParams(LinearLayout.LayoutParams.MATCH_PARENT,
                                LinearLayout.LayoutParams.WRAP_CONTENT);

                mTopMarginImageCredit =
                        mRecyclerViewHeight
                                - NTPImageUtil.getViewHeight(
                                        imageCreditViewHolder.itemView, getRecyclerViewWidth());

                if (isStatsEnabled()) {
                    mTopMarginImageCredit -= mStatsHeight;
                }

                if (mIsTopSitesEnabled) {
                    mTopMarginImageCredit -= mTopSitesHeight;
                }

                if (mTopMarginImageCredit < 0) {
                    mTopMarginImageCredit = 0;
                }

                layoutParams.setMargins(0, mTopMarginImageCredit, 0, 0);

                imageCreditViewHolder.mNtpImageCreditLayout.setLayoutParams(layoutParams);
            }
            imageCreditViewHolder.mNtpImageCreditLayout.setAlpha(mImageCreditAlpha);
        }
    }

    @Override
    public void onAttachedToRecyclerView(@NonNull RecyclerView recyclerView) {
        super.onAttachedToRecyclerView(recyclerView);
        mRecyclerView = recyclerView;
    }

    private int getRecyclerViewWidth() {
        return mRecyclerView == null ? 0 : mRecyclerView.getWidth();
    }

    /** Places a card of the new tab page; returns its width, or 0 when it is not known yet. */
    private int setCardLayout(View card, int topMarginDp) {
        int margin = dpToPx(mActivity, CARD_MARGIN_DP);
        int available = getRecyclerViewWidth() - 2 * margin;
        int width = available > 0 ? Math.min(available, dpToPx(mActivity, CARD_MAX_WIDTH_DP)) : 0;
        LinearLayout.LayoutParams layoutParams =
                new LinearLayout.LayoutParams(
                        width > 0 ? width : LinearLayout.LayoutParams.MATCH_PARENT,
                        LinearLayout.LayoutParams.WRAP_CONTENT);
        layoutParams.setMargins(margin, dpToPx(mActivity, topMarginDp), margin, 0);
        card.setLayoutParams(layoutParams);
        return width;
    }

    @Override
    public int getItemCount() {
        int statsCount = getStatsCount();
        int topSitesCount = getTopSitesCount();
        return statsCount + topSitesCount + ONE_ITEM_SPACE;
    }

    @NonNull
    @Override
    public RecyclerView.ViewHolder onCreateViewHolder(ViewGroup parent, int viewType) {
        View view;
        if (viewType == TYPE_STATS) {
            view = LayoutInflater.from(parent.getContext())
                           .inflate(R.layout.brave_stats_layout, parent, false);
            return new StatsViewHolder(view);

        } else if (viewType == TYPE_TOP_SITES) {
            // mMvTilesContainerLayout may have been placed in the NTP layout tree by
            // initializeSiteSectionView (via ViewStub inflation). Detach it first so
            // RecyclerView can adopt it as an item view without an "already has a parent" error.
            ViewGroup existingParent = (ViewGroup) mMvTilesContainerLayout.getParent();
            if (existingParent != null) existingParent.removeView(mMvTilesContainerLayout);
            return new TopSitesViewHolder(mMvTilesContainerLayout);

        } else {
            view = LayoutInflater.from(parent.getContext())
                           .inflate(R.layout.ntp_image_credit, parent, false);
            return new ImageCreditViewHolder(view);
        }
    }

    @Override
    public int getItemViewType(int position) {
        int statsCount = getStatsCount();
        int topSitesCount = getTopSitesCount();

        if (position == 0 && statsCount == 1) {
            return TYPE_STATS;
        } else if (topSitesCount == 1 && position == statsCount) {
            return TYPE_TOP_SITES;
        } else {
            return TYPE_IMAGE_CREDIT;
        }
    }

    public int getStatsCount() {
        return isStatsEnabled() ? 1 : 0;
    }

    // Will be used in privacy hub feature
    private boolean isStatsEnabled() {
        return mIsBraveStatsEnabled;
    }

    public int getTopSitesCount() {
        return mIsTopSitesEnabled ? 1 : 0;
    }

    public int getTopItemsCount() {
        return getStatsCount() + getTopSitesCount();
    }

    public void setTopSitesEnabled(boolean isTopSitesEnabled) {
        if (mIsTopSitesEnabled != isTopSitesEnabled) {
            mIsTopSitesEnabled = isTopSitesEnabled;
            if (mIsTopSitesEnabled) {
                notifyItemInserted(getStatsCount());
            } else {
                notifyItemRemoved(getStatsCount());
            }
            // Rebind items shifted by the insert/remove above so they're positioned correctly.
            notifyItemRangeChanged(
                    getStatsCount(), getStatsCount() + getTopSitesCount() + ONE_ITEM_SPACE);
        }
    }

    public void setBraveStatsEnabled(boolean isBraveStatsEnabled) {
        if (mIsBraveStatsEnabled != isBraveStatsEnabled) {
            mIsBraveStatsEnabled = isBraveStatsEnabled;
            if (mIsBraveStatsEnabled) {
                notifyItemInserted(getStatsCount());
            } else {
                notifyItemRemoved(getStatsCount());
            }
            // Rebind items shifted by the insert/remove above so they're positioned correctly.
            notifyItemRangeChanged(
                    getStatsCount(), getStatsCount() + getTopSitesCount() + ONE_ITEM_SPACE);
        }
    }

    public int getTopMarginImageCredit() {
        return mTopMarginImageCredit;
    }

    public void setSponsoredLogo(Wallpaper wallpaper, Bitmap sponsoredLogo) {
        mWallpaper = wallpaper;
        mSponsoredLogo = sponsoredLogo;
        notifyItemChanged(getStatsCount() + getTopSitesCount());
    }

    public void setNtpImage(NTPImage ntpImage) {
        mNtpImage = ntpImage;
        notifyItemChanged(getStatsCount() + getTopSitesCount());
    }

    public void setImageCreditAlpha(float alpha) {
        if (mImageCreditAlpha == alpha) {
            return;
        }
        // We have to use PostTask otherwise it's possible to get IllegalStateException
        // during a call to notifyItemChanged when scrolling is in progress, see details
        // here https://github.com/brave/brave-browser/issues/29343
        PostTask.postTask(TaskTraits.UI_DEFAULT, () -> {
            mImageCreditAlpha = alpha;
            try {
                notifyItemChanged(getStatsCount() + getTopSitesCount());
            } catch (IllegalStateException e) {
                Log.e(TAG, "setImageCreditAlpha: " + e.getMessage());
            }
        });
    }

    public void setRecyclerViewHeight(int recyclerViewHeight) {
        mRecyclerViewHeight = recyclerViewHeight;
        int count = getStatsCount() + getTopSitesCount() + ONE_ITEM_SPACE;
        if (getItemCount() > count) {
            count += 1;
        }
        notifyItemRangeChanged(0, count);
    }

    public static class StatsViewHolder extends RecyclerView.ViewHolder {
        LinearLayout mNtpStatsLayout;
        TextView mAdsBlockedCountTv;
        TextView mAdsBlockedCountTextTv;
        TextView mDataSavedValueTv;
        TextView mDataSavedValueTextTv;
        TextView mEstTimeSavedCountTv;
        TextView mEstTimeSavedCountTextTv;

        StatsViewHolder(View itemView) {
            super(itemView);
            this.mNtpStatsLayout = (LinearLayout) itemView.findViewById(R.id.ntp_stats_layout);
            this.mAdsBlockedCountTv =
                    (TextView) itemView.findViewById(R.id.brave_stats_text_ads_count);
            this.mAdsBlockedCountTextTv =
                    (TextView) itemView.findViewById(R.id.brave_stats_text_ads_count_text);
            this.mDataSavedValueTv =
                    (TextView) itemView.findViewById(R.id.brave_stats_data_saved_value);
            this.mDataSavedValueTextTv =
                    (TextView) itemView.findViewById(R.id.brave_stats_data_saved_value_text);
            this.mEstTimeSavedCountTv =
                    (TextView) itemView.findViewById(R.id.brave_stats_text_time_count);
            this.mEstTimeSavedCountTextTv =
                    (TextView) itemView.findViewById(R.id.brave_stats_text_time_count_text);
        }
    }

    public static class TopSitesViewHolder extends RecyclerView.ViewHolder {
        TopSitesViewHolder(View itemView) {
            super(itemView);
        }
    }

    public static class ImageCreditViewHolder extends RecyclerView.ViewHolder {
        LinearLayout mNtpImageCreditLayout;
        TextView mCreditTv;
        TextView mCustomizeTv;

        ImageCreditViewHolder(View itemView) {
            super(itemView);
            this.mNtpImageCreditLayout =
                    (LinearLayout) itemView.findViewById(R.id.ntp_image_credit_layout);
            this.mCreditTv = (TextView) itemView.findViewById(R.id.credit_text);
            this.mCustomizeTv = (TextView) itemView.findViewById(R.id.flyweb_ntp_customize);
            BraveTouchUtils.ensureMinTouchTarget(this.mCreditTv);
            BraveTouchUtils.ensureMinTouchTarget(this.mCustomizeTv);
        }
    }
}
