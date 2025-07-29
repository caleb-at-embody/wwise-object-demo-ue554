/*
  ==============================================================================

   Copyright (c) 2024, 2025 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

#include "ImmerseApiHelperBase.h"
#include "UImmerseTestUtilities.h"
#include "ImmerseTypesReflection_generated.h"
#include <cassert>

#include <AK/Plugin/ImmerseAsyncTypes.h>
#include <AK/Plugin/ImmerseInterfaceAsync.h>
#include <AK/Plugin/ImmerseUITypes.h>

////////////////////////////////////////////////////////////////
void ImmerseAsyncCallback(const SImmerseApiStatus* inDataStatus, void* inUserData)
{
    assert(inDataStatus != nullptr);
    if (inDataStatus != nullptr)
    {
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
            TEXT("API Call Type: %d"), inDataStatus->mApiCallType);
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, TEXT("Status: %d"),
            inDataStatus->mStatus);

        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
            TEXT("Status Code: %s"),
            inDataStatus->mStatusInfo.mStatusCode
            ? UTF8_TO_TCHAR(inDataStatus->mStatusInfo.mStatusCode)
            : TEXT("N/A"));

        /*
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
            TEXT("Status Message Headline: %s"),
            inDataStatus->mStatusInfo.mStatusMessageHeadline
            ? UTF8_TO_TCHAR(inDataStatus->mStatusInfo.mStatusMessageHeadline)
            : TEXT("N/A"));
        */

        /*
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
            TEXT("Status Message Body: %s"),
            inDataStatus->mStatusInfo.mStatusMessageBody
            ? UTF8_TO_TCHAR(inDataStatus->mStatusInfo.mStatusMessageBody)
            : TEXT("N/A"));
        */

        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
            TEXT("License Type: %s"),
            inDataStatus->mStatusInfo.mLicenseType
            ? UTF8_TO_TCHAR(inDataStatus->mStatusInfo.mLicenseType)
            : TEXT("N/A"));

        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
            TEXT("License Days Remaining: %d"),
            inDataStatus->mStatusInfo.mLicenseDaysRemaining);

        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
            TEXT("QR Code File Path: %s"),
            inDataStatus->mStatusInfo.mQRCodeFilePath
            ? UTF8_TO_TCHAR(inDataStatus->mStatusInfo.mQRCodeFilePath)
            : TEXT("N/A"));

        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
            TEXT("QR Code Embedded URL: %s"),
            inDataStatus->mStatusInfo.mQRCodeEmbeddedUrl
            ? UTF8_TO_TCHAR(inDataStatus->mStatusInfo.mQRCodeEmbeddedUrl)
            : TEXT("N/A"));

        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, TEXT("Buy Now URL: %s"),
            inDataStatus->mStatusInfo.mBuyNowUrl
            ? UTF8_TO_TCHAR(inDataStatus->mStatusInfo.mBuyNowUrl)
            : TEXT("N/A"));

        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, TEXT("Spatial audio mode: %d"),
            inDataStatus->mStatusInfo.mSpatialAudioMode);

        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, TEXT("Ping Server For Cosmetic Item: %d"),
            inDataStatus->mCosmeticItemInfo.mPingServerForLicenseStatus);

        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, TEXT("Cosmetic Item Unlocked: %d"),
            inDataStatus->mCosmeticItemInfo.mCosmeticItemUnlocked);

        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, TEXT("Product Name for Server API: %d"),
            inDataStatus->mCosmeticItemInfo.mProductNameForServerAPI);

        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, TEXT("--------"));

        if (inDataStatus->mStatusInfo.mQRCodeFilePath != nullptr)
        {
            UImmerseTestUtilities::GetInstance()->SetQRImageFilePath(inDataStatus->mStatusInfo.mQRCodeFilePath);
        }

        IMMERSE_API_CALL_TYPE callType = inDataStatus->mApiCallType;
        FString callTypeString = to_string(callType);
        // FString messageHeadline = "";
        // FString messageBody = "";
        FString statusCode = "";
        FString licenseType = "";
        FString profileName = "";
        FString spatialAudioMode = "";
        FString immerseStatus = "";
        FString userState = "";
        int licenseDaysRemaining = 0;

        FString cosmeticItemState = "";
        FString pingServerForLicenseStatus = "";
        FString productNameForServerAPI = "";

        // if (inDataStatus->mStatusInfo.mStatusMessageHeadline != nullptr &&
        //     inDataStatus->mStatusInfo.mStatusMessageBody != nullptr)
        if (inDataStatus->mStatusInfo.mStatusCode != nullptr)
        {
            // messageHeadline = UTF8_TO_TCHAR(inDataStatus->mStatusInfo.mStatusMessageHeadline);
            // messageBody = UTF8_TO_TCHAR(inDataStatus->mStatusInfo.mStatusMessageBody);
            statusCode = UTF8_TO_TCHAR(inDataStatus->mStatusInfo.mStatusCode);
            licenseType = UTF8_TO_TCHAR(inDataStatus->mStatusInfo.mLicenseType);
            licenseDaysRemaining = inDataStatus->mStatusInfo.mLicenseDaysRemaining;
            spatialAudioMode = to_string(inDataStatus->mStatusInfo.mSpatialAudioMode);
            profileName = inDataStatus->mStatusInfo.mProfileName;
            immerseStatus = to_string(inDataStatus->mStatus);
            userState = to_string(inDataStatus->mUserState);

            cosmeticItemState = inDataStatus->mCosmeticItemInfo.mCosmeticItemUnlocked
                ? TEXT("Unlocked") : TEXT("Locked");

            pingServerForLicenseStatus = inDataStatus->mCosmeticItemInfo.mPingServerForLicenseStatus
                ? TEXT("True") : TEXT("False");

            productNameForServerAPI = UTF8_TO_TCHAR(inDataStatus->mCosmeticItemInfo.mProductNameForServerAPI);
            if (inDataStatus->mStatusInfo.mQRCodeEmbeddedUrl)
            {
                UImmerseTestUtilities::GetInstance()->SetQRCodeUrl(inDataStatus->mStatusInfo.mQRCodeEmbeddedUrl);
            }
        }

        FStatusMessageContents message;
        message.LastCallType = callTypeString;
        // message.MessageHeadline = messageHeadline;
        // message.MessageBody = messageBody;
        message.StatusCode = statusCode;
        message.MessageLicenseType = licenseType;
        message.LicenseDaysRemaining = FString::Printf(TEXT("%d"), licenseDaysRemaining);
        message.SpatialAudioMode = spatialAudioMode;
        message.ImmerseStatus = immerseStatus;
        message.isPurchasedUser = false;
        message.ProfileName = profileName;
        message.UserState = userState;
        message.CosmeticItemState = cosmeticItemState;
        message.PingServerForLicenseStatus = pingServerForLicenseStatus;
        message.ProductNameForServerAPI = productNameForServerAPI;
        message.VerifyPurchaseNetworkCallResponse = "";
        UImmerseTestUtilities::GetInstance()->SetStatusMessage(message);

        if (callType == IMMERSE_API_CALL_SETUSERID)
        {
            UImmerseTestUtilities::GetInstance()->EnableQrCodeDrawing();
        }
    }
}

