/* Copyright (c) 2026 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

package org.chromium.chrome.browser.suggestions.mostvisited;

import static org.junit.Assert.assertEquals;
import static org.junit.Assert.assertTrue;
import static org.mockito.ArgumentCaptor.forClass;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.ArgumentMatchers.anyBoolean;
import static org.mockito.ArgumentMatchers.eq;
import static org.mockito.Mockito.never;
import static org.mockito.Mockito.times;
import static org.mockito.Mockito.verify;

import org.junit.After;
import org.junit.Before;
import org.junit.Rule;
import org.junit.Test;
import org.junit.runner.RunWith;
import org.mockito.ArgumentCaptor;
import org.mockito.Mock;
import org.mockito.junit.MockitoJUnit;
import org.mockito.junit.MockitoRule;
import org.robolectric.annotation.Config;

import org.chromium.base.BravePreferenceKeys;
import org.chromium.base.test.BaseRobolectricTestRunner;
import org.chromium.chrome.browser.ntp.NtpUtil;
import org.chromium.chrome.browser.preferences.ChromeSharedPreferences;
import org.chromium.chrome.browser.suggestions.SiteSuggestion;
import org.chromium.chrome.browser.suggestions.tile.TileSource;
import org.chromium.url.GURL;

import java.util.ArrayList;
import java.util.List;

/**
 * Unit tests for {@link BraveMostVisitedSites}.
 *
 * <p>Tests the Java-level tile filtering that separates "Show shortcuts" (custom links only) from
 * "Show frequently visited" (custom links first, then everything else) without relying on C++ {@code
 * EnableTileTypes()} changes.
 */
@RunWith(BaseRobolectricTestRunner.class)
@Config(manifest = Config.NONE)
public class BraveMostVisitedSitesTest {

    @Rule public final MockitoRule mMockitoRule = MockitoJUnit.rule();

    @Mock private MostVisitedSites mMockBridge;
    @Mock private MostVisitedSites.Observer mMockOuterObserver;

    private BraveMostVisitedSites mSubject;
    private MostVisitedSites.Observer mFilteringObserver;

    @Before
    public void setUp() {
        mSubject = new BraveMostVisitedSites(mMockBridge);
        mSubject.setObserver(mMockOuterObserver, 8);

        // Capture the FilteringObserver that BraveMostVisitedSites passed to the bridge.
        ArgumentCaptor<MostVisitedSites.Observer> captor =
                forClass(MostVisitedSites.Observer.class);
        verify(mMockBridge).setObserver(captor.capture(), eq(8));
        mFilteringObserver = captor.getValue();
    }

    @After
    public void tearDown() {
        ChromeSharedPreferences.getInstance()
                .removeKey(BravePreferenceKeys.BRAVE_NTP_TOP_SITES_DISPLAY_MODE);
        mSubject.destroy();
    }

    @Test
    public void testFilterForMode_shortcuts_keepsOnlyCustomLinks() {
        List<SiteSuggestion> mixed = mixedSuggestions();
        List<SiteSuggestion> result =
                BraveMostVisitedSites.filterForMode(mixed, NtpUtil.TOP_SITES_MODE_SHORTCUTS);
        assertTrue(
                "All filtered tiles must be CUSTOM_LINKS",
                allMatch(result, TileSource.CUSTOM_LINKS));
        assertEquals(1, result.size());
    }

    @Test
    public void testFilterForMode_frequent_putsCustomLinksFirst() {
        List<SiteSuggestion> mixed = mixedSuggestions();
        List<SiteSuggestion> result =
                BraveMostVisitedSites.filterForMode(mixed, NtpUtil.TOP_SITES_MODE_FREQUENT);
        assertEquals(3, result.size());
        assertEquals(TileSource.CUSTOM_LINKS, result.get(0).source);
        assertTrue(allMatch(result.subList(1, 3), TileSource.TOP_SITES));
    }

