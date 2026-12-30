/* Copyright (c) 2020 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

package org.chromium.chrome.browser.suggestions.tile;

import android.content.Context;
import android.content.res.ColorStateList;
import android.graphics.Color;
import android.util.AttributeSet;
import android.view.View;
import android.widget.ImageView;
import android.widget.TextView;

import androidx.annotation.VisibleForTesting;
import androidx.core.widget.ImageViewCompat;

import org.chromium.build.annotations.NullMarked;
import org.chromium.build.annotations.Nullable;
import org.chromium.chrome.R;
import org.chromium.chrome.browser.ntp.NtpUtil;
import org.chromium.components.browser_ui.widget.tile.TileView;

@NullMarked
public class BraveTileView extends TileView {
    public BraveTileView(Context context, AttributeSet attrs) {
        super(context, attrs);
    }

    @VisibleForTesting
    @Override
    protected void onFinishInflate() {
        super.onFinishInflate();
        // FlyWeb: the card behind the tiles is light in both themes, and so are their circles.
        View background = findViewById(R.id.tile_view_icon_background);
        if (background != null) {
            background.setBackgroundTintList(ColorStateList.valueOf(Color.WHITE));
        }
    }

    @Override
    public void setIconTint(@Nullable ColorStateList color) {
        super.setIconTint(
                color == null
                        ? null
                        : ColorStateList.valueOf(getContext().getColor(R.color.flyweb_ntp_texto)));
    }

    @Override
    public void togglePinnedShortcutBadge(boolean isVisible) {
        // In "Show shortcuts" mode every tile is a custom link, so the badge that distinguishes
        // manually-added shortcuts from frequently-visited ones is redundant on every tile. Only
        // show it in the mode where both kinds of tile can appear together.
        super.togglePinnedShortcutBadge(
                isVisible && NtpUtil.getTopSitesDisplayMode() != NtpUtil.TOP_SITES_MODE_SHORTCUTS);
    }

    @Override
    public void setTitle(String title, int titleLines) {
        super.setTitle(title, titleLines);
        // FlyWeb: the tiles are always on a light card, with or without a photo behind it.
        TextView titleView = findViewById(R.id.tile_view_title);
        titleView.setTextAppearance(R.style.BraveSuggestionsTilesText);
        // Add bottom padding to the text view
        int bottomPadding =
                getResources()
                        .getDimensionPixelSize(
                                R.dimen.tile_view_icon_background_margin_top_modern);
        titleView.setPadding(
                titleView.getPaddingLeft(),
                titleView.getPaddingTop(),
                titleView.getPaddingRight(),
                bottomPadding);

        // Get the text color from the TextView after TextAppearance is applied
        // and use it for the icon tint to match the text color
        ImageView pinnedShortcutBadgeView = findViewById(R.id.pinned_shortcut_badge);
        if (pinnedShortcutBadgeView != null) {
            ColorStateList textColors = titleView.getTextColors();
            ImageViewCompat.setImageTintList(pinnedShortcutBadgeView, textColors);
        }
    }
}
