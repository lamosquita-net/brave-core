/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "brave/browser/ui/webui/settings/brave_settings_localized_strings_provider.h"

#include <string>

#include "base/strings/utf_string_conversions.h"
#include "brave/browser/shell_integrations/buildflags/buildflags.h"
#include "brave/browser/ui/webui/brave_settings_ui.h"
#include "brave/browser/ui/webui/settings/brave_privacy_handler.h"
#include "brave/components/brave_shields/core/common/features.h"
#include "brave/components/constants/url_constants.h"
#include "brave/components/constants/webui_url_constants.h"
#include "brave/components/l10n/common/localization_util.h"
#include "brave/components/request_otr/common/buildflags/buildflags.h"
#include "brave/components/version_info/version_info.h"
#include "brave/grit/brave_generated_resources.h"
#include "build/build_config.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/media/router/media_router_feature.h"
#include "chrome/browser/profiles/profile.h"
#include "chrome/common/pref_names.h"
#include "chrome/common/webui_url_constants.h"
#include "chrome/grit/branded_strings.h"
#include "chrome/grit/generated_resources.h"
#include "components/google/core/common/google_util.h"
#include "components/grit/brave_components_strings.h"
#include "components/prefs/pref_service.h"
#include "components/signin/public/base/signin_pref_names.h"
#include "content/public/browser/web_ui_data_source.h"
#include "extensions/buildflags/buildflags.h"
#include "extensions/common/extension_urls.h"
#include "net/base/features.h"
#include "ui/base/l10n/l10n_util.h"

