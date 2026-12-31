/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

package org.chromium.chrome.browser.safe_browsing.settings;

import android.content.Context;
import android.util.AttributeSet;
import android.view.View;

import androidx.preference.PreferenceViewHolder;

import org.chromium.chrome.browser.safe_browsing.BraveSafeBrowsingLists;
import org.chromium.components.browser_ui.widget.RadioButtonWithDescription;
import org.chromium.components.browser_ui.widget.RadioButtonWithDescriptionAndAuxButton;

public class BraveRadioButtonGroupSafeBrowsingPreference
        extends RadioButtonGroupSafeBrowsingPreference {
    private static final long WARNING_REFRESH_MS = 3000;

    private final String mNoProtectionSummary;
    private Runnable mUpdateSummary;

    public BraveRadioButtonGroupSafeBrowsingPreference(Context context, AttributeSet attrs) {
        super(context, attrs);

        mNoProtectionSummary =
                context.getResources()
                        .getString(R.string.brave_safe_browsing_no_protection_summary);
    }

    @Override
    public void onBindViewHolder(PreferenceViewHolder holder) {
        super.onBindViewHolder(holder);
        RadioButtonWithDescriptionAndAuxButton enhancedProtection =
                (RadioButtonWithDescriptionAndAuxButton) holder.findViewById(
                        R.id.enhanced_protection);
        assert enhancedProtection != null : "Something has changed in the upstream!";
        if (enhancedProtection != null) {
            enhancedProtection.setVisibility(View.GONE);
        }

        // FlyWeb A1: local lists. The details page only offers reports to Google, which FlyWeb blocks.
        RadioButtonWithDescriptionAndAuxButton standardProtection =
                (RadioButtonWithDescriptionAndAuxButton)
                        holder.findViewById(R.id.standard_protection);
        standardProtection.removeCallbacks(mUpdateSummary);
        mUpdateSummary =
                () -> {
                    if (standardProtection.isAttachedToWindow()) {
                        updateStandardSummary(standardProtection);
                    }
                };
        updateStandardSummary(standardProtection);
        standardProtection.findViewById(R.id.expand_arrow).setVisibility(View.GONE);

        RadioButtonWithDescription noProtection =
                (RadioButtonWithDescription) holder.findViewById(R.id.no_protection);
        assert noProtection != null : "Something has changed in the upstream!";
        if (noProtection != null) {
            noProtection.setDescriptionText(mNoProtectionSummary);
        }
    }

    /** FlyWeb A1: while there is a warning, looks again until the lists are ready. */
    private void updateStandardSummary(RadioButtonWithDescriptionAndAuxButton button) {
        String summary = getContext().getString(R.string.flyweb_safe_browsing_standard_summary);
        String warning = BraveSafeBrowsingLists.getWarning(getContext());
        button.setDescriptionText(warning == null ? summary : warning + "\n\n" + summary);
        if (warning != null) {
            button.postDelayed(mUpdateSummary, WARNING_REFRESH_MS);
        }
    }
}
