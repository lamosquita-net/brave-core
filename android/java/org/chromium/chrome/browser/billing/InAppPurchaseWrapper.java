/* Copyright (c) 2021 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

package org.chromium.chrome.browser.billing;

import android.app.Activity;
import android.content.Context;
import android.text.SpannableString;

import androidx.lifecycle.LiveData;
import androidx.lifecycle.MutableLiveData;

import com.android.billingclient.api.ProductDetails;
import com.android.billingclient.api.Purchase;

import org.chromium.build.annotations.NullMarked;
import org.chromium.build.annotations.Nullable;
import org.chromium.chrome.browser.profiles.Profile;

/**
 * FlyWeb: no VPN, Leo Premium or Brave Origin, which were the only users of Play billing. The
 * public API is kept so remaining callers compile, but every method has no effect.
 */
@NullMarked
public class InAppPurchaseWrapper {
    public static final String MANAGE_SUBSCRIPTION_PAGE =
            "https://play.google.com/store/account/subscriptions";
    public static final String VPN_RELEASE_MONTHLY_SUBSCRIPTION = "brave.vpn.monthly";
    public static final String VPN_RELEASE_YEARLY_SUBSCRIPTION = "brave.vpn.yearly";

    private static volatile @Nullable InAppPurchaseWrapper sInAppPurchaseWrapper;
    private static final Object sMutex = new Object();

    public enum SubscriptionType {
        MONTHLY,
        YEARLY
    }

    /**
     * Enumeration of available subscription products in Brave browser. Each product represents a
     * different premium service offering.
     */
    public enum SubscriptionProduct {
        VPN, // Brave VPN service for secure browsing
        LEO, // Brave Leo AI Chat premium features
        ORIGIN // Brave Origin premium privacy and advanced features
    }

    // FlyWeb: never receives a value.
    private final MutableLiveData<ProductDetails> mNoProductDetails = new MutableLiveData<>();

    private InAppPurchaseWrapper() {}

    public static InAppPurchaseWrapper getInstance() {
        InAppPurchaseWrapper result = sInAppPurchaseWrapper;
        if (result == null) {
            synchronized (sMutex) {
                result = sInAppPurchaseWrapper;
                if (result == null) sInAppPurchaseWrapper = result = new InAppPurchaseWrapper();
            }
        }
        return result;
    }

    public LiveData<ProductDetails> getOriginProductDetails() {
        // FlyWeb: no Brave Origin.
        return mNoProductDetails;
    }

    public LiveData<ProductDetails> getMonthlyProductDetails(SubscriptionProduct product) {
        // FlyWeb: no VPN or Leo Premium.
        return mNoProductDetails;
    }

    public LiveData<ProductDetails> getYearlyProductDetails(SubscriptionProduct product) {
        // FlyWeb: no VPN or Leo Premium.
        return mNoProductDetails;
    }

    public boolean isMonthlySubscription(String productId) {
        // FlyWeb: no VPN.
        return false;
    }

    public String getProductId(SubscriptionProduct product, SubscriptionType subscriptionType) {
        // FlyWeb: no VPN or Leo Premium.
        return "";
    }

    public String getOriginProductId() {
        // FlyWeb: no Brave Origin.
        return "";
    }

    public void queryOriginProductDetailsAsync() {
        // FlyWeb: no Brave Origin.
    }

    public void consumeExistingOriginPurchase() {
        // FlyWeb: no Brave Origin.
    }

    public void queryProductDetailsAsync(SubscriptionProduct product) {
        // FlyWeb: no VPN, Leo Premium or Brave Origin.
    }

    public void queryPurchases(
            MutableLiveData<PurchaseModel> mutableActivePurchases, SubscriptionProduct type) {
        // FlyWeb: no VPN, Leo Premium or Brave Origin.
    }

    public void initiatePurchase(Activity activity, ProductDetails productDetails) {
        // FlyWeb: no VPN or Leo Premium.
    }

    public void initiatePurchase(
            Activity activity, ProductDetails productDetails, @Nullable Profile profile) {
        // FlyWeb: no VPN or Leo Premium.
    }

    public void initiatePurchaseInApp(Activity activity, ProductDetails productDetails) {
        // FlyWeb: no Brave Origin.
    }

    public void initiatePurchaseInApp(
            Activity activity, ProductDetails productDetails, @Nullable Profile profile) {
        // FlyWeb: no Brave Origin.
    }

    public void processPurchases(Context context, Purchase activePurchase) {
        // FlyWeb: no VPN, Leo Premium or Brave Origin.
    }

    public void maybeShowSubscriptionInAppMessages(Activity activity, Profile profile) {
        // FlyWeb: no VPN or Leo Premium subscriptions.
    }

    public @Nullable SpannableString getFormattedProductPrice(
            Context context, ProductDetails productDetails, int stringRes) {
        // FlyWeb: no VPN or Leo Premium.
        return null;
    }

    public @Nullable SpannableString getFormattedFullProductPrice(
            Context context, ProductDetails productDetails) {
        // FlyWeb: no VPN or Leo Premium.
        return null;
    }

    public int getYearlyDiscountPercentage(
            ProductDetails monthlyProductDetails, ProductDetails yearlyProductDetails) {
        // FlyWeb: no VPN or Leo Premium.
        return 0;
    }

    public @Nullable String getFormattedOneTimePurchasePrice(ProductDetails productDetails) {
        // FlyWeb: no Brave Origin.
        return null;
    }

    public @Nullable String getOneTimePurchaseCurrencyCode(ProductDetails productDetails) {
        // FlyWeb: no Brave Origin.
        return null;
    }

    public void setSuppressToasts(boolean suppress) {
        // FlyWeb: no purchase flows, so no toasts.
    }
}