    @Test
    public void testFilterForMode_frequent_leavesOutSitesAlreadyAdded() {
        List<SiteSuggestion> all = new ArrayList<>();
        all.add(makeSuggestion("Mine", "https://www.example.com/", TileSource.CUSTOM_LINKS));
        all.add(makeSuggestion("Mine 2", "https://example.org/a", TileSource.CUSTOM_LINKS));
        all.add(makeSuggestion("No www", "https://example.com/", TileSource.TOP_SITES));
        all.add(makeSuggestion("http", "http://www.example.com/", TileSource.TOP_SITES));
        all.add(makeSuggestion("Slash", "https://www.example.org/a/", TileSource.TOP_SITES));
        all.add(makeSuggestion("Page", "https://example.com/other", TileSource.TOP_SITES));
        all.add(makeSuggestion("Subdomain", "https://m.example.com/", TileSource.TOP_SITES));
        List<SiteSuggestion> result =
                BraveMostVisitedSites.filterForMode(all, NtpUtil.TOP_SITES_MODE_FREQUENT);
        assertEquals(4, result.size());
        assertEquals("Mine", result.get(0).title);
        assertEquals("Mine 2", result.get(1).title);
        assertEquals("Page", result.get(2).title);
        assertEquals("Subdomain", result.get(3).title);
    }

    @Test
    public void testFilterForMode_shortcuts_emptyWhenNoCustomLinks() {
        List<SiteSuggestion> topSitesOnly =
                List.of(makeSuggestion("Example", "https://example.com", TileSource.TOP_SITES));
        List<SiteSuggestion> result =
                BraveMostVisitedSites.filterForMode(topSitesOnly, NtpUtil.TOP_SITES_MODE_SHORTCUTS);
        assertTrue("Shortcuts mode with no custom links must be empty", result.isEmpty());
    }

    @Test
    public void testFilterForMode_frequent_showsCustomLinksWithoutHistory() {
        List<SiteSuggestion> customOnly =
                List.of(makeSuggestion("My Site", "https://mysite.com", TileSource.CUSTOM_LINKS));
        List<SiteSuggestion> result =
                BraveMostVisitedSites.filterForMode(customOnly, NtpUtil.TOP_SITES_MODE_FREQUENT);
        assertEquals(1, result.size());
    }

    @Test
    public void testFilterForMode_shortcutsExcludesNonCustomSources() {
        List<SiteSuggestion> mixedSources = new ArrayList<>();
        mixedSources.add(makeSuggestion("Popular", "https://popular.com", TileSource.POPULAR));
        mixedSources.add(makeSuggestion("Top", "https://top.com", TileSource.TOP_SITES));
        mixedSources.add(makeSuggestion("Custom", "https://custom.com", TileSource.CUSTOM_LINKS));

        List<SiteSuggestion> shortcuts =
                BraveMostVisitedSites.filterForMode(mixedSources, NtpUtil.TOP_SITES_MODE_SHORTCUTS);
        assertEquals(1, shortcuts.size());
        assertEquals(TileSource.CUSTOM_LINKS, shortcuts.get(0).source);
    }

    @Test
    public void testFilterForMode_frequentIncludesNonCustomSources() {
        // Frequent mode isn't just TOP_SITES: fallback sources like POPULAR must still show up
        // for profiles with little or no browsing history.
        List<SiteSuggestion> mixedSources = new ArrayList<>();
        mixedSources.add(makeSuggestion("Popular", "https://popular.com", TileSource.POPULAR));
        mixedSources.add(makeSuggestion("Top", "https://top.com", TileSource.TOP_SITES));
        mixedSources.add(makeSuggestion("Custom", "https://custom.com", TileSource.CUSTOM_LINKS));

        List<SiteSuggestion> frequent =
                BraveMostVisitedSites.filterForMode(mixedSources, NtpUtil.TOP_SITES_MODE_FREQUENT);
        assertEquals(3, frequent.size());
        assertEquals(TileSource.CUSTOM_LINKS, frequent.get(0).source);
        assertEquals(TileSource.POPULAR, frequent.get(1).source);
    }

    @Test
    public void testBridgeCallbackFiltersForCurrentMode_defaultFrequentMode() {
        mFilteringObserver.onSiteSuggestionsAvailable(false, mixedSuggestions());

        ArgumentCaptor<List<SiteSuggestion>> captor = captorForSuggestions();
        verify(mMockOuterObserver).onSiteSuggestionsAvailable(eq(false), captor.capture());
        List<SiteSuggestion> delivered = captor.getValue();
        assertEquals(3, delivered.size());
        assertEquals(TileSource.CUSTOM_LINKS, delivered.get(0).source);
    }

