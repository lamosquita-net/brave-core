/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

package org.chromium.brave.browser.custom_search_engines;

import android.content.Context;
import android.widget.ImageView;

import org.chromium.base.ContextUtils;
import org.chromium.build.annotations.NullMarked;
import org.chromium.build.annotations.Nullable;
import org.chromium.chrome.browser.ui.favicon.FaviconUtils;
import org.chromium.components.favicon.LargeIconBridge;
import org.chromium.components.search_engines.TemplateUrlService;

import java.util.Set;

@NullMarked
public class CustomSearchEnginesManager {
    public static String KEYWORD = "keyword";

    private static @Nullable CustomSearchEnginesManager sInstance;
    private final CustomSearchEnginesPrefManager mCustomSearchEnginesPrefManager;

    private CustomSearchEnginesManager() {
        mCustomSearchEnginesPrefManager = CustomSearchEnginesPrefManager.getInstance();
    }

    public static CustomSearchEnginesManager getInstance() {
        if (sInstance == null) {
            sInstance = new CustomSearchEnginesManager();
        }
        return sInstance;
    }

    public boolean addCustomSearchEngine(
            TemplateUrlService templateUrlService, String title, String keyword, String url) {
        String queryReplacedUrl = url.replace("%s", "{searchTerms}");
        boolean isAdded = templateUrlService.addSearchEngine(title, keyword, queryReplacedUrl);
        if (isAdded) {
            Set<String> keywords = mCustomSearchEnginesPrefManager.getCustomSearchEngines();
            keywords.add(keyword);
            mCustomSearchEnginesPrefManager.saveCustomSearchEngines(keywords);
        }
        return isAdded;
    }

    public boolean isCustomSearchEngine(String searchEngineKeyword) {
        return mCustomSearchEnginesPrefManager
                .getCustomSearchEngines()
                .contains(searchEngineKeyword);
    }

    public boolean removeCustomSearchEngine(
            TemplateUrlService templateUrlService, String searchEngineKeyword) {
        boolean isRemoved = templateUrlService.removeSearchEngine(searchEngineKeyword);
        if (isRemoved) {
            Set<String> keywords = mCustomSearchEnginesPrefManager.getCustomSearchEngines();
            if (keywords.remove(searchEngineKeyword)) {
                mCustomSearchEnginesPrefManager.saveCustomSearchEngines(keywords);
            }
        }
        return isRemoved;
    }

    public boolean updateCustomSearchEngine(
            TemplateUrlService templateUrlService,
            String searchEngineKeyword,
            String title,
            String newSearchEngineKeyword,
            String url) {
        String queryReplacedUrl = url.replace("%s", "{searchTerms}");
        boolean isUpdated =
                templateUrlService.editSearchEngine(
                        searchEngineKeyword, title, newSearchEngineKeyword, queryReplacedUrl);
        if (isUpdated) {
            Set<String> keywords = mCustomSearchEnginesPrefManager.getCustomSearchEngines();
            if (keywords.remove(searchEngineKeyword)) {
                keywords.add(newSearchEngineKeyword);
                mCustomSearchEnginesPrefManager.saveCustomSearchEngines(keywords);
            }
        }
        return isUpdated;
    }

    // FlyWeb A1: no network for logos. Brave asked Google's favicon server (t0.gstatic.com) for
    // every custom engine; the user adds them, so none has a logo in the app and all of them get
    // the generic favicon.
    public void loadSearchEngineLogo(
            LargeIconBridge largeIconBridge,
            TemplateUrlService templateUrlService,
            ImageView logoView,
            String searchKeyword) {
        Context context = ContextUtils.getApplicationContext();
        int uiElementSizeInPx = 24;
        logoView.setImageBitmap(
                FaviconUtils.createGenericFaviconBitmap(context, uiElementSizeInPx, null));
    }
}
