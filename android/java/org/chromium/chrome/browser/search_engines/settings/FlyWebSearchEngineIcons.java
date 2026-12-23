/* Copyright (c) 2026 lamosquita. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

package org.chromium.chrome.browser.search_engines.settings;

import android.widget.ImageView;

import androidx.annotation.DrawableRes;

import org.chromium.build.annotations.NullMarked;
import org.chromium.build.annotations.Nullable;
import org.chromium.chrome.browser.profiles.Profile;
import org.chromium.chrome.browser.search_engines.R;
import org.chromium.chrome.browser.search_engines.TemplateUrlServiceFactory;
import org.chromium.components.search_engines.TemplateUrl;

/**
 * FlyWeb A1: the one table of search engine icons, all bundled in the app, so no icon is ever
 * fetched from the network. Used by the search engine settings (BraveSearchEngineAdapter), the
 * quick search bar and its settings (QuickSearchEnginesUtil.loadSearchEngineLogo).
 *
 * <p>Engines are matched by prepopulated id, never by name or keyword: custom engines have
 * prepopulated id 0, so one called "DuckDuckGo" keeps the generic icon.
 *
 * <p>The DuckDuckGo, Qwant and Ecosia icons are decoded as is from Brave's iOS search plugins; see
 * android/FLYWEB-DEPENDENCIAS.md.
 */
@NullMarked
public final class FlyWebSearchEngineIcons {
    // Ids from brave/components/search_engines/brave_prepopulated_engines.h.
    private static final int GOOGLE = 1;
    private static final int BING = 3;
    private static final int ECOSIA = 101;
    private static final int DUCKDUCKGO = 501;
    private static final int QWANT = 507;
    private static final int STARTPAGE = 511;
    private static final int DUCKDUCKGO_DE = 516;
    private static final int DUCKDUCKGO_AU_NZ_IE = 517;
    private static final int BRAVE = 551;

    // The quick search bar adds YouTube itself (QuickSearchEnginesUtil.handleYtSearchEngine());
    // it is not a template URL, so it is matched by this keyword only when no engine has it.
    private static final String YOUTUBE_QUICK_SEARCH_KEYWORD = ":yt";

    private FlyWebSearchEngineIcons() {}

    /** Returns the bundled icon of a prepopulated engine, or 0 if it has none. */
    public static @DrawableRes int getIconForPrepopulatedId(int prepopulatedId) {
        switch (prepopulatedId) {
            case GOOGLE:
                return org.chromium.components.search_engines.R.drawable.ic_logo_googleg_20dp;
            case BING:
                return R.drawable.ic_microsoft_color;
            case ECOSIA:
                return R.drawable.ic_flyweb_search_engine_ecosia;
            case DUCKDUCKGO:
            case DUCKDUCKGO_DE:
            case DUCKDUCKGO_AU_NZ_IE:
                return R.drawable.ic_flyweb_search_engine_duckduckgo;
            case QWANT:
                return R.drawable.ic_flyweb_search_engine_qwant;
            case STARTPAGE:
                return R.drawable.ic_startpage_color;
            case BRAVE:
                return R.drawable.ic_social_brave_release_favicon_fullheight_color;
            default:
                return 0;
        }
    }

    /** Sets the bundled icon of the engine with this keyword. Returns false if it has none. */
    public static boolean setIcon(Profile profile, ImageView view, @Nullable String keyword) {
        if (keyword == null) {
            return false;
        }
        TemplateUrl templateUrl =
                TemplateUrlServiceFactory.getForProfile(profile).getTemplateUrlForKeyword(keyword);
        int icon =
                templateUrl != null
                        ? getIconForPrepopulatedId(templateUrl.getPrepopulatedId())
                        : YOUTUBE_QUICK_SEARCH_KEYWORD.equals(keyword)
                                ? R.drawable.ic_social_youtube
                                : 0;
        if (icon == 0) {
            return false;
        }
        view.setImageResource(icon);
        return true;
    }
}