    @Test
    public void testBridgeCallbackFiltersForCurrentMode_frequentMode() {
        NtpUtil.setTopSitesDisplayMode(NtpUtil.TOP_SITES_MODE_FREQUENT);
        mFilteringObserver.onSiteSuggestionsAvailable(true, mixedSuggestions());

        ArgumentCaptor<List<SiteSuggestion>> captor = captorForSuggestions();
        verify(mMockOuterObserver).onSiteSuggestionsAvailable(eq(true), captor.capture());
        List<SiteSuggestion> delivered = captor.getValue();
        assertEquals(3, delivered.size());
        assertEquals(TileSource.CUSTOM_LINKS, delivered.get(0).source);
    }

    @Test
    public void testModeChangeRefiltersCachedTiles() {
        // Start in frequent mode (default), receive tiles.
        mFilteringObserver.onSiteSuggestionsAvailable(false, mixedSuggestions());

        // Now switch to shortcuts mode — outer observer should be called again without any new
        // bridge callback, using the cached raw tile list.
        NtpUtil.setTopSitesDisplayMode(NtpUtil.TOP_SITES_MODE_SHORTCUTS);

        ArgumentCaptor<List<SiteSuggestion>> captor = captorForSuggestions();
        // Called once initially (frequent) and once on mode change (shortcuts).
        verify(mMockOuterObserver, times(2))
                .onSiteSuggestionsAvailable(anyBoolean(), captor.capture());
        List<SiteSuggestion> secondCall = captor.getAllValues().get(1);
        assertTrue(
                "After mode change, only CUSTOM_LINKS tiles",
                allMatch(secondCall, TileSource.CUSTOM_LINKS));
        assertEquals(1, secondCall.size());
    }

    @Test
    public void testModeChangeWithNoCachedTiles_doesNotNotify() {
        // No bridge callback yet, so there's nothing to re-filter. Notifying here would flash an
        // empty list right before the bridge's first real callback (which already applies the
        // current mode) arrives.
        NtpUtil.setTopSitesDisplayMode(NtpUtil.TOP_SITES_MODE_SHORTCUTS);

        verify(mMockOuterObserver, never()).onSiteSuggestionsAvailable(anyBoolean(), any());
    }

    @Test
    public void testIconCallbackPassedThrough() {
        GURL url = new GURL("https://example.com");
        mFilteringObserver.onIconMadeAvailable(url);
        verify(mMockOuterObserver).onIconMadeAvailable(url);
    }

    @Test
    public void testSwitchingModesTwice_correctFinalState() {
        // Receive tiles then flip mode twice: frequent (default) → frequent (explicit,
        // exercising the write path) → shortcuts.
        mFilteringObserver.onSiteSuggestionsAvailable(false, mixedSuggestions());

        NtpUtil.setTopSitesDisplayMode(NtpUtil.TOP_SITES_MODE_FREQUENT);
        NtpUtil.setTopSitesDisplayMode(NtpUtil.TOP_SITES_MODE_SHORTCUTS);

        ArgumentCaptor<List<SiteSuggestion>> captor = captorForSuggestions();
        verify(mMockOuterObserver, times(3))
                .onSiteSuggestionsAvailable(anyBoolean(), captor.capture());

        List<SiteSuggestion> thirdCall = captor.getAllValues().get(2);
        assertTrue(
                "Final mode is SHORTCUTS, expect CUSTOM_LINKS only",
                allMatch(thirdCall, TileSource.CUSTOM_LINKS));
    }

    private static List<SiteSuggestion> mixedSuggestions() {
        List<SiteSuggestion> list = new ArrayList<>();
        list.add(
                makeSuggestion(
                        "My shortcut", "https://shortcut.example.com", TileSource.CUSTOM_LINKS));
        list.add(makeSuggestion("News", "https://news.example.com", TileSource.TOP_SITES));
        list.add(makeSuggestion("Video", "https://video.example.com", TileSource.TOP_SITES));
        return list;
    }

    private static SiteSuggestion makeSuggestion(String title, String url, int source) {
        return new SiteSuggestion(
                title, new GURL(url), /* titleSource= */ 0, source, /* sectionType= */ 0);
    }

    private static boolean allMatch(List<SiteSuggestion> list, int source) {
        for (SiteSuggestion s : list) {
            if (s.source != source) return false;
        }
        return true;
    }

    @SuppressWarnings("unchecked")
    private static ArgumentCaptor<List<SiteSuggestion>> captorForSuggestions() {
        return (ArgumentCaptor<List<SiteSuggestion>>) (ArgumentCaptor<?>) forClass(List.class);
    }
}