////////////////////////////////////////////////////////////////
// (DIFFERENCE)
/*
void LogEhmUIPortalCallback(const SEhmUiParameters* InUiParams)
{
    if (!InUiParams) {
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Warning, TEXT("InUiParams is null"));
        return;
    }

    // ========= Title =========
    if (InUiParams->mTitleText) {
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
            TEXT("UI Title: %s"), InUiParams->mTitleText);
    }

    // ========= Main Page =========
    const SEhmUiMainPage& mainPage = InUiParams->mMainPage;

    // Status Message
    if (mainPage.mStatusMessage.mVisible && mainPage.mStatusMessage.mMessage) {
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
               TEXT("MainPage StatusMessage: %s"), mainPage.mStatusMessage.mMessage);

        if (mainPage.mStatusMessage.mMessageDetails) {
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("MainPage StatusMessage Details: %s"), mainPage.mStatusMessage.mMessageDetails);
        }

        switch (mainPage.mStatusMessage.mType) {
        case EHM_UI_STATUS_NONE:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("MainPage StatusMessage Type: EHM_UI_STATUS_NONE"));
            break;
        case EHM_UI_STATUS_INFO:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("MainPage StatusMessage Type: EHM_UI_STATUS_INFO"));
            break;
        case EHM_UI_STATUS_WARNING:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Warning,
                   TEXT("MainPage StatusMessage Type: EHM_UI_STATUS_WARNING"));
            break;
        case EHM_UI_STATUS_ERROR:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Error,
                   TEXT("MainPage StatusMessage Type: EHM_UI_STATUS_ERROR"));
            break;
        default:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Warning,
                   TEXT("MainPage StatusMessage Type: Unknown enum value"));
            break;
        }
    }

    // Primary CTA Button
    const SEhmUiButton& primaryButton = mainPage.mPrimaryCtaButton;
    if (primaryButton.mVisible && primaryButton.mLabel) {
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
               TEXT("Main Page Primary Button Label: %s"),
               (primaryButton.mLabel));

        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
               TEXT("Main Page Primary Button Enabled: %s"),
               primaryButton.mEnabled ? TEXT("true") : TEXT("false"));

        switch (primaryButton.mAction) {
        case EHM_CTA_NONE:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("Main Page Primary Button Action: EHM_CTA_NONE"));
            break;
        case EHM_CTA_PURCHASE:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("Main Page Primary Button Action: EHM_CTA_PURCHASE"));
            break;
        case EHM_CTA_NAVIGATE_TO_CONFIG:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("Main Page Primary Button Action: EHM_CTA_NAVIGATE_TO_CONFIG"));
            break;
        case EHM_CTA_SWITCH_TO_UNIVERSAL:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("Main Page Primary Button Action: EHM_CTA_SWITCH_TO_UNIVERSAL"));
            break;
        default:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Warning,
                   TEXT("Main Page Primary Button Action: Unknown enum value"));
            break;
        }
    }

    // Secondary CTA Button
    const SEhmUiButton& secondaryButton = mainPage.mSecondaryCtaButton;
    if (secondaryButton.mVisible && secondaryButton.mLabel) {
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
               TEXT("Main Page Secondary Button Label: %s"), secondaryButton.mLabel);

        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
               TEXT("Main Page Secondary Button Enabled: %s"),
               secondaryButton.mEnabled ? TEXT("true") : TEXT("false"));

        switch (secondaryButton.mAction) {
        case EHM_CTA_NONE:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("Main Page Secondary Button Action: EHM_CTA_NONE"));
            break;
        case EHM_CTA_PURCHASE:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("Main Page Secondary Button Action: EHM_CTA_PURCHASE"));
            break;
        case EHM_CTA_NAVIGATE_TO_CONFIG:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("Main Page Secondary Button Action: EHM_CTA_NAVIGATE_TO_CONFIG"));
            break;
        case EHM_CTA_SWITCH_TO_UNIVERSAL:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("Main Page Secondary Button Action: EHM_CTA_SWITCH_TO_UNIVERSAL"));
            break;
        default:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Warning,
                   TEXT("Main Page Secondary Button Action: Unknown enum value"));
            break;
        }
    }

    // ========= Config Page =========
    const SEhmUiConfigPage& configPage = InUiParams->mConfigPage;

    // QR Code block
    if (configPage.mQrCodeBlock.mVisible && configPage.mQrCodeBlock.mQrCodeUrl) {
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
               TEXT("Config Page QR Instruction: %s"),
               (configPage.mQrCodeBlock.mInstructionText));
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
               TEXT("Config Page QR URL: %s"), UTF8_TO_TCHAR(configPage.mQrCodeBlock.mQrCodeUrl));
    }

    // Headset block
    if (configPage.mHeadsetBlock.mVisible) {
        const TCHAR* instructionText = configPage.mHeadsetBlock.mInstructionText ? configPage.mHeadsetBlock.mInstructionText
                                                                                 : TEXT("");
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
               TEXT("Config Page Headset Instruction: %s"), (instructionText));

        const SEhmUiDropdown& dropdown = configPage.mHeadsetBlock.mHeadsetDropdown;

        if (dropdown.mOptions) {
            for (int i = 0; i < dropdown.mOptionCount; ++i) {
                const char* option = dropdown.mOptions[i] ? dropdown.mOptions[i] : "";
                FString option_string = option;
                UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, TEXT("Config Page Option %d: %s"), i, (*option_string));
            }
        }
    }

    // Ehm Toggle block
    if (configPage.mEhmToggleBlock.mVisible) {
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
               TEXT("Config Page Toggle Instruction: %s"), configPage.mEhmToggleBlock.mInstructionText);

        // Switch on EHM_TOGGLE_STATE
        switch (configPage.mEhmToggleBlock.mToggleState) {
        case EHM_TOGGLE_STATE_UNKNOWN:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                TEXT("Config Page Toggle State: EHM_TOGGLE_STATE_UNKNOWN"));
            break;
        case EHM_TOGGLE_STATE_ON:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                TEXT("Config Page Toggle State: EHM_TOGGLE_STATE_ON"));
            break;
        case EHM_TOGGLE_STATE_OFF:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                TEXT("Config Page Toggle State: EHM_TOGGLE_STATE_OFF"));
            break;
        default:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Warning,
                TEXT("Config Page Toggle State: Unknown enum value"));
            break;
        }
    }

    // Personalization Status
    if (configPage.mPersonalizationStatusText.mVisible && configPage.mPersonalizationStatusText.mText) {
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
               TEXT("Config Page Personalization Status: %s"), configPage.mPersonalizationStatusText.mText);
    }

    // StatusMessage
    if (configPage.mStatusMessage.mVisible && configPage.mStatusMessage.mMessage) {
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
               TEXT("Config Page StatusMessage: %s"), configPage.mStatusMessage.mMessage);

        if (configPage.mStatusMessage.mMessageDetails) {
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("Config Page StatusMessage Details: %s"), configPage.mStatusMessage.mMessageDetails);
        }

        switch (configPage.mStatusMessage.mType) {
        case EHM_UI_STATUS_NONE:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("Config Page StatusMessage Type: EHM_UI_STATUS_NONE"));
            break;
        case EHM_UI_STATUS_INFO:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("Config Page StatusMessage Type: EHM_UI_STATUS_INFO"));
            break;
        case EHM_UI_STATUS_WARNING:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Warning,
                   TEXT("Config Page StatusMessage Type: EHM_UI_STATUS_WARNING"));
            break;
        case EHM_UI_STATUS_ERROR:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Error,
                   TEXT("Config Page StatusMessage Type: EHM_UI_STATUS_ERROR"));
            break;
        default:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Warning,
                   TEXT("Config Page StatusMessage Type: Unknown enum value"));
            break;
        }
    }

    // CTA Button
    if (configPage.mCtaButton.mVisible && configPage.mCtaButton.mLabel) {
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
               TEXT("Config Page CTA Button Label: %s"), configPage.mCtaButton.mLabel);

        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
               TEXT("Config Page CTA Button Enabled: %s"),
               configPage.mCtaButton.mEnabled ? TEXT("true") : TEXT("false"));

        switch (configPage.mCtaButton.mAction) {
        case EHM_CTA_NONE:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("Config Page CTA Button Action: EHM_CTA_NONE"));
            break;
        case EHM_CTA_PURCHASE:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("Config Page CTA Button Action: EHM_CTA_PURCHASE"));
            break;
        case EHM_CTA_NAVIGATE_TO_CONFIG:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("Config Page CTA Button Action: EHM_CTA_NAVIGATE_TO_CONFIG"));
            break;
        case EHM_CTA_SWITCH_TO_UNIVERSAL:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                   TEXT("Config Page CTA Button Action: EHM_CTA_SWITCH_TO_UNIVERSAL"));
            break;
        default:
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Warning,
                   TEXT("Config Page CTA Button Action: Unknown enum value"));
            break;
        }
    }

    // ========== GameOptionsPage ==========
    if (InUiParams->mGameOptionsPage.mText) {
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
               TEXT("Game Options Page Text: %s"), InUiParams->mGameOptionsPage.mText);
    }

    // ========= Back Button Hint =========
    if (InUiParams->mBackButtonHint.mVisible && InUiParams->mBackButtonHint.mText) {
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
               TEXT("Back Button Hint: %s"), InUiParams->mBackButtonHint.mText);
    }
}
*/

/*
void EhmUIPortalCallback(const SEhmUiParameters* InUiParams)
{
    if (IsEngineExitRequested())
    {
        return;
    }

    assert(InUiParams != nullptr);
    if (InUiParams == nullptr) {
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Error,
               TEXT("EhmUIPortalCallback called with a null pointer"));
        return;
    }

    LogEhmUIPortalCallback(InUiParams);

    UImmerseTestUtilities* Manager = UImmerseTestUtilities::GetInstance();
    if (Manager != nullptr)
    {
        FCriticalSection *mutex;
        mutex = Manager->GetCriticalSection();
        if (mutex)
        {
            FScopeLock Lock(mutex);
            Manager->ReflectPortalData(InUiParams);
        }
    }
}
*/
