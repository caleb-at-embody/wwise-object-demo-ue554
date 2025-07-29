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

typedef wchar_t ImmerseWideChar;
typedef char ImmerseChar;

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
  EHM_CTA_NAVIGATE_TO_UPSELL,
  EHM_CTA_NAVIGATE_TO_SETUP_QR,
  EHM_CTA_NAVIGATE_TO_SETUP_HEADSET,
  EHM_CTA_NAVIGATE_TO_HEADSET_SELECTOR,
  EHM_CTA_NAVIGATE_TO_GAME_OPTIONS
} EHM_CTA_ACTION;

// Represents a UI button
typedef struct {
  bool mVisible;
  bool mEnabled;
  const ImmerseWideChar *mLabel;
  EHM_CTA_ACTION mAction;
} SEhmUiButton;

// Represents a generic block of visible text
typedef struct {
  bool mVisible;
  const ImmerseWideChar *mText;
} SEhmUiTextBlock;

// Represents a banner or message with a type (info, warning, etc.)
typedef struct {
  bool mVisible;
  const ImmerseWideChar *mMessage;
  EHM_UI_STATUS_TYPE mType;
} SEhmUiStatusMessage;

// Represents the headset block (setup step 2) with text and button
typedef struct {
  bool mVisible;
  const ImmerseWideChar *mInstructionText;
  const ImmerseWideChar *mNoteText;
  SEhmUiButton mPrimaryCtaButton;
  SEhmUiButton mSecondaryCtaButton;
} SEhmUiSetupHeadsetBlock;

// Represents the QR-code block (setup step 1) and its status text
typedef struct {
  bool mVisible;
  const ImmerseWideChar *mInstructionText;
  const ImmerseWideChar *mNoteText;
  SEhmUiStatusMessage mStatusMessage;
  const ImmerseChar *mQrCodeUrl;
  SEhmUiButton mCtaButton;
} SEhmUiSetupQRBlock;

// Represents the Setup popup that contains both step 1 and step 2 blocks
typedef struct {
  SEhmUiSetupQRBlock mQrBlock;
  SEhmUiSetupHeadsetBlock mHeadsetBlock;
} SEhmUiSetupPopup;

// Represents all components on the Upsell page
typedef struct {
  const ImmerseWideChar *mUpsellBodyText;
  SEhmUiButton mPrimaryCtaButton;
  SEhmUiButton mSecondaryCtaButton;
} SEhmUiUpsellPage;

// Represents the EHM Toggle block and its associated status text
typedef struct {
  bool mVisible;
  bool mEnabled;
  const ImmerseWideChar *mToggleText;
  EHM_TOGGLE_STATE mToggleState;
} SEhmToggleBlock;

// Top-level struct passed to the game to render the full UI
typedef struct {
  SEhmToggleBlock mEhmToggleBlock;
  SEhmUiUpsellPage mEhmUpsellPage;
  SEhmUiSetupPopup mEhmUiSetupPopup;
  SEhmUiStatusMessage mStatusMessage;
  const ImmerseWideChar *mCreateOrManageProfileText;
  SEhmUiTextBlock mFooterInfoText;
  SEhmUiButton mPrimaryCtaButton;
  SEhmUiButton mSecondaryCtaButton;
  SEhmUiButton mTertiaryCtaButton;
} SEhmUiParameters;

typedef void (*UICallback)(const SEhmUiParameters *);

#ifdef __cplusplus
}
#endif

#endif // #ifndef _EHM_PORTAL_UI_PARAMS_
