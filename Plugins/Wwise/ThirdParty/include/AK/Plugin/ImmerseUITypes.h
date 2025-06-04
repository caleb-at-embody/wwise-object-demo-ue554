/*
  ==============================================================================

   Copyright (c) 2025 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

#ifndef _EHM_PORTAL_UI_PARAMS_
#define _EHM_PORTAL_UI_PARAMS_

#ifdef __cplusplus
extern "C" {
#endif

    // Banner or message type
    typedef enum {
        EHM_UI_STATUS_NONE,
        EHM_UI_STATUS_INFO,
        EHM_UI_STATUS_WARNING,
        EHM_UI_STATUS_ERROR
    } EHM_UI_STATUS_TYPE;

    // State of toggle switch
    typedef enum {
        EHM_TOGGLE_STATE_UNKNOWN,
        EHM_TOGGLE_STATE_ON,
        EHM_TOGGLE_STATE_OFF
    } EHM_TOGGLE_STATE;

    // Defines what action a button should trigger
    typedef enum {
        EHM_CTA_NONE,
        EHM_CTA_PURCHASE,
        EHM_CTA_NAVIGATE_TO_CONFIG,
        EHM_CTA_SWITCH_TO_UNIVERSAL
    } EHM_CTA_ACTION;

    // Represents a UI button
    typedef struct {
        bool mVisible;
        bool mEnabled;
        const char* mLabel;
        EHM_CTA_ACTION mAction;
    } SEhmUiButton;

    // Represents a dropdown menu with options
    typedef struct {
        const char** mOptions;
        int mOptionCount;
    } SEhmUiDropdown;

    // Represents a dropdown menu and its associated instruction text
    typedef struct {
        bool mVisible;
        const char* mInstructionText;
        SEhmUiDropdown mHeadsetDropdown;
    } SEhmHeadsetBlock;

    // Represents a generic block of visible text
    typedef struct {
        bool mVisible;
        const char* mText;
    } SEhmUiTextBlock;

    // Represents a QR code and its associated instruction text
    typedef struct {
        bool mVisible;
        const char* mInstructionText;
        const char* mQrCodeUrl;
    } SEhmQRCodeBlock;

    // Represents a banner or message with a type (info, warning, etc.)
    typedef struct {
        bool mVisible;
        const char* mMessage;
        const char* mMessageDetails;
        EHM_UI_STATUS_TYPE mType;
    } SEhmUiStatusMessage;

    // Represents all components on the main landing page
    typedef struct {
        SEhmUiStatusMessage mStatusMessage;
        SEhmUiButton mPrimaryCtaButton;
        SEhmUiButton mSecondaryCtaButton;
    } SEhmUiMainPage;

    // Represents the EHM Toggle block and its associated instruction text
    typedef struct {
        bool mVisible;
        const char* mInstructionText;
        EHM_TOGGLE_STATE mToggleState;
    } SEhmToggleBlock;

    // Represents all components on the configuration page
    typedef struct {
        SEhmQRCodeBlock mQrCodeBlock;
        SEhmHeadsetBlock mHeadsetBlock;
        SEhmToggleBlock mEhmToggleBlock;
        SEhmUiTextBlock mPersonalizationStatusText;
        SEhmUiStatusMessage mStatusMessage;
        SEhmUiButton mCtaButton;
    } SEhmUiConfigPage;

    typedef struct {
        const char *mText;
    } SEhmUiGameOptionsPage;

    // Top-level struct passed to the game to render the full UI
    typedef struct {
        const char* mTitleText;    // "Enhanced Headphone Mode Portal"
        SEhmUiGameOptionsPage mGameOptionsPage;
        SEhmUiMainPage mMainPage;
        SEhmUiConfigPage mConfigPage;
        SEhmUiTextBlock mBackButtonHint;
    } SEhmUiParameters;

    typedef void (*UICallback)(const SEhmUiParameters*);

#ifdef __cplusplus
}
#endif

#endif // #ifndef _EHM_PORTAL_UI_PARAMS_