namespace settings {

namespace {

const char16_t kWebRTCLearnMoreURL[] =
    u"https://flyweb.lamosquita.net/ayuda/#privacidad";
// FlyWeb: how FlyWeb is built and the exact source of this copy are in our
// repositories, not Brave's (MPL-2.0 obligation for the modified files).
const char16_t kBraveBuildInstructionsUrl[] =
    u"https://github.com/lamosquita-net/softmac/tree/main/FlyWeb";
const char16_t kBraveLicenseUrl[] = u"https://mozilla.org/MPL/2.0/";
const char16_t kFlyWebSourceTreePrefix[] =
    u"https://github.com/lamosquita-net/brave-core/tree/";
const char16_t kGoogleLoginLearnMoreURL[] =
    u"https://flyweb.lamosquita.net/ayuda/#privacidad";
const char16_t kUnstoppableDomainsLearnMoreURL[] =
    u"https://flyweb.lamosquita.net/ayuda/";
const char16_t kEnsOffchainLookupLearnMoreURL[] =
    u"https://flyweb.lamosquita.net/ayuda/";
const char16_t kBraveSyncGuideUrl[] =
    u"https://flyweb.lamosquita.net/ayuda/sincronizar";
const char16_t kDeAmpLearnMoreUrl[] =
    u"https://flyweb.lamosquita.net/ayuda/#privacidad";
const char16_t kDebounceLearnMoreUrl[] =
    u"https://flyweb.lamosquita.net/ayuda/#privacidad";

void BraveAddCommonStrings(content::WebUIDataSource* html_source,
                           Profile* profile) {
  webui::LocalizedString localized_strings[] = {
      {"importExtensions", IDS_SETTINGS_IMPORT_EXTENSIONS_CHECKBOX},
      {"importPayments", IDS_SETTINGS_IMPORT_PAYMENTS_CHECKBOX},
      {"siteSettingsAutoplay", IDS_SETTINGS_SITE_SETTINGS_AUTOPLAY},
      {"siteSettingsCategoryAutoplay", IDS_SETTINGS_SITE_SETTINGS_AUTOPLAY},
      {"siteSettingsAutoplayAllow", IDS_SETTINGS_SITE_SETTINGS_AUTOPLAY_ALLOW},
      {"siteSettingsAutoplayBlock", IDS_SETTINGS_SITE_SETTINGS_AUTOPLAY_BLOCK},

      {"siteSettingsGoogleSignIn", IDS_SETTINGS_SITE_SETTINGS_GOOGLE_SIGN_IN},
      {"siteSettingsCategoryGoogleSignIn",
       IDS_SETTINGS_SITE_SETTINGS_GOOGLE_SIGN_IN},
      {"siteSettingsGoogleSignInAsk",
       IDS_SETTINGS_SITE_SETTINGS_GOOGLE_SIGN_IN_ASK},
      {"siteSettingsGoogleSignInBlock",
       IDS_SETTINGS_SITE_SETTINGS_GOOGLE_SIGN_IN_BLOCK},
      {"siteSettingsGoogleSignInBlockExceptions",
       IDS_SETTINGS_SITE_SETTINGS_GOOGLE_SIGN_IN_BLOCK_EXCEPTIONS},
      {"siteSettingsGoogleSignInAllowExceptions",
       IDS_SETTINGS_SITE_SETTINGS_GOOGLE_SIGN_IN_ALLOW_EXCEPTIONS},

      {"braveGetStartedTitle", IDS_SETTINGS_BRAVE_GET_STARTED_TITLE},
      {"siteSettingsShields", IDS_SETTINGS_SITE_SETTINGS_SHIELDS},
      {"siteSettingsShieldsStatus", IDS_SETTINGS_SITE_SETTINGS_SHIELDS_STATUS},
      {"siteSettingsShieldsUp", IDS_SETTINGS_SITE_SETTINGS_SHIELDS_UP},
      {"siteSettingsShieldsDown", IDS_SETTINGS_SITE_SETTINGS_SHIELDS_DOWN},
      {"siteSettingsShieldsDescription",
       IDS_SETTINGS_SITE_SETTINGS_SHIELDS_DESCRIPTION},
      {"appearanceSettingsBraveTheme",
       IDS_SETTINGS_APPEARANCE_SETTINGS_BRAVE_THEMES},
      {"appearanceSettingsShowBookmarksButton",
       IDS_SETTINGS_APPEARANCE_SETTINGS_SHOW_BOOKMARKS_BUTTON},
      {"appearanceSettingsLocationBarIsWide",
       IDS_SETTINGS_APPEARANCE_SETTINGS_LOCATION_BAR_IS_WIDE},
      {"appearanceSettingsShowLeoButtonLabel",
       IDS_SETTINGS_SHOW_LEO_BUTTON_LABEL},
      {"appearanceSettingsShowAutocompleteInAddressBar",
       IDS_SETTINGS_APPEARANCE_SETTINGS_SHOW_AUTOCOMPLETE_IN_ADDRESS_BAR},
      {"appearanceSettingsUseHistorySuggestions",
       IDS_SETTINGS_APPEARANCE_SETTINGS_USE_AUTOCOMPLETE_HISTORY},
      {"appearanceSettingsUseBookmarkSuggestions",
       IDS_SETTINGS_APPEARANCE_SETTINGS_USE_AUTOCOMPLETE_BOOKMARKS},
      {"appearanceSettingsUseLeoSuggestions",
       IDS_SETTINGS_APPEARANCE_SETTINGS_USE_AUTOCOMPLETE_LEO},
#if defined(TOOLKIT_VIEWS)
      {"appearanceSettingsToolbarSection",
       IDS_SETTINGS_APPEARANCE_SETTINGS_TOOLBAR_SECTION},
      {"appearanceSettingsTabsSection",
       IDS_SETTINGS_APPEARANCE_SETTINGS_TABS_SECTION},
      {"appearanceSettingsTabHoverMode",
       IDS_SETTINGS_APPEARANCE_SETTINGS_BRAVE_TAB_HOVER_MODE},
      {"appearanceSettingsTabHoverModeCard",
       IDS_SETTINGS_APPEARANCE_SETTINGS_BRAVE_TAB_HOVER_MODE_CARD},
      {"appearanceSettingsTabHoverModeCardWithPreview",
       IDS_SETTINGS_APPEARANCE_SETTINGS_BRAVE_TAB_HOVER_MODE_CARD_WITH_PREVIEW},
      {"appearanceSettingsTabHoverModeTooltip",
       IDS_SETTINGS_APPEARANCE_SETTINGS_BRAVE_TAB_HOVER_MODE_TOOLTIP},
      {"appearanceSettingsSharedPinnedTab",
       IDS_SETTINGS_APPEARANCE_SETTINGS_BRAVE_SHARED_PINNED_TAB},
      {"contentSettingsContentSection",
       IDS_SETTINGS_APPEARANCE_SETTINGS_CONTENT_SECTION},
#endif  // defined(TOOLKIT_VIEWS)
#if BUILDFLAG(IS_MAC)
      {"showToolbarInFullScreen", IDS_SHOW_TOOLBAR_IN_FULL_SCREEN},
#endif
  // Search settings
      {"autofillInPrivateSettingLabel",
       IDS_SETTINGS_BRAVE_AUTOFILL_PRIVATE_WINDOWS_LABEL},
      {"autofillInPrivateSettingDesc",
       IDS_SETTINGS_BRAVE_AUTOFILL_PRIVATE_WINDOWS_DESC},
      {"mruCyclingSettingLabel", IDS_SETTINGS_BRAVE_MRU_CYCLING_LABEL},
      {"deAmpSettingLabel", IDS_SETTINGS_DE_AMP_LABEL},
      {"deAmpSettingSubLabel", IDS_SETTINGS_DE_AMP_SUB_LABEL},
      {"debounceSettingLabel", IDS_SETTINGS_DEBOUNCE_LABEL},
      {"debounceSettingSubLabel", IDS_SETTINGS_DEBOUNCE_SUB_LABEL},
      {"braveShieldsTitle", IDS_SETTINGS_BRAVE_SHIELDS_TITLE},
      {"braveShieldsDefaultsSectionTitle",
       IDS_SETTINGS_BRAVE_SHIELDS_DEFAULTS_TITLE},
      {"braveShieldsDefaultsSectionDescription1",
       IDS_SETTINGS_BRAVE_SHIELDS_DEFAULTS_DESCRIPTION_1},
      {"braveShieldsDefaultsSectionDescription2",
       IDS_SETTINGS_BRAVE_SHIELDS_DEFAULTS_DESCRIPTION_2},
      {"socialBlocking", IDS_SETTINGS_SOCIAL_BLOCKING_DEFAULTS_TITLE},
      {"defaultView", IDS_SETTINGS_BRAVE_SHIELDS_DEFAULTS_DEFAULT_VIEW_LABEL},
      {"simpleView", IDS_SETTINGS_BRAVE_SHIELDS_DEFAULTS_SIMPLE_VIEW_LABEL},
      {"advancedView", IDS_SETTINGS_BRAVE_SHIELDS_DEFAULTS_ADVANCED_VIEW_LABEL},
      {"adControlLabel", IDS_SETTINGS_BRAVE_SHIELDS_AD_CONTROL_LABEL},
      {"cookieControlLabel", IDS_SETTINGS_BRAVE_SHIELDS_COOKIE_CONTROL_LABEL},
      {"fingerprintingControlLabel",
       IDS_SETTINGS_BRAVE_SHIELDS_FINGERPRINTING_CONTROL_LABEL},
      {"httpsUpgradeControlLabel",
       IDS_SETTINGS_BRAVE_SHIELDS_HTTPS_UPGRADE_CONTROL_LABEL},
      {"reduceLanguageControlLabel",
       IDS_SETTINGS_BRAVE_SHIELDS_REDUCE_LANGUAGE_CONTROL_LABEL},
      {"reduceLanguageDesc",
       IDS_SETTINGS_BRAVE_SHIELDS_REDUCE_LANGUAGE_SUBITEM},
      {"noScriptControlLabel",
       IDS_SETTINGS_BRAVE_SHIELDS_NO_SCRIPT_CONTROL_LABEL},
      {"showStatsBlockedBadgeLabel",
       IDS_SETTINGS_BRAVE_SHIELDS_SHOW_STATS_BLOCKED_BADGE_LABEL},
      {"googleLoginControlLabel", IDS_GOOGLE_SIGN_IN_PERMISSION_FRAGMENT},
      {"fbEmbedControlLabel",
       IDS_SETTINGS_BRAVE_SHIELDS_FACEBOOK_EMBEDDED_POSTS_LABEL},
      {"twitterEmbedControlLabel",
       IDS_SETTINGS_BRAVE_SHIELDS_TWITTER_EMBEDDED_TWEETS_LABEL},
      {"linkedInEmbedControlLabel",
       IDS_SETTINGS_BRAVE_SHIELDS_LINKEDIN_EMBEDDED_POSTS_LABEL},
      {"otherSearchEnginesControlLabel",
       IDS_SETTINGS_BRAVE_OTHER_SEARCH_ENGINES_LABEL},
      {"otherSearchEnginesControlDesc",
       IDS_SETTINGS_BRAVE_OTHER_SEARCH_ENGINES_DESC},
      {"privateSearchExplanation",
       IDS_SETTINGS_PRIVATE_PROFILE_SEARCH_EXPLANATION},
      {"blockAdsTrackersAggressive",
       IDS_SETTINGS_BLOCK_ADS_TRACKERS_AGGRESSIVE},
      {"blockAdsTrackersStandard", IDS_SETTINGS_BLOCK_ADS_TRACKERS_STANDARD},
      {"allowAdsTrackers", IDS_SETTINGS_ALLOW_ADS_TRACKERS},
      {"block3rdPartyCookies", IDS_SETTINGS_BLOCK_3RD_PARTY_COOKIES},
      {"allowAllCookies", IDS_SETTINGS_ALLOW_ALL_COOKIES},
      {"blockAllCookies", IDS_SETTINGS_BLOCK_ALL_COOKIES},
      {"forgetFirstPartyStorageLabel",
       IDS_BRAVE_SHIELDS_FORGET_FIRST_PARTY_STORAGE_LABEL},
      {"forgetFirstPartyStorageSubLabel",
       IDS_BRAVE_SHIELDS_FORGET_FIRST_PARTY_STORAGE_SUBLABEL},
      {"standardFingerprinting", IDS_SETTINGS_STANDARD_FINGERPRINTING},
      {"allowAllFingerprinting", IDS_SETTINGS_ALLOW_ALL_FINGERPRINTING},
      {"strictFingerprinting", IDS_SETTINGS_STRICT_FINGERPRINTING},
      {"standardHttpsUpgrade", IDS_SETTINGS_STANDARD_HTTPS_UPGRADE},
      {"disabledHttpsUpgrade", IDS_SETTINGS_DISABLED_HTTPS_UPGRADE},
      {"strictHttpsUpgrade", IDS_SETTINGS_STRICT_HTTPS_UPGRADE},
      {"webRTCPolicyLabel", IDS_SETTINGS_WEBRTC_POLICY_LABEL},
      {"webRTCPolicySubLabel", IDS_SETTINGS_WEBRTC_POLICY_SUB_LABEL},
      {"webRTCDefault", IDS_SETTINGS_WEBRTC_POLICY_DEFAULT},
      {"pushMessagingLabel", IDS_SETTINGS_PUSH_MESSAGING},
      {"defaultPublicAndPrivateInterfaces",
       IDS_SETTINGS_WEBRTC_POLICY_DEFAULT_PUBLIC_AND_PRIVATE_INTERFACES},
      {"defaultPublicInterfaceOnly",
       IDS_SETTINGS_WEBRTC_POLICY_DEFAULT_PUBLIC_INTERFACE_ONLY},
      {"disableNonProxiedUdp",
       IDS_SETTINGS_WEBRTC_POLICY_DISABLE_NON_PROXIED_UDP},
#if BUILDFLAG(ENABLE_REQUEST_OTR)
      {"requestOTRLabel", IDS_SETTINGS_REQUEST_OTR_LABEL},
      {"requestOTRSubLabel", IDS_SETTINGS_REQUEST_OTR_SUB_LABEL},
      {"requestOTRDefault", IDS_SETTINGS_REQUEST_OTR_DEFAULT},
      {"requestOTRAlways", IDS_SETTINGS_REQUEST_OTR_ALWAYS},
      {"requestOTRNever", IDS_SETTINGS_REQUEST_OTR_NEVER},
#endif
      {"braveSync", IDS_SETTINGS_BRAVE_SYNC_TITLE},
      {"braveSyncSetupActionLabel", IDS_SETTINGS_BRAVE_SYNC_SETUP_ACTION_LABEL},
      {"braveSyncSetupTitle", IDS_SETTINGS_BRAVE_SYNC_SETUP_TITLE},
      {"braveSyncSetupSubtitle", IDS_SETTINGS_BRAVE_SYNC_SETUP_SUBTITLE},
      {"braveSyncManageActionLabel",
       IDS_SETTINGS_BRAVE_SYNC_MANAGE_ACTION_LABEL},
      {"braveSyncCouldNotSyncActionLabel",
       IDS_SETTINGS_BRAVE_SYNC_COULD_NOT_SYNC_ACTION_LABEL},
      {"braveSyncWordCount", IDS_SETTINGS_BRAVE_SYNC_WORD_COUNT},
      {"braveSyncCopied", IDS_SETTINGS_BRAVE_SYNC_COPIED_TEXT},
      {"braveSyncQRCodeAlt", IDS_SETTINGS_BRAVE_SYNC_QR_IMAGE_ALT},
      {"braveSyncQRError", IDS_SETTINGS_BRAVE_SYNC_QR_ERROR},
      {"braveSyncManagerTitle", IDS_SETTINGS_BRAVE_SYNC_MANAGER_TITLE},
      {"braveSyncSettingsTitle", IDS_SETTINGS_BRAVE_SYNC_SETTINGS_TITLE},
      {"braveSyncSettingsSubtitle", IDS_SETTINGS_BRAVE_SYNC_SETTINGS_SUBTITLE},
      {"braveSyncDeviceListTitle", IDS_SETTINGS_BRAVE_SYNC_DEVICE_LIST_TITLE},
      {"braveSyncDeviceListSubtitle",
       IDS_SETTINGS_BRAVE_SYNC_DEVICE_LIST_SUBTITLE},
      {"braveSyncDeviceListNameColumn",
       IDS_SETTINGS_BRAVE_SYNC_DEVICE_LIST_NAME_COLUMN},
      {"braveSyncDeviceListNameThisDevice",
       IDS_SETTINGS_BRAVE_SYNC_DEVICE_LIST_NAME_THIS_DEVICE},
      {"braveSyncDeviceListLastActiveColumn",
       IDS_SETTINGS_BRAVE_SYNC_DEVICE_LIST_LAST_ACTIVE_COLUMN},
      {"braveSyncDeviceListRemoveColumn",
       IDS_SETTINGS_BRAVE_SYNC_DEVICE_LIST_REMOVE_COLUMN},
      {"braveSyncSetupTitle", IDS_BRAVE_SYNC_SETUP_TITLE},
      {"braveSyncSetupDesc", IDS_BRAVE_SYNC_SETUP_DESCRIPTION},
      {"braveSyncStartNewChain", IDS_BRAVE_SYNC_START_NEW_CHAIN_BUTTON},
      {"braveSyncEnterCode", IDS_BRAVE_SYNC_ENTER_CODE_BUTTON},
      {"braveSyncChooseDeviceMobileTitle",
       IDS_BRAVE_SYNC_CHOOSE_DEVICE_MOBILE_TITLE},
      {"braveSyncChooseDeviceComputerTitle",
       IDS_BRAVE_SYNC_CHOOSE_DEVICE_COMPUTER_TITLE},
      {"braveSyncScanCodeTitle", IDS_BRAVE_SYNC_SCAN_CODE_TITLE},
      {"braveSyncScanCodeDesc1",
       IDS_BRAVE_SYNC_SCAN_CODE_DESCRIPTION_PARTIAL_1},
      {"braveSyncScanCodeDesc2",
       IDS_BRAVE_SYNC_SCAN_CODE_DESCRIPTION_PARTIAL_2},
      {"braveSyncScanCodeDesc3",
       IDS_BRAVE_SYNC_SCAN_CODE_DESCRIPTION_PARTIAL_3},
      {"braveSyncViewCodeTitle", IDS_BRAVE_SYNC_VIEW_CODE_TITLE},
      {"braveSyncViewCodeDesc1",
       IDS_BRAVE_SYNC_VIEW_CODE_DESCRIPTION_PARTIAL_1},
      {"braveSyncViewCodeDesc2",
       IDS_BRAVE_SYNC_VIEW_CODE_DESCRIPTION_PARTIAL_2},
      {"braveSyncViewCodeDesc3",
       IDS_BRAVE_SYNC_VIEW_CODE_DESCRIPTION_PARTIAL_3},
      {"braveSyncCodeWarning", IDS_BRAVE_SYNC_CODE_WARNING},
      {"braveSyncViewCodeQRCodeButton",
       IDS_BRAVE_SYNC_VIEW_CODE_QR_CODE_BUTTON},
      {"braveSyncEnterCodeTitle", IDS_BRAVE_SYNC_ENTER_CODE_TITLE},
      {"braveSyncEnterCodeDesc", IDS_BRAVE_SYNC_ENTER_CODE_DESCRIPTION},
      {"braveSyncViewCodeButton", IDS_BRAVE_SYNC_VIEW_CODE_BUTTON},
      {"braveSyncAddDevice", IDS_BRAVE_SYNC_ADD_DEVICE_BUTTON},
      {"braveSyncChooseDeviceTitle", IDS_BRAVE_SYNC_CHOOSE_DEVICE_TITLE},
      {"braveSyncChooseDeviceDesc", IDS_BRAVE_SYNC_CHOOSE_DEVICE_DESCRIPTION},
      {"braveSyncInvalidSyncCodeTitle", IDS_BRAVE_SYNC_INVALID_SYNC_CODE_TITLE},
      {"braveSyncResetButton", IDS_BRAVE_SYNC_RESET_BUTTON},
      {"braveSyncResetConfirmation", IDS_BRAVE_SYNC_RESET_CONFIRMATION},
      {"braveSyncDeleteAccountButtonAndDialogTitle",
       IDS_BRAVE_DELETE_SYNC_ACCOUNT_BUTTON_AND_DIALOG_TITLE},
      {"braveSyncPermanentlyDeleteAccountButton",
       IDS_BRAVE_SYNC_PERMANENTLY_DELETE_ACCOUNT_BUTTON},
      {"braveSyncDeleteDeviceConfirmation",
       IDS_BRAVE_SYNC_DELETE_DEVICE_CONFIRMATION},
      {"braveSyncPermanentlyDeleteAccountInProgress",
       IDS_BRAVE_SYNC_PERMANENTLY_DELETE_ACCOUNT_IN_PROGRESS},
      {"braveSyncDeleteAccountDesc1",
       IDS_BRAVE_SYNC_DELETE_ACCOUNT_DESCRIPTION_PARTIAL_1},
      {"braveSyncDeleteAccountDesc2",
       IDS_BRAVE_SYNC_DELETE_ACCOUNT_DESCRIPTION_PARTIAL_2},
      {"braveSyncDeleteAccountDesc3",
       IDS_BRAVE_SYNC_DELETE_ACCOUNT_DESCRIPTION_PARTIAL_3},
      {"braveSyncFinalSecurityWarning",
       IDS_BRAVE_SYNC_FINAL_SECURITY_WARNING_TEXT},
      {"braveSyncPassphraseDecryptionErrorUnlockedSsMessage",
       IDS_BRAVE_SYNC_PASSPHRASE_DECRYPTION_SS_UNLOCKED_ERROR_MESSAGE},
      {"braveSyncLeaveAndRejoinTheChainButton",
       IDS_BRAVE_SYNC_LEAVE_AND_REJOIN_THE_CHAIN_BUTTON},
      // FlyWeb 3.2: «Cuenta y sincronización» (flyweb_sync_account.ts).
      {"flywebAccountLoading", IDS_SETTINGS_FLYWEB_ACCOUNT_LOADING},
      {"flywebAccountRetry", IDS_SETTINGS_FLYWEB_ACCOUNT_RETRY},
      {"flywebAccountBack", IDS_SETTINGS_FLYWEB_ACCOUNT_BACK},
      {"flywebAccountContinue", IDS_SETTINGS_FLYWEB_ACCOUNT_CONTINUE},
      {"flywebAccountClose", IDS_SETTINGS_FLYWEB_ACCOUNT_CLOSE},
      {"flywebAccountSave", IDS_SETTINGS_FLYWEB_ACCOUNT_SAVE},
      {"flywebAccountDone", IDS_SETTINGS_FLYWEB_ACCOUNT_DONE},
      {"flywebAccountWorking", IDS_SETTINGS_FLYWEB_ACCOUNT_WORKING},
      {"flywebAccountCheckingPassword",
       IDS_SETTINGS_FLYWEB_ACCOUNT_CHECKING_PASSWORD},
      {"flywebAccountOffline", IDS_SETTINGS_FLYWEB_ACCOUNT_OFFLINE},
      {"flywebAccountLastError", IDS_SETTINGS_FLYWEB_ACCOUNT_LAST_ERROR},
      {"flywebAccountNoAccountTitle",
       IDS_SETTINGS_FLYWEB_ACCOUNT_NO_ACCOUNT_TITLE},
      {"flywebAccountNoAccountDesc",
       IDS_SETTINGS_FLYWEB_ACCOUNT_NO_ACCOUNT_DESC},
      {"flywebAccountLinkDesc", IDS_SETTINGS_FLYWEB_ACCOUNT_LINK_DESC},
      {"flywebAccountCreate", IDS_SETTINGS_FLYWEB_ACCOUNT_CREATE},
      {"flywebAccountLogin", IDS_SETTINGS_FLYWEB_ACCOUNT_LOGIN},
      {"flywebAccountHaveRecoveryKey",
       IDS_SETTINGS_FLYWEB_ACCOUNT_HAVE_RECOVERY_KEY},
      {"flywebAccountForgotPassword",
       IDS_SETTINGS_FLYWEB_ACCOUNT_FORGOT_PASSWORD},
      {"flywebAccountEmailLabel", IDS_SETTINGS_FLYWEB_ACCOUNT_EMAIL_LABEL},
      {"flywebAccountPasswordLabel",
       IDS_SETTINGS_FLYWEB_ACCOUNT_PASSWORD_LABEL},
      {"flywebAccountNewPasswordLabel",
       IDS_SETTINGS_FLYWEB_ACCOUNT_NEW_PASSWORD_LABEL},
      {"flywebAccountNewEmailLabel",
       IDS_SETTINGS_FLYWEB_ACCOUNT_NEW_EMAIL_LABEL},
      {"flywebAccountCodeLabel", IDS_SETTINGS_FLYWEB_ACCOUNT_CODE_LABEL},
      {"flywebAccountDeviceNameLabel",
       IDS_SETTINGS_FLYWEB_ACCOUNT_DEVICE_NAME_LABEL},
      {"flywebAccountDeviceNameHint",
       IDS_SETTINGS_FLYWEB_ACCOUNT_DEVICE_NAME_HINT},
      {"flywebAccountEmailCodeDesc",
       IDS_SETTINGS_FLYWEB_ACCOUNT_EMAIL_CODE_DESC},
      {"flywebAccountLoginDesc", IDS_SETTINGS_FLYWEB_ACCOUNT_LOGIN_DESC},
      {"flywebAccountSendCode", IDS_SETTINGS_FLYWEB_ACCOUNT_SEND_CODE},
      {"flywebAccountPasswordHint", IDS_SETTINGS_FLYWEB_ACCOUNT_PASSWORD_HINT},
      {"flywebAccountStrength0", IDS_SETTINGS_FLYWEB_ACCOUNT_STRENGTH_0},
      {"flywebAccountStrength1", IDS_SETTINGS_FLYWEB_ACCOUNT_STRENGTH_1},
      {"flywebAccountStrength2", IDS_SETTINGS_FLYWEB_ACCOUNT_STRENGTH_2},
      {"flywebAccountStrength3", IDS_SETTINGS_FLYWEB_ACCOUNT_STRENGTH_3},
      {"flywebAccountStrength4", IDS_SETTINGS_FLYWEB_ACCOUNT_STRENGTH_4},
      {"flywebAccountCodeSent", IDS_SETTINGS_FLYWEB_ACCOUNT_CODE_SENT},
      {"flywebAccountCodeNotArrived",
       IDS_SETTINGS_FLYWEB_ACCOUNT_CODE_NOT_ARRIVED},
      {"flywebAccountResend", IDS_SETTINGS_FLYWEB_ACCOUNT_RESEND},
      {"flywebAccountFlowCreateDesc",
       IDS_SETTINGS_FLYWEB_ACCOUNT_FLOW_CREATE_DESC},
      {"flywebAccountFlowLoginDesc",
       IDS_SETTINGS_FLYWEB_ACCOUNT_FLOW_LOGIN_DESC},
      {"flywebAccountFlowPasswordDesc",
       IDS_SETTINGS_FLYWEB_ACCOUNT_FLOW_PASSWORD_DESC},
      {"flywebAccountFlowEmailDesc",
       IDS_SETTINGS_FLYWEB_ACCOUNT_FLOW_EMAIL_DESC},
      {"flywebAccountFlowMailboxDeleteDesc",
       IDS_SETTINGS_FLYWEB_ACCOUNT_FLOW_MAILBOX_DELETE_DESC},
      {"flywebAccountFlowStartOverDesc",
       IDS_SETTINGS_FLYWEB_ACCOUNT_FLOW_START_OVER_DESC},
      {"flywebAccountRecoveryTitle",
       IDS_SETTINGS_FLYWEB_ACCOUNT_RECOVERY_TITLE},
      {"flywebAccountRecoveryDesc", IDS_SETTINGS_FLYWEB_ACCOUNT_RECOVERY_DESC},
      {"flywebAccountRecoveryNew", IDS_SETTINGS_FLYWEB_ACCOUNT_RECOVERY_NEW},
      {"flywebAccountRecoverySavedCheck",
       IDS_SETTINGS_FLYWEB_ACCOUNT_RECOVERY_SAVED_CHECK},
      {"flywebAccountViewRecovery", IDS_SETTINGS_FLYWEB_ACCOUNT_VIEW_RECOVERY},
      {"flywebAccountOldVersionCode",
       IDS_SETTINGS_FLYWEB_ACCOUNT_OLD_VERSION_CODE},
      {"flywebAccountOldVersionCodeDesc",
       IDS_SETTINGS_FLYWEB_ACCOUNT_OLD_VERSION_CODE_DESC},
      {"flywebAccountWordsDesc", IDS_SETTINGS_FLYWEB_ACCOUNT_WORDS_DESC},
      {"flywebAccountJoin", IDS_SETTINGS_FLYWEB_ACCOUNT_JOIN},
      {"flywebAccountForgotWithMac",
       IDS_SETTINGS_FLYWEB_ACCOUNT_FORGOT_WITH_MAC},
      {"flywebAccountForgotNoMac", IDS_SETTINGS_FLYWEB_ACCOUNT_FORGOT_NO_MAC},
      {"flywebAccountForgotNothing",
       IDS_SETTINGS_FLYWEB_ACCOUNT_FORGOT_NOTHING},
      {"flywebAccountDelayWarning", IDS_SETTINGS_FLYWEB_ACCOUNT_DELAY_WARNING},
      {"flywebAccountStartOver", IDS_SETTINGS_FLYWEB_ACCOUNT_START_OVER},
      {"flywebAccountMailboxDelete",
       IDS_SETTINGS_FLYWEB_ACCOUNT_MAILBOX_DELETE},
      {"flywebAccountMailboxDeleteDone",
       IDS_SETTINGS_FLYWEB_ACCOUNT_MAILBOX_DELETE_DONE},
      {"flywebAccountStartOverDone",
       IDS_SETTINGS_FLYWEB_ACCOUNT_START_OVER_DONE},
      {"flywebAccountAccountEmail", IDS_SETTINGS_FLYWEB_ACCOUNT_ACCOUNT_EMAIL},
      {"flywebAccountEmailNotKnown",
       IDS_SETTINGS_FLYWEB_ACCOUNT_EMAIL_NOT_KNOWN},
      {"flywebAccountDevicesTitle", IDS_SETTINGS_FLYWEB_ACCOUNT_DEVICES_TITLE},
      {"flywebAccountDevicesEmpty", IDS_SETTINGS_FLYWEB_ACCOUNT_DEVICES_EMPTY},
      {"flywebAccountDeviceThis", IDS_SETTINGS_FLYWEB_ACCOUNT_DEVICE_THIS},
      {"flywebAccountDeviceAdded", IDS_SETTINGS_FLYWEB_ACCOUNT_DEVICE_ADDED},
      {"flywebAccountDeviceLastUsed",
       IDS_SETTINGS_FLYWEB_ACCOUNT_DEVICE_LAST_USED},
      {"flywebAccountRename", IDS_SETTINGS_FLYWEB_ACCOUNT_RENAME},
      {"flywebAccountRemoveFromList",
       IDS_SETTINGS_FLYWEB_ACCOUNT_REMOVE_FROM_LIST},
      {"flywebAccountRemoveConfirm",
       IDS_SETTINGS_FLYWEB_ACCOUNT_REMOVE_CONFIRM},
      {"flywebAccountChangePassword",
       IDS_SETTINGS_FLYWEB_ACCOUNT_CHANGE_PASSWORD},
      {"flywebAccountChangeEmail", IDS_SETTINGS_FLYWEB_ACCOUNT_CHANGE_EMAIL},
      {"flywebAccountChangeEmailDesc",
       IDS_SETTINGS_FLYWEB_ACCOUNT_CHANGE_EMAIL_DESC},
      {"flywebAccountForgotFirst", IDS_SETTINGS_FLYWEB_ACCOUNT_FORGOT_FIRST},
      {"flywebAccountChangeKey", IDS_SETTINGS_FLYWEB_ACCOUNT_CHANGE_KEY},
      {"flywebAccountChangeKeyDesc",
       IDS_SETTINGS_FLYWEB_ACCOUNT_CHANGE_KEY_DESC},
      {"flywebAccountLeave", IDS_SETTINGS_FLYWEB_ACCOUNT_LEAVE},
      {"flywebAccountLeaveConfirm", IDS_SETTINGS_FLYWEB_ACCOUNT_LEAVE_CONFIRM},
      {"flywebAccountDeleteEverywhere",
       IDS_SETTINGS_FLYWEB_ACCOUNT_DELETE_EVERYWHERE},
      {"flywebAccountDeleteConfirm",
       IDS_SETTINGS_FLYWEB_ACCOUNT_DELETE_CONFIRM},
      {"flywebAccountDeleteConfirmServer",
       IDS_SETTINGS_FLYWEB_ACCOUNT_DELETE_CONFIRM_SERVER},
      {"flywebAccountDeletionScheduled",
       IDS_SETTINGS_FLYWEB_ACCOUNT_DELETION_SCHEDULED},
      {"flywebAccountDeletionNotYou",
       IDS_SETTINGS_FLYWEB_ACCOUNT_DELETION_NOT_YOU},
      {"flywebAccountCancelDeletion",
       IDS_SETTINGS_FLYWEB_ACCOUNT_CANCEL_DELETION},
#if BUILDFLAG(IS_LINUX)
      // No keychain on Linux: the key is a file in the profile.
      {"flywebAccountKeysUnreadable",
       IDS_SETTINGS_FLYWEB_ACCOUNT_KEYS_UNREADABLE_LINUX},
#else
      {"flywebAccountKeysUnreadable",
       IDS_SETTINGS_FLYWEB_ACCOUNT_KEYS_UNREADABLE},
#endif
      {"flywebAccountKeysUnreadableDesc",
       IDS_SETTINGS_FLYWEB_ACCOUNT_KEYS_UNREADABLE_DESC},
      {"flywebAccountRejoin", IDS_SETTINGS_FLYWEB_ACCOUNT_REJOIN},
      {"flywebAccountAccountDeleted",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ACCOUNT_DELETED},
      {"flywebAccountDataKept", IDS_SETTINGS_FLYWEB_ACCOUNT_DATA_KEPT},
      {"flywebAccountLoginAgain", IDS_SETTINGS_FLYWEB_ACCOUNT_LOGIN_AGAIN},
      {"flywebAccountUnderstood", IDS_SETTINGS_FLYWEB_ACCOUNT_UNDERSTOOD},
      {"flywebAccountWarningsTitle",
       IDS_SETTINGS_FLYWEB_ACCOUNT_WARNINGS_TITLE},
      {"flywebAccountNotMeDone", IDS_SETTINGS_FLYWEB_ACCOUNT_NOT_ME_DONE},
      {"flywebAccountErrorRed", IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_RED},
      {"flywebAccountErrorServidor",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_SERVIDOR},
      {"flywebAccountErrorCredenciales",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_CREDENCIALES},
      {"flywebAccountErrorEspera", IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_ESPERA},
      {"flywebAccountErrorCupo", IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_CUPO},
      {"flywebAccountErrorOcupado", IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_OCUPADO},
      {"flywebAccountErrorEnvoltura",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_ENVOLTURA},
      {"flywebAccountErrorContrasenaCorta",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_CONTRASENA_CORTA},
      {"flywebAccountErrorEmail", IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_EMAIL},
      {"flywebAccountErrorEmailUnknown",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_EMAIL_UNKNOWN},
      {"flywebAccountErrorPalabras",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_PALABRAS},
      {"flywebAccountErrorSinCuenta",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_SIN_CUENTA},
      {"flywebAccountErrorCadenaLigada",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_CADENA_LIGADA},
      {"flywebAccountErrorCadenaBorrada",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_CADENA_BORRADA},
      {"flywebAccountErrorEmailOcupado",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_EMAIL_OCUPADO},
      {"flywebAccountErrorProgramado",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_PROGRAMADO},
      {"flywebAccountErrorAparato", IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_APARATO},
      {"flywebAccountErrorPrueba", IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_PRUEBA},
      {"flywebAccountErrorToken", IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_TOKEN},
#if BUILDFLAG(IS_LINUX)
      // No keychain on Linux: the key is a file in the profile.
      {"flywebAccountErrorLlavero",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_LLAVERO_LINUX},
#else
      {"flywebAccountErrorLlavero", IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_LLAVERO},
#endif
      {"flywebAccountErrorInterno", IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_INTERNO},
      {"flywebAccountErrorOcupadoLocal",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_OCUPADO_LOCAL},
      {"flywebAccountErrorSinFlujo",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_SIN_FLUJO},
      {"flywebAccountErrorSinCadena",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_SIN_CADENA},
      {"flywebAccountErrorPeticion",
       IDS_SETTINGS_FLYWEB_ACCOUNT_ERROR_PETICION},
      {"flywebAccountWarningMacAdded",
       IDS_FLYWEB_SYNC_ACCOUNT_WARNING_MAC_ADDED},
      {"flywebAccountWarningPasswordGuessed",
       IDS_FLYWEB_SYNC_ACCOUNT_WARNING_PASSWORD_GUESSED},
      {"flywebAccountWarningPasswordFailures",
       IDS_FLYWEB_SYNC_ACCOUNT_WARNING_PASSWORD_FAILURES},
      {"flywebAccountWarningPasswordFailuresFrom",
       IDS_FLYWEB_SYNC_ACCOUNT_WARNING_PASSWORD_FAILURES_FROM},
      {"flywebAccountWarningPasswordChanged",
       IDS_FLYWEB_SYNC_ACCOUNT_WARNING_PASSWORD_CHANGED},
      {"flywebAccountWarningEmailChanged",
       IDS_FLYWEB_SYNC_ACCOUNT_WARNING_EMAIL_CHANGED},
      {"flywebAccountWarningChainChanged",
       IDS_FLYWEB_SYNC_ACCOUNT_WARNING_CHAIN_CHANGED},
      {"flywebAccountWarningChainLinkedEmail",
       IDS_FLYWEB_SYNC_ACCOUNT_WARNING_CHAIN_LINKED_EMAIL},
      {"flywebAccountWarningChainLinked",
       IDS_FLYWEB_SYNC_ACCOUNT_WARNING_CHAIN_LINKED},
      {"flywebAccountWarningDeviceRemoved",
       IDS_FLYWEB_SYNC_ACCOUNT_WARNING_DEVICE_REMOVED},
      {"flywebAccountWarningNotMe", IDS_FLYWEB_SYNC_ACCOUNT_WARNING_NOT_ME},
      {"flywebAccountWarningDeletionRequested",
       IDS_FLYWEB_SYNC_ACCOUNT_WARNING_DELETION_REQUESTED},
      {"flywebAccountWarningDeletionCancelled",
       IDS_FLYWEB_SYNC_ACCOUNT_WARNING_DELETION_CANCELLED},
      {"flywebAccountWarningWasMe", IDS_FLYWEB_SYNC_ACCOUNT_WARNING_WAS_ME},
      {"flywebAccountWarningNotMeButton",
       IDS_FLYWEB_SYNC_ACCOUNT_WARNING_NOT_ME_BUTTON},
      {"flywebAccountKeyChangedInfobar",
       IDS_FLYWEB_SYNC_ACCOUNT_KEY_CHANGED_INFOBAR},
      {"braveWeb3", IDS_BRAVE_WEB3_SETTINGS_SECTION},
      {"braveWeb3Domains", IDS_BRAVE_WEB3_DOMAINS_SETTINGS_SECTION},
      {"braveWarnBeforeClosingWindow",
       IDS_SETTINGS_WINDOW_CLOSING_CONFIRM_OPTION_LABEL},
      {"braveClosingLastTab", IDS_SETTINGS_CLOSING_LAST_TAB_OPTION_LABEL},
      {"braveDisableClickableMuteIndicators",
       IDS_SETTINGS_DISABLE_CLICKABLE_MUTE_INDICATORS},
      {"braveShowFullscreenReminder",
       IDS_SETTINGS_SHOW_FULLSCREEN_REMINDER_OPTION_LABEL},

      // Leo Assistant Page
      {"leoAssistant", IDS_SETTINGS_LEO_ASSISTANT},
      {"braveLeoAssistantShowIconOnToolbarLabel",
       IDS_SETTINGS_LEO_ASSISTANT_SHOW_ICON_ON_TOOLBAR_LABEL},
      {"braveLeoAssistantShowInContextMenuLabel",
       IDS_SETTINGS_LEO_ASSISTANT_SHOW_IN_CONTEXT_MENU_LABEL},
      {"braveLeoAssistantShowInContextMenuDesc",
       IDS_SETTINGS_LEO_ASSISTANT_SHOW_IN_CONTEXT_MENU_DESC},
      {"braveLeoAssistantResetAndClearDataLabel",
       IDS_SETTINGS_LEO_ASSISTANT_RESET_AND_CLEAR_DATA_LABEL},
      {"braveLeoAssistantResetAndClearDataConfirmationText",
       IDS_SETTINGS_LEO_ASSISTANT_RESET_AND_CLEAR_DATA_CONFIRMATION_LABEL},
      {"braveLeoAssistantAutocompleteLink",
       IDS_SETTINGS_LEO_ASSISTANT_AUTOCOMPLETE_LINK},
      {"leoClearHistoryData",
       IDS_SETTINGS_LEO_ASSISTANT_CLEAR_HISTORY_DATA_LABEL},
      {"leoClearHistoryDataSubLabel",
       IDS_SETTINGS_LEO_ASSISTANT_CLEAR_HISTORY_DATA_SUBLABEL},
      {"braveLeoPremiumLabelNonPremium",
       IDS_CHAT_UI_MODEL_PREMIUM_LABEL_NON_PREMIUM},
      {"braveLeoAssistantModelSelectionLabel",
       IDS_SETTINGS_LEO_ASSISTANT_MODEL_SELECTION_LABEL},
      {"braveLeoModelSubtitle-chat-basic", IDS_CHAT_UI_CHAT_BASIC_SUBTITLE},
      {"braveLeoModelSubtitle-chat-leo-expanded",
       IDS_CHAT_UI_CHAT_LEO_EXPANDED_SUBTITLE},
      {"braveLeoModelSubtitle-chat-claude-instant",
       IDS_CHAT_UI_CHAT_CLAUDE_INSTANT_SUBTITLE},
      {"braveLeoModelSubtitle-chat-claude-haiku",
       IDS_CHAT_UI_CHAT_CLAUDE_HAIKU_SUBTITLE},
      {"braveLeoModelSubtitle-chat-claude-sonnet",
       IDS_CHAT_UI_CHAT_CLAUDE_SONNET_SUBTITLE},
      {"braveLeoAssistantManageUrlLabel",
       IDS_SETTINGS_LEO_ASSISTANT_MANAGE_URL},
      {"braveLeoAssistantByomLabel", IDS_SETTINGS_LEO_ASSISTANT_BYOM_LABEL},
      {"braveLeoAssistantDeleteModelConfirmation",
       IDS_SETTINGS_LEO_ASSISTANT_DELETE_MODEL_CONFIRMATION},
      {"braveLeoAssistantAddModelLabel",
       IDS_SETTINGS_LEO_ASSISTANT_ADD_MODEL_LABEL},
      {"braveLeoAssistantEditModelLabel",
       IDS_SETTINGS_LEO_ASSISTANT_EDIT_MODEL_LABEL},
      {"braveLeoAssistantInputModelLabel",
       IDS_SETTINGS_LEO_ASSISTANT_INPUT_MODEL_LABEL},
      {"braveLeoAssistantInputModelRequestName",
       IDS_SETTINGS_LEO_ASSISTANT_INPUT_MODEL_REQUEST_NAME},
      {"braveLeoAssistantInputModelServerEndpoint",
       IDS_SETTINGS_LEO_ASSISTANT_INPUT_MODEL_SERVER_ENDPOINT},
      {"braveLeoAssistantInputModelApiKey",
       IDS_SETTINGS_LEO_ASSISTANT_INPUT_MODEL_API_KEY},
      {"braveLeoAssistantInputModelLabelTooltipInfo",
       IDS_SETTINGS_LEO_ASSISTANT_INPUT_MODEL_LABEL_TOOLTIP_INFO},
      {"braveLeoAssistantInputModelRequestNameTooltipInfo",
       IDS_SETTINGS_LEO_ASSISTANT_INPUT_MODEL_REQUEST_NAME_TOOLTIP_INFO},
      {"braveLeoAssistantInputModelServerEndpointTooltipInfo",
       IDS_SETTINGS_LEO_ASSISTANT_INPUT_MODEL_SERVER_ENDPOINT_TOOLTIP_INFO},
      {"braveLeoAssistantInputModelApiKeyTooltipInfo",
       IDS_SETTINGS_LEO_ASSISTANT_INPUT_MODEL_API_KEY_TOOLTIP_INFO},
      {"braveLeoAssistantCloseButtonLabel",
       IDS_SETTINGS_LEO_ASSISTANT_CLOSE_BUTTON_LABEL},
      {"braveLeoAssistantProxyNote", IDS_SETTINGS_LEO_ASSISTANT_PROXY_NOTE},
      {"braveLeoAssistantEndpointError",
       IDS_SETTINGS_LEO_ASSISTANT_ENDPOINT_ERROR},
      {"braveLeoAssistantAddNewModelButtonLabel",
       IDS_SETTINGS_LEO_ASSISTANT_ADD_NEW_BUTTON_LABEL},
      {"braveLeoAssistantModelListEmptyLabel",
       IDS_SETTINGS_LEO_ASSISTANT_MODEL_LIST_EMPTY_LABEL},
      {"braveLeoAssistantYourModelsTitle",
       IDS_SETTINGS_LEO_ASSISTANT_YOUR_MODELS_TITLE},
      {"braveLeoAssistantYourModelsDesc1",
       IDS_SETTINGS_LEO_ASSISTANT_YOUR_MODELS_DESC_1},
      {"braveLeoAssistantYourModelsDesc2",
       IDS_SETTINGS_LEO_ASSISTANT_YOUR_MODELS_DESC_2},
      {"braveLeoModelSectionTitle", IDS_CHAT_UI_MENU_TITLE_MODELS},
      {"braveLeoAssistantEndpointInvalidError",
       IDS_SETTINGS_LEO_ASSISTANT_ENDPOINT_INVALID_ERROR},
      {"braveLeoAssistantAddModelButtonLabel",
       IDS_SETTINGS_LEO_ASSISTANT_ADD_MODEL_BUTTON_LABEL},
      {"braveLeoAssistantSaveModelButtonLabel",
       IDS_SETTINGS_LEO_ASSISTANT_SAVE_MODEL_BUTTON_LABEL},

      // New Tab Page
      {"braveNewTab", IDS_SETTINGS_NEW_TAB},
      {"braveNewTabNewTabPageShows", IDS_SETTINGS_NEW_TAB_NEW_TAB_PAGE_SHOWS},
      {"braveNewTabNewTabCustomizeWidgets",
       IDS_SETTINGS_NEW_TAB_NEW_TAB_CUSTOMIZE_WIDGETS},
  // Pin shortcut page
#if BUILDFLAG(ENABLE_PIN_SHORTCUT)
      {"canPinShortcut", IDS_SETTINGS_CAN_PIN_SHORTCUT},
      {"pinShortcut", IDS_SETTINGS_PIN_SHORTCUT},
#if BUILDFLAG(IS_WIN)
      {"pinShortcutSublabel", IDS_SETTINGS_PIN_SHORTCUT_SUBLABEL},
#endif
      {"shortcutPinned", IDS_SETTINGS_SHORTCUT_PINNED},
#endif
      // Misc (TODO: Organize this)
      {"onExitPageTitle", IDS_SETTINGS_BRAVE_ON_EXIT},
      {"braveDefaultExtensions", IDS_SETTINGS_BRAVE_DEFAULT_EXTENSIONS_TITLE},
      {"googleLoginForExtensionsDesc",
       IDS_SETTINGS_GOOGLE_LOGIN_FOR_EXTENSIONS},
      {"mediaRouterEnabledDesc", IDS_SETTINGS_MEDIA_ROUTER_ENABLED_DESC},
      {"resolveUnstoppableDomainsDesc",
       IDS_SETTINGS_RESOLVE_UNSTOPPABLE_DOMAINS_DESC},
      {"resolveENSDesc", IDS_SETTINGS_RESOLVE_ENS_DESC},
      {"ensOffchainLookupTitle", IDS_SETTINGS_ENABLE_ENS_OFFCHAIN_LOOKUP_TITLE},
      {"resolveSnsDesc", IDS_SETTINGS_RESOLVE_SNS_DESC},
      {"widevineEnabledDesc", IDS_SETTINGS_ENABLE_WIDEVINE_DESC},
      {"restartNotice", IDS_SETTINGS_RESTART_NOTICE},
      {"relaunchButtonLabel", IDS_SETTINGS_RELAUNCH_BUTTON_LABEL},
      {"manageExtensionsLabel", IDS_SETTINGS_MANAGE_EXTENSIONS_LABEL},
      {"keyboardShortcuts", IDS_EXTENSIONS_SIDEBAR_KEYBOARD_SHORTCUTS},
      {"getMoreExtensionsLabel", IDS_BRAVE_SETTINGS_GET_MORE_EXTENSIONS_LABEL},
      {"getMoreExtensionsSubLabel",
       IDS_BRAVE_SETTINGS_GET_MORE_EXTENSIONS_SUBLABEL},
      {"statsUsagePingEnabledTitle", IDS_BRAVE_STATS_USAGE_PING_SETTING},
      {"statsUsagePingEnabledDesc", IDS_BRAVE_STATS_USAGE_PING_SETTING_SUBITEM},
      {"p3aEnableTitle", IDS_BRAVE_P3A_ENABLE_SETTING},
      {"p3aEnabledDesc", IDS_BRAVE_P3A_ENABLE_SETTING_SUBITEM},
      {"siteSettings", IDS_SETTINGS_SITE_AND_SHIELDS_SETTINGS},
      {"showFullUrls", IDS_SETTINGS_ALWAYS_SHOW_FULL_URLS},
      {"adblockContentFilteringLabel",
       IDS_BRAVE_ADBLOCK_CONTENT_FILTERING_LABEL},
      {"adblockAddCustomFiltersListsLabel",
       IDS_BRAVE_ADBLOCK_ADD_CUSTOM_FILTERS_LISTS_LABEL},
      {"adblockContentFilterLabelDesc",
       IDS_BRAVE_ADBLOCK_CONTENT_FILTER_LABEL_DESCRIPTION},
      {"adblockAddCustomFiltersListsDesc",
       IDS_BRAVE_ADBLOCK_ADD_CUSTOM_FILTERS_LISTS_DESC},
      {"adblockAddCustomFiltersListsNote",
       IDS_BRAVE_ADBLOCK_ADD_CUSTOM_FILTERS_LISTS_NOTE},
      {"adblockCustomFiltersLabel", IDS_BRAVE_ADBLOCK_CUSTOM_FILTERS_LABEL},
      {"adblockCustomFiltersDesc", IDS_BRAVE_ADBLOCK_CUSTOM_FILTERS_DESC},
      {"adblockAddListsButtonLabel", IDS_BRAVE_ADBLOCK_ADD_LISTS_BUTTON_LABEL},
      {"adblockShowFullListsButtonLabel",
       IDS_BRAVE_ADBLOCK_SHOW_FULL_LISTS_BUTTON_LABEL},
      {"adblockUpdateListsButtonLabel",
       IDS_BRAVE_ADBLOCK_UPDATE_LISTS_BUTTON_LABEL},
      {"adblockUpdateListsRetryButtonLabel",
       IDS_BRAVE_ADBLOCK_UPDATE_LISTS_RETRY_BUTTON_LABEL},
      {"adblockUpdateListsUpdatedButtonLabel",
       IDS_BRAVE_ADBLOCK_UPDATE_LISTS_UPDATED_BUTTON_LABEL},
      {"adblockUpdateListsUpdatingButtonLabel",
       IDS_BRAVE_ADBLOCK_UPDATE_LISTS_UPDATING_BUTTON_LABEL},
      {"adblockFilterListsInputURLPlaceholder",
       IDS_BRAVE_ADBLOCK_CUSTOM_FILTER_LISTS_INPUT_PLACEHOLDER},
      {"adblockContentFiltersLabel", IDS_BRAVE_ADBLOCK_CONTENT_FILTERS},
      {"adblockFilterListsInputPlaceHolder",
       IDS_BRAVE_ADBLOCK_FILTER_LISTS_INPUT_PLACEHOLDER},
      {"adblockFilterListsTableTitleHeader",
       IDS_BRAVE_ADBLOCK_FILTER_LISTS_TABLE_TITLE_HEADER},
      {"adblockFilterListsTableUpdatedHeader",
       IDS_BRAVE_ADBLOCK_FILTER_LISTS_TABLE_UPDATED_HEADER},
      {"adblockUpdateNowButtonLabel",
       IDS_BRAVE_ADBLOCK_UPDATE_NOW_BUTTON_LABEL},
      {"adblockViewSourceButtonLabel",
       IDS_BRAVE_ADBLOCK_VIEW_SOURCE_BUTTON_LABEL},
      {"adblockUnsubscribeButtonLabel",
       IDS_BRAVE_ADBLOCK_UNSUBSCRIBE_BUTTON_LABEL},
      {"adblockSaveChangesButtonLabel", IDS_BRAVE_ADBLOCK_SAVE_BUTTON_LABEL},
      {"adblockTrackingFiltersLabel", IDS_BRAVE_ADBLOCK_TRACKING_FILTERS_LABEL},
      {"adblockTrackingFiltersDesc", IDS_BRAVE_ADBLOCK_TRACKING_FILTERS_DESC},
      {"adblockSubscribeUrlDownloadFailed",
       IDS_BRAVE_ADBLOCK_SUBSCRIBE_URL_DOWNLOAD_FAILED},
      {"adblockSubscribeUrlUpdateFailed",
       IDS_BRAVE_ADBLOCK_SUBSCRIBE_URL_UPDATE_FAILED},
      {"adblockCustomListsLabel", IDS_BRAVE_ADBLOCK_CUSTOM_LISTS_LABEL},

      {"braveShortcutsPage", IDS_SETTINGS_BRAVE_SHORTCUTS_TITLE},
      {"shortcutsPageSearchPlaceholder", IDS_SHORTCUTS_PAGE_SEARCH_PLACEHOLDER},
      {"shortcutsPageResetAll", IDS_SHORTCUTS_PAGE_RESET_ALL},
      {"shortcutsPageResetCommand", IDS_SHORTCUTS_PAGE_RESET_COMMAND},
      {"shortcutsPageShortcutHint", IDS_SHORTCUTS_PAGE_SHORTCUT_HINT},
      {"shortcutsPageShortcutInUse", IDS_SHORTCUTS_PAGE_SHORTCUT_IN_USE},
      {"shortcutsPageShortcutUnmodifiable",
       IDS_SHORTCUTS_PAGE_SHORTCUT_UNMODIFIABLE},
      {"shortcutsPageCancelAddShortcut",
       IDS_SHORTCUTS_PAGE_CANCEL_ADD_SHORTCUT},
      {"shortcutsPageSaveAddShortcut", IDS_SHORTCUTS_PAGE_SAVE_ADD_SHORTCUT},
      {"shortcutsPageAddShortcut", IDS_SHORTCUTS_PAGE_ADD_SHORTCUT},
      {"settingsSelectValueYes", IDS_SETTINGS_SELECT_VALUE_YES},
      {"settingsSelectValueNo", IDS_SETTINGS_SELECT_VALUE_NO},
      {"settingsSelectValueAsk", IDS_SETTINGS_SELECT_VALUE_ASK},
  };

  html_source->AddLocalizedStrings(localized_strings);
  html_source->AddString("braveShieldsExampleTemplate", "example.com");
  html_source->AddString("webRTCLearnMoreURL", kWebRTCLearnMoreURL);
  html_source->AddString("googleLoginLearnMoreURL", kGoogleLoginLearnMoreURL);
  html_source->AddString("deAmpLearnMoreURL", kDeAmpLearnMoreUrl);
  html_source->AddString("debounceLearnMoreURL", kDebounceLearnMoreUrl);
  html_source->AddString(
      "getMoreExtensionsUrl",
      base::ASCIIToUTF16(
          google_util::AppendGoogleLocaleParam(
              GURL(extension_urls::GetWebstoreExtensionsCategoryURL()),
              g_browser_process->GetApplicationLocale())
              .spec()));
  html_source->AddString("resolveUnstoppableDomainsSubDesc",
                         l10n_util::GetStringFUTF16(
                             IDS_SETTINGS_RESOLVE_UNSTOPPABLE_DOMAINS_SUB_DESC,
                             kUnstoppableDomainsLearnMoreURL));

  html_source->AddString(
      "ensOffchainLookupDesc",
      l10n_util::GetStringFUTF16(IDS_SETTINGS_ENABLE_ENS_OFFCHAIN_LOOKUP_DESC,
                                 kEnsOffchainLookupLearnMoreURL));
}  // NOLINT(readability/fn_size)

void BraveAddResources(content::WebUIDataSource* html_source,
                       Profile* profile) {
  BraveSettingsUI::AddResources(html_source, profile);
}

void BraveAddAboutStrings(content::WebUIDataSource* html_source,
                          Profile* profile) {
  std::u16string license = l10n_util::GetStringFUTF16(
      IDS_BRAVE_VERSION_UI_LICENSE, kBraveLicenseUrl,
      chrome::kChromeUICreditsURL16, kBraveBuildInstructionsUrl,
      // brave-core commit this copy was built from (build.sh passes it), or
      // the flyweb branch for builds without it.
      kFlyWebSourceTreePrefix +
          base::UTF8ToUTF16(version_info::GetFlyWebSourceCommit()));
  html_source->AddString("aboutProductLicense", license);
}

void BraveAddSyncStrings(content::WebUIDataSource* html_source) {
  std::u16string passphraseDecryptionErrorMessage = l10n_util::GetStringFUTF16(
      IDS_BRAVE_SYNC_PASSPHRASE_DECRYPTION_ERROR_MESSAGE, kBraveSyncGuideUrl);
  html_source->AddString("braveSyncPassphraseDecryptionErrorMessage",
                         passphraseDecryptionErrorMessage);
}

}  // namespace

void BraveAddLocalizedStrings(content::WebUIDataSource* html_source,
                              Profile* profile) {
  BraveAddCommonStrings(html_source, profile);
  BraveAddResources(html_source, profile);
  BraveAddAboutStrings(html_source, profile);
  BravePrivacyHandler::AddLoadTimeData(html_source, profile);
  BraveAddSyncStrings(html_source);

  // Load time data for flyweb://settings/extensions
  html_source->AddBoolean(
      "signInAllowedOnNextStartupInitialValue",
      profile->GetPrefs()->GetBoolean(prefs::kSigninAllowedOnNextStartup));

  html_source->AddBoolean("isMediaRouterEnabled",
                          media_router::MediaRouterEnabled(profile));

  html_source->AddBoolean(
      "isHttpsByDefaultEnabled",
      base::FeatureList::IsEnabled(net::features::kBraveHttpsByDefault));

  html_source->AddBoolean(
      "showStrictFingerprintingMode",
      base::FeatureList::IsEnabled(
          brave_shields::features::kBraveShowStrictFingerprintingMode));

  if (base::FeatureList::IsEnabled(
          net::features::kBraveFirstPartyEphemeralStorage)) {
    const webui::LocalizedString kSessionOnlyToEphemeralStrings[] = {
        {"cookiePageSessionOnlyExceptions",
         IDS_SETTINGS_COOKIES_USE_EPHEMERAL_STORAGE_EXCEPTIONS},
        {"siteSettingsSessionOnly",
         IDS_SETTINGS_SITE_SETTINGS_USE_EPHEMERAL_STORAGE},
        {"siteSettingsActionSessionOnly",
         IDS_SETTINGS_SITE_SETTINGS_USE_EPHEMERAL_STORAGE},
    };
    html_source->AddLocalizedStrings(kSessionOnlyToEphemeralStrings);
  }

  // Always disable upstream's side panel align option.
  // We add our customized option at preferred position.
  html_source->AddBoolean("showSidePanelOptions", false);

  // FlyWeb: no privacy guide. It offers options FlyWeb does not have, such as
  // enhanced protection, and says that data is sent when it is not.
  html_source->AddBoolean("showPrivacyGuide", false);

  // We're reinstating these cookie-related settings that were deleted upstream
  html_source->AddString(
      "cacheStorageLastModified",
      brave_l10n::GetLocalizedResourceUTF16String(
          IDS_SETTINGS_COOKIES_LOCAL_STORAGE_LAST_MODIFIED_LABEL));
  html_source->AddString("cacheStorageOrigin",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_LOCAL_STORAGE_ORIGIN_LABEL));
  html_source->AddString(
      "cacheStorageSize",
      brave_l10n::GetLocalizedResourceUTF16String(
          IDS_SETTINGS_COOKIES_LOCAL_STORAGE_SIZE_ON_DISK_LABEL));
  html_source->AddString(
      "cookieAccessibleToScript",
      brave_l10n::GetLocalizedResourceUTF16String(
          IDS_SETTINGS_COOKIES_COOKIE_ACCESSIBLE_TO_SCRIPT_LABEL));
  html_source->AddString("cookieCacheStorage",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_CACHE_STORAGE));
  html_source->AddString("cookieContent",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_COOKIE_CONTENT_LABEL));
  html_source->AddString("cookieCreated",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_COOKIE_CREATED_LABEL));
  html_source->AddString("cookieDatabaseStorage",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_DATABASE_STORAGE));
  html_source->AddString("cookieDomain",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_COOKIE_DOMAIN_LABEL));
  html_source->AddString("cookieExpires",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_COOKIE_EXPIRES_LABEL));
  html_source->AddString("cookieFileSystem",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_FILE_SYSTEM));
  html_source->AddString("cookieFlashLso",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_FLASH_LSO));
  html_source->AddString("cookieLocalStorage",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_LOCAL_STORAGE));
  html_source->AddString("cookieName",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_COOKIE_NAME_LABEL));
  html_source->AddString("cookiePath",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_COOKIE_PATH_LABEL));
  html_source->AddString("cookieSendFor",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_COOKIE_SENDFOR_LABEL));
  html_source->AddString("cookieServiceWorker",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_SERVICE_WORKER));
  html_source->AddString("cookieSharedWorker",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_SHARED_WORKER));
  html_source->AddString("cookieQuotaStorage",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_QUOTA_STORAGE));
  html_source->AddString("databaseOrigin",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_LOCAL_STORAGE_ORIGIN_LABEL));
  html_source->AddString("fileSystemOrigin",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_LOCAL_STORAGE_ORIGIN_LABEL));
  html_source->AddString(
      "fileSystemPersistentUsage",
      brave_l10n::GetLocalizedResourceUTF16String(
          IDS_SETTINGS_COOKIES_FILE_SYSTEM_PERSISTENT_USAGE_LABEL));
  html_source->AddString(
      "fileSystemTemporaryUsage",
      brave_l10n::GetLocalizedResourceUTF16String(
          IDS_SETTINGS_COOKIES_FILE_SYSTEM_TEMPORARY_USAGE_LABEL));
  html_source->AddString(
      "indexedDbSize",
      brave_l10n::GetLocalizedResourceUTF16String(
          IDS_SETTINGS_COOKIES_LOCAL_STORAGE_SIZE_ON_DISK_LABEL));
  html_source->AddString(
      "indexedDbLastModified",
      brave_l10n::GetLocalizedResourceUTF16String(
          IDS_SETTINGS_COOKIES_LOCAL_STORAGE_LAST_MODIFIED_LABEL));
  html_source->AddString("indexedDbOrigin",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_LOCAL_STORAGE_ORIGIN_LABEL));
  html_source->AddString(
      "localStorageLastModified",
      brave_l10n::GetLocalizedResourceUTF16String(
          IDS_SETTINGS_COOKIES_LOCAL_STORAGE_LAST_MODIFIED_LABEL));
  html_source->AddString("localStorageOrigin",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_LOCAL_STORAGE_ORIGIN_LABEL));
  html_source->AddString(
      "localStorageSize",
      brave_l10n::GetLocalizedResourceUTF16String(
          IDS_SETTINGS_COOKIES_LOCAL_STORAGE_SIZE_ON_DISK_LABEL));
  html_source->AddString("quotaOrigin",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_LOCAL_STORAGE_ORIGIN_LABEL));
  html_source->AddString(
      "quotaSize", brave_l10n::GetLocalizedResourceUTF16String(
                       IDS_SETTINGS_COOKIES_LOCAL_STORAGE_SIZE_ON_DISK_LABEL));
  html_source->AddString("serviceWorkerOrigin",
                         brave_l10n::GetLocalizedResourceUTF16String(
                             IDS_SETTINGS_COOKIES_LOCAL_STORAGE_ORIGIN_LABEL));
  html_source->AddString(
      "serviceWorkerSize",
      brave_l10n::GetLocalizedResourceUTF16String(
          IDS_SETTINGS_COOKIES_LOCAL_STORAGE_SIZE_ON_DISK_LABEL));
}

}  // namespace settings
