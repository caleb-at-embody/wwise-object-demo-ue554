/*
  ==============================================================================

   Copyright (c) 2024, 2025 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

// clang-format off
#include "ImmerseApiHelperBase.h"
#include "AkAudioDevice.h"
#include <string>
#include <cassert>

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/GameInstance.h"

#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "HAL/PlatformFilemanager.h"
#include "Misc/SecureHash.h"

#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "HttpModule.h"
// clang-format on

#include <AK/Plugin/ImmerseAsyncTypes.h>
#include <AK/Plugin/ImmerseInterfaceAsync.h>

#include "Wwise/API/WwiseSoundEngineAPI.h"
#include "Wwise/WwiseSoundEngine_2023_1.h"
#include "Wwise/EmbodyVRImmerse_WwiseUE.h"
#include <string>

#pragma optimize("", off)

USingletonManager *USingletonManager::SingletonInstance = nullptr;
FString USingletonManager::QRImagePath;
FString USingletonManager::LastCallType;
FString USingletonManager::StatusCodeMessageHeadline;
FString USingletonManager::StatusCodeMessageBody;
FString USingletonManager::StatusCodeMessageLicenseType;
FString USingletonManager::StatusSpatialAudioMode;
FString USingletonManager::StatusProfileName;
FString USingletonManager::StatusImmerseStatus;
FString USingletonManager::StatusUserState;
FString USingletonManager::StatusCosmeticItemState;
FString USingletonManager::StatusPingServerForLicenseStatus;
FString USingletonManager::StatusProductNameForServerAPI;
FString USingletonManager::VerifyPurchaseNetworkCallResponse;
FString USingletonManager::LatestQrCodeUrl;
bool USingletonManager::LatestQrCodeUrlReported = true;
int USingletonManager::StatusCodeMessageLicenseDaysRemaining = -1;

// Version number and Microsoft store IDs are defined here:
#include "../../../immerse_plugin_version.inc"

DECLARE_LOG_CATEGORY_EXTERN(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, All);
DEFINE_LOG_CATEGORY(____LOG_IMMERSE_INTEGRATION_HELPER____);

class FStaticImmerseEnginePathInitializer
{
    FString ImmerseDllPath;

public:
    FStaticImmerseEnginePathInitializer()
    {
#if PLATFORM_WINGDK
        ImmerseDllPath = FPaths::ProjectDir() + "Plugins/Wwise/ThirdParty/ImmerseEngine/WinGC_vc170/Release/";
#elif PLATFORM_XSX
        ImmerseDllPath = FPaths::ProjectDir() + "Plugins/Wwise/ThirdParty/ImmerseEngine/XboxSeriesX_vc170/Release/";
#elif PLATFORM_PS5
        ImmerseDllPath = "/workspace/prx";
#else
        ImmerseDllPath = FPaths::ProjectDir() + "Plugins/Wwise/ThirdParty/ImmerseEngine/x64_vc170/Release/";
#endif
        EmbodyVRImmerse_WwiseUE::SetImmerseEnginePath(ImmerseDllPath);
        UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, TEXT("Immerse Engine DLLs in: %s"), *ImmerseDllPath);
    }

    const FString& GetImmerseDllPath() const {
        return ImmerseDllPath;
    }
};

// Static object that triggers the function call before main()
static FStaticImmerseEnginePathInitializer StaticInit;

////////////////////////////////////////////////////////////////
// Kept in sync with ImmerseAsyncTypes.h
FString ConvertApiCallTypeToStatusString(IMMERSE_API_CALL_TYPE callType) {
  FString statusString;
  switch (callType) {
  case IMMERSE_API_CALL_INITIALIZE:
      return "IMMERSE_API_CALL_INITIALIZE";
  case IMMERSE_API_CALL_SETUSERID:
      return "IMMERSE_API_CALL_SETUSERID";
  case IMMERSE_API_CALL_ENABLEIMMERSE:
      return "IMMERSE_API_CALL_ENABLEIMMERSE";
  case IMMERSE_API_CALL_GETIMMERSEAPIWEBAPPQRCODE:
      return "IMMERSE_API_CALL_GETIMMERSEAPIWEBAPPQRCODE";
  case IMMERSE_API_CALL_CHECKUSERSTATUS:
      return "IMMERSE_API_CALL_CHECKUSERSTATUS";
  case IMMERSE_API_CALL_RESETUSER:
      return "IMMERSE_API_CALL_RESETUSER";
  case IMMERSE_API_CALL_LAUNCHINAPPPURCHASE:
      return "IMMERSE_API_CALL_LAUNCHINAPPPURCHASE";
  case IMMERSE_API_CALL_INITIALIZECOMMERCE:
      return "IMMERSE_API_CALL_INITIALIZECOMMERCE";
  case IMMERSE_API_CALL_ENABLEHPEQ:
      return "IMMERSE_API_CALL_ENABLEHPEQ";
  case IMMERSE_API_CALL_SETCOSMETICITEMSTATE:
      return "IMMERSE_API_CALL_SETCOSMETICITEMSTATE";
      }
  return "";
}

////////////////////////////////////////////////////////////////
// Kept in sync with ImmerseAsyncTypes.h
FString SpatialAudioModeToStatusString(SPATIAL_AUDIO_MODE mode)
{
    switch (mode)
    {
    case SPATIAL_AUDIO_MODE::IMMERSE_STEREODOWNMIX:
        return "IMMERSE_STEREODOWNMIX";
    case SPATIAL_AUDIO_MODE::IMMERSE_PERSONALIZED:
        return "IMMERSE_PERSONALIZED";
    // case SPATIAL_AUDIO_MODE::IMMERSE_UNIVERSAL:
    //     return "IMMERSE_UNIVERSAL";
    }
    return "";
}

////////////////////////////////////////////////////////////////
// Kept in sync with ImmerseAsyncTypes.h
FString ImmerseUserStateToStatusString(IMMERSE_USER_STATE state)
{
    switch (state)
    {
    case IMMERSE_USER_NOT_SET:
        return "IMMERSE_USER_NOT_SET";
    case IMMERSE_TRIAL_NO_PERSONALIZED_HRTF:
        return "IMMERSE_TRIAL_NO_PERSONALIZED_HRTF";
    case IMMERSE_TRIAL_PERSONALIZED_HRTF_READY_DISABLED:
        return "IMMERSE_TRIAL_PERSONALIZED_HRTF_READY_DISABLED";
    case IMMERSE_TRIAL_PERSONALIZED_HRTF_ENABLED:
        return "IMMERSE_TRIAL_PERSONALIZED_HRTF_ENABLED";
    case IMMERSE_TRIAL_LICENSE_EXPIRED:
        return "IMMERSE_TRIAL_LICENSE_EXPIRED";
    case IMMERSE_PURCHASED_NO_PERSONALIZED_HRTF:
        return "IMMERSE_PURCHASED_NO_PERSONALIZED_HRTF";
    case IMMERSE_PURCHASED_PERSONALIZED_HRTF_READY_DISABLED:
        return "IMMERSE_PURCHASED_PERSONALIZED_HRTF_READY_DISABLED";
    case IMMERSE_PURCHASED_PERSONALIZED_HRTF_ENABLED:
        return "IMMERSE_PURCHASED_PERSONALIZED_HRTF_ENABLED";
    case IMMERSE_PURCHASED_LICENSE_EXPIRED:
        return "IMMERSE_PURCHASED_LICENSE_EXPIRED";
    case IMMERSE_ERROR:
        return "IMMERSE_ERROR";
    }
    return "";
}

////////////////////////////////////////////////////////////////
// Kept in sync with ImmerseAsyncTypes.h
FString ImmerseStatusToStatusString(IMMERSE_STATUS status)
{
    switch (status)
    {
    case IMMERSE_STATUS_SUCCESS:
        return "IMMERSE_STATUS_SUCCESS";
    case IMMERSE_STATUS_FAIL:
        return "IMMERSE_STATUS_FAIL";
    case IMMERSE_STATUS_NOT_INSTALLED:
        return "IMMERSE_STATUS_NOT_INSTALLED";
    case IMMERSE_STATUS_DEFAULT:
        return "IMMERSE_STATUS_DEFAULT";
    case IMMERSE_STATUS_NO_USER_ID:
        return "IMMERSE_STATUS_NO_USER_ID";
    case IMMERSE_STATUS_NETWORK_ERROR:
        return "IMMERSE_STATUS_NETWORK_ERROR";
    case IMMERSE_STATUS_SERVER_ERROR:
        return "IMMERSE_STATUS_SERVER_ERROR";
    case IMMERSE_STATUS_NOT_AUTHORIZED:
        return "IMMERSE_STATUS_NOT_AUTHORIZED";
    case IMMERSE_STATUS_NO_LICENSE:
        return "IMMERSE_STATUS_NO_LICENSE";
    case IMMERSE_STATUS_LICENSE_EXPIRED:
        return "IMMERSE_STATUS_LICENSE_EXPIRED";
    case IMMERSE_STATUS_NO_IMAGE_DISABLED:
        return "IMMERSE_STATUS_NO_IMAGE_DISABLED";
    case IMMERSE_STATUS_HRTF_DATA_ERROR:
        return "IMMERSE_STATUS_HRTF_DATA_ERROR";
    case IMMERSE_STATUS_PERSONALIZED_READY_DISABLED:
        return "IMMERSE_STATUS_PERSONALIZED_READY_DISABLED";
    case IMMERSE_STATUS_ENABLED:
        return "IMMERSE_STATUS_ENABLED";
    case IMMERSE_STATUS_NEW_HRTF:
        return "IMMERSE_STATUS_NEW_HRTF";
    case IMMERSE_STATUS_DATA_STARTED:
        return "IMMERSE_STATUS_DATA_STARTED";
    case IMMERSE_STATUS_DATA_ONBOARDING:
        return "IMMERSE_STATUS_DATA_ONBOARDING";
    case IMMERSE_STATUS_DATA_AUTHORIZING:
        return "IMMERSE_STATUS_DATA_AUTHORIZING";
    case IMMERSE_STATUS_DATA_PREPARING_DOWNLOAD:
        return "IMMERSE_STATUS_DATA_PREPARING_DOWNLOAD";
    case IMMERSE_STATUS_DATA_DOWNLOADING:
        return "IMMERSE_STATUS_DATA_DOWNLOADING";
    case IMMERSE_STATUS_DATA_FINISHED:
        return "IMMERSE_STATUS_DATA_FINISHED";
    case IMMERSE_STATUS_FAIL_NETWORK:
        return "IMMERSE_STATUS_FAIL_NETWORK";
    case IMMERSE_STATUS_FAIL_DOWNLOAD:
        return "IMMERSE_STATUS_FAIL_DOWNLOAD";
    case IMMERSE_STATUS_FAIL_SAVE:
        return "IMMERSE_STATUS_FAIL_SAVE";
    case IMMERSE_STATUS_FAIL_SETUSERID_IMMERSE_ENABLED:
        return "IMMERSE_STATUS_FAIL_SETUSERID_IMMERSE_ENABLED";
    case IMMERSE_STATUS_FAIL_SETUSERID_SAME_USER:
        return "IMMERSE_STATUS_FAIL_SETUSERID_SAME_USER";
    case IMMERSE_STATUS_FAIL_RESETUSER_IMMERSE_ENABLED:
        return "IMMERSE_STATUS_FAIL_RESETUSER_IMMERSE_ENABLED";
    case IMMERSE_STATUS_INVALID:
        return "IMMERSE_STATUS_INVALID";
    }
    return "ImmerseStatusToStatusString_undef";
}

////////////////////////////////////////////////////////////////
void ImmerseAsyncCallback(const SImmerseApiStatus *inDataStatus,
                          void *inUserData) {
  assert(inDataStatus != nullptr);
  if (inDataStatus != nullptr) {
    UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
           TEXT("API Call Type: %d"), inDataStatus->mApiCallType);
    UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, TEXT("Status: %d"),
           inDataStatus->mStatus);

    UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
           TEXT("Status Message Headline: %s"),
           inDataStatus->mStatusInfo.mStatusMessageHeadline
               ? UTF8_TO_TCHAR(inDataStatus->mStatusInfo.mStatusMessageHeadline)
               : TEXT("N/A"));

    UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
           TEXT("Status Message Body: %s"),
           inDataStatus->mStatusInfo.mStatusMessageBody
               ? UTF8_TO_TCHAR(inDataStatus->mStatusInfo.mStatusMessageBody)
               : TEXT("N/A"));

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

    if (inDataStatus->mStatusInfo.mQRCodeFilePath != nullptr) {
      UImmerseApiHelperBase::UpdateQRImageFilePath(inDataStatus->mStatusInfo.mQRCodeFilePath);
    }
    IMMERSE_API_CALL_TYPE callType = inDataStatus->mApiCallType;
    FString callTypeString = ConvertApiCallTypeToStatusString(callType);
    FString messageHeadline = "";
    FString messageBody = "";
    FString licenseType = "";
    FString profileName = "";
    FString spatialAudioMode = "";
    FString immerseStatus = "";
    FString userState = "";
    int licenseDaysRemaining = 0;

    FString cosmeticItemState = ""; 
    FString pingServerForLicenseStatus = "";
    FString productNameForServerAPI = "";

    if (inDataStatus->mStatusInfo.mStatusMessageHeadline != nullptr &&
        inDataStatus->mStatusInfo.mStatusMessageBody != nullptr) {
      messageHeadline = UTF8_TO_TCHAR(inDataStatus->mStatusInfo.mStatusMessageHeadline);
      messageBody = UTF8_TO_TCHAR(inDataStatus->mStatusInfo.mStatusMessageBody);
      licenseType = UTF8_TO_TCHAR(inDataStatus->mStatusInfo.mLicenseType);
      licenseDaysRemaining = inDataStatus->mStatusInfo.mLicenseDaysRemaining;
      spatialAudioMode = SpatialAudioModeToStatusString(inDataStatus->mStatusInfo.mSpatialAudioMode);
      profileName = inDataStatus->mStatusInfo.mProfileName;
      immerseStatus = ImmerseStatusToStatusString(inDataStatus->mStatus);
      userState = ImmerseUserStateToStatusString(inDataStatus->mUserState);

      cosmeticItemState = inDataStatus->mCosmeticItemInfo.mCosmeticItemUnlocked
                                ? TEXT("Unlocked") : TEXT("Locked");

      pingServerForLicenseStatus = inDataStatus->mCosmeticItemInfo.mPingServerForLicenseStatus
                                        ?  TEXT("True") : TEXT("False");

      productNameForServerAPI = UTF8_TO_TCHAR(inDataStatus->mCosmeticItemInfo.mProductNameForServerAPI);
      if (inDataStatus->mStatusInfo.mQRCodeEmbeddedUrl)
      {
          USingletonManager::GetInstance()->SetQRCodeUrl(inDataStatus->mStatusInfo.mQRCodeEmbeddedUrl);
      }
    }
    UImmerseApiHelperBase::UpdateStatusMessage(
      callTypeString, messageHeadline, messageBody, licenseType,
      licenseDaysRemaining, spatialAudioMode, profileName, immerseStatus, userState,
      cosmeticItemState, pingServerForLicenseStatus, productNameForServerAPI
      );

    if (callType == IMMERSE_API_CALL_SETUSERID) {
      USingletonManager::GetInstance()->AllowDrawingQRCodeImage = true;
    }
  }
}

USingletonManager *USingletonManager::GetInstance() {
  if (!SingletonInstance) {
    SingletonInstance = NewObject<USingletonManager>(
        (UObject *)GetTransientPackage(), USingletonManager::StaticClass());
    // Prevents garbage collection
    SingletonInstance->AddToRoot();
  }
  return SingletonInstance;
}

void USingletonManager::DestroyInstance() {
  if (SingletonInstance) {
    SingletonInstance->RemoveFromRoot();
    SingletonInstance = nullptr;
  }
}

void USingletonManager::SetQRImageFilePath(const FString &FilePath) {
  QRImagePath = FilePath;
}

void USingletonManager::SetQRCodeUrl(const FString& qrCodeUrl)
{
    if (qrCodeUrl.Len() > 0)
    {
        LatestQrCodeUrlReported = false;
        LatestQrCodeUrl = qrCodeUrl;
    }
}

void USingletonManager::SetStatusMessage(const FString &CallType,
                                         const FString &MessageHeadline,
                                         const FString &MessageBody,
                                         const FString &LicenseType,
                                         int LicenseDaysRemaining,
                                         const FString &SpatialAudioMode, 
                                         const FString &ProfileName,
                                         const FString &ImmerseStatus,
                                         const FString &UserState,
                                         const FString& cosmeticItemState,
                                         const FString& pingServerForLicenseStatus,
                                         const FString& productNameForServerAPI)
{
  LastCallType = CallType;
  StatusCodeMessageHeadline = MessageHeadline;
  StatusCodeMessageBody = MessageBody;
  StatusCodeMessageLicenseType = LicenseType;
  StatusCodeMessageLicenseDaysRemaining = LicenseDaysRemaining;
  StatusSpatialAudioMode = SpatialAudioMode;
  StatusProfileName = ProfileName;
  StatusImmerseStatus = ImmerseStatus;
  StatusUserState = UserState;
  StatusCosmeticItemState = cosmeticItemState;
  StatusPingServerForLicenseStatus = pingServerForLicenseStatus;
  StatusProductNameForServerAPI = productNameForServerAPI;
}

FString USingletonManager::GetQRFilePath(FString& OutHash)
{
  FString FilePath = QRImagePath;
  if (FPaths::FileExists(FilePath))
  {
    FMD5Hash FileHash = FMD5Hash::HashFile(*FilePath);
    if (FileHash.IsValid()) {
      OutHash = LexToString(FileHash);
    } else {
      OutHash = FString::Printf(TEXT("Failed to compute hash for file: %s"), *FilePath);
    }
  } else {
    OutHash = FString::Printf(TEXT("File does not exist: %s"), *FilePath);
  }
  return FilePath;
}

bool USingletonManager::ProcessQRImageUpdate(FString& QrCodePath, FString& QrCodeFileHash, const FString& NewPath, const FString& NewHash) {
  bool result = false;
  if (NewPath.IsEmpty() || NewHash.IsEmpty() || !USingletonManager::GetInstance()->AllowDrawingQRCodeImage) {
    return result;
  }
  result = QrCodePath != NewPath || QrCodeFileHash != NewHash;
  if (result) {
    QrCodePath = NewPath;
    QrCodeFileHash = NewHash;
  }
  return result;
}

FString USingletonManager::GetLastCallType() {
  return LastCallType;
}

FString USingletonManager::GetStatusCodeMessageHeadline() {
  return StatusCodeMessageHeadline;
}

FString USingletonManager::GetStatusCodeMessageBody() {
  return StatusCodeMessageBody;
}

FString USingletonManager::GetStatusCodeMessageLicenseType() {
  return StatusCodeMessageLicenseType;
}

int USingletonManager::GetStatusCodeMessageLicenseDaysRemaining() {
  return StatusCodeMessageLicenseDaysRemaining;
}

FString USingletonManager::GetStatusSpatialAudioMode() {
    return StatusSpatialAudioMode;
}

FString USingletonManager::GetStatusProfileName() {
    return StatusProfileName;
}

FString USingletonManager::GetStatusImmerseStatus() {
    return StatusImmerseStatus;
}

FString USingletonManager::GetStatusUserState() {
    return StatusUserState;
}

FString USingletonManager::GetStatusCosmeticItemState()
{
    return StatusCosmeticItemState;
}

FString USingletonManager::GetStatusProductNameForServerAPI()
{
    return StatusProductNameForServerAPI;
}

FString USingletonManager::GetStatusPingForLicenseStatus()
{
    return StatusPingServerForLicenseStatus;
}

FString USingletonManager::GetVerifyPurchaseResponseAsString()
{
    return VerifyPurchaseNetworkCallResponse;
}

void USingletonManager::SetVerifyPurchaseResponseAsString(const FString& InString)
{
    VerifyPurchaseNetworkCallResponse = InString;
}

void UImmerseApiHelperBase::Initialize() {
  DBG_INFO("## UImmerseApiHelperBase::Initialize", 0);
  FString immerseApiLibraryPath = StaticInit.GetImmerseDllPath(); // FString(IMMERSEAPI_EXPECTED_PATH);
  FString dataStoragePath = TEXT("");
  // (DIFFERENCE)
  // bool initialized = EmbodyVRImmerse_WwiseUE::InitializeImmerse(immerseApiLibraryPath, dataStoragePath, ImmerseAsyncCallback);
  bool initialized = EmbodyVRImmerse_WwiseUE::InitializeImmerse(immerseApiLibraryPath, dataStoragePath, ImmerseAsyncCallback, nullptr);
  if (!initialized) {
    USingletonManager* Manager = USingletonManager::GetInstance();
    if (Manager) {
      IMMERSE_API_CALL_TYPE callType = IMMERSE_API_CALL_INITIALIZE;
      FString callTypeString = ConvertApiCallTypeToStatusString(callType);
      FString messageHeadline = "Initialization Failed.";
      FString messageBody = "Ensure ImmerseEngine library is correctly installed.";
      FString licenseType = "";
      FString spatialAudioMode = "";
      FString profileName = "";
      FString immerseStatus = "";
      FString userState = "";
      int licenseDaysRemaining = 0;
      Manager->SetStatusMessage(callTypeString, messageHeadline, messageBody,
        licenseType, licenseDaysRemaining, spatialAudioMode, profileName, immerseStatus, userState, "", "", "");
    }
  }
}

void UImmerseApiHelperBase::Terminate() {
  DBG_INFO("## UImmerseApiHelperBase::Terminate", 0);
  EmbodyVRImmerse_WwiseUE::Terminate();
}

void UImmerseApiHelperBase::SetUserID(FString inUserId, bool bIsUnderage) {
  DBG_INFO("## UImmerseApiHelperBase::SetUserID: %s", *inUserId);
  EmbodyVRImmerse_WwiseUE::SetUserID(inUserId, bIsUnderage);
}

void UImmerseApiHelperBase::ResetUser() {
  DBG_INFO("## UImmerseApiHelperBase::ResetUser", 0);
  EmbodyVRImmerse_WwiseUE::ResetUser();
}

void UImmerseApiHelperBase::CheckUserStatus() {
  DBG_INFO("## UImmerseApiHelperBase::CheckUserStatus", 0);
  EmbodyVRImmerse_WwiseUE::CheckUserStatus();
}

void UImmerseApiHelperBase::EnableImmerse(ESpatialAudioModeEnum mode) {
  DBG_INFO("## UImmerseApiHelperBase::EnableImmerse: %d", static_cast<int>(mode));
  EmbodyVRImmerse_WwiseUE::EnableImmerse(static_cast<SPATIAL_AUDIO_MODE>(mode));
}

void UImmerseApiHelperBase::InitializeCommerce() {
  DBG_INFO("## UImmerseApiHelperBase::InitializeCommerce", 0);
  // (DIFFERENCE)
  // EmbodyVRImmerse_WwiseUE::InitializeCommerce(0);
  EmbodyVRImmerse_WwiseUE::InitializeCommerce(IMMERSE_COMMERCE_STORE::IMMERSE_COMMERCE_STORE_EMBODY, "0");
}

void UImmerseApiHelperBase::LaunchInAppPurchase() {
  DBG_INFO("## UImmerseApiHelperBase::LaunchInAppPurchase", 0);
  EmbodyVRImmerse_WwiseUE::LaunchInAppPurchase();
}

void UImmerseApiHelperBase::UpdateQRImageFilePath(const FString &FilePath) {
  USingletonManager *Manager = USingletonManager::GetInstance();
  if (Manager) {
    Manager->SetQRImageFilePath(FilePath);
  }
}

void UImmerseApiHelperBase::GetVersionAlt(FString& pluginVersion, FString& GTEnabled)
{
    pluginVersion = IMMERSE_PLUGIN_VERSION;
    GTEnabled = IMMERSE_PLUGIN_GT_ENABLED;
}

void UImmerseApiHelperBase::UpdateStatusMessage(const FString &CallType,
                                                const FString &MessageHeadline,
                                                const FString &MessageBody,
                                                const FString &LicenseType,
                                                int LicenseDaysRemaining,
                                                const FString& SpatialAudioMode,
                                                const FString& ProfileName,
                                                const FString& ImmerseStatus,
                                                const FString& UserState,
                                                const FString& cosmeticItemState,
                                                const FString& pingServerForLicenseStatus,
                                                const FString& productNameForServerAPI)
{
  USingletonManager *Manager = USingletonManager::GetInstance();
  if (Manager) {
    Manager->SetStatusMessage(CallType, MessageHeadline, MessageBody,
                              LicenseType, LicenseDaysRemaining,
                              SpatialAudioMode, ProfileName, ImmerseStatus, UserState, cosmeticItemState, pingServerForLicenseStatus, productNameForServerAPI);
  }
}

void UImmerseApiHelperBase::EnableHPEQ(const FString& idAsString)
{
    EmbodyVRImmerse_WwiseUE::EnableHPEQ(idAsString);
}

void UImmerseApiHelperBase::GetHPEQHeadsetList(TArray<FString>& OutKeys, TArray<FString>& OutValues)
{
    SImmerseHeadsetModel* headsets = nullptr;
    size_t count = 0;
    TArray<FString> Keys, Values;

    EmbodyVRImmerse_WwiseUE::GetHeadsetList(const_cast<const SImmerseHeadsetModel**>(&headsets), &count);

    for (size_t i = 0; i < count; ++i)
    {
        // kind of disastrous, but the idea is to make it clear what
        // ids map to what headset names.
        FString Key = FString(std::to_string(static_cast<int>(headsets[i].mHeadsetId)).c_str());
        Keys.Add(Key);
        FString Value = Key + FString(": ") + FString(headsets[i].mHeadsetName);
        Values.Add(Value);
    }

    OutKeys = Keys;
    OutValues = Values;
}

/* (DIFFERENCE)
int UImmerseApiHelperBase::GetMaxHPEQEnumIndex()
{
    SImmerseHeadsetModel* headsets = nullptr;
    size_t count = 0;
    if (EmbodyVRImmerse_WwiseUE::GetHeadsetList(const_cast<const SImmerseHeadsetModel**>(&headsets), &count))
    {
        return count;
    }

    return 0;
}
*/

void UImmerseApiHelperBase::SetCosmeticItemState(bool unlocked)
{
    DBG_INFO("## UImmerseApiHelperBase::SetCosmeticItemState: %d", unlocked);
    EmbodyVRImmerse_WwiseUE::SetCosmeticItemState(unlocked);
}

bool UImmerseApiHelperBase::GetLatestQrCode(FString& output)
{
    USingletonManager* Manager = USingletonManager::GetInstance();
    if (Manager) {
        bool was_reported = Manager->LatestQrCodeUrlReported;
        if (!was_reported)
        {
            DBG_INFO("## UImmerseApiHelperBase::GetLatestQrCode getting reported %s", *Manager->LatestQrCodeUrl);
            Manager->LatestQrCodeUrlReported = true;
        }
        output = Manager->LatestQrCodeUrl;
        return !was_reported;
    }
    return false;
}

void UImmerseApiHelperBase::VerifyPurchase(const FString& ClientKey, const FString& ProductName,
                                           const FString& ProductVersion, const FString& OnboardUserId)
{
    // Create JSON body
    TSharedPtr<FJsonObject> RequestJson = MakeShareable(new FJsonObject());
    RequestJson->SetStringField(TEXT("client_key"), ClientKey);

    TSharedPtr<FJsonObject> ProductInfoJson = MakeShareable(new FJsonObject());
    ProductInfoJson->SetStringField(TEXT("product_name"), ProductName);

    if (!ProductVersion.IsEmpty())
    {
        ProductInfoJson->SetStringField(TEXT("product_version"), ProductVersion);
    }
    RequestJson->SetObjectField(TEXT("product_info"), ProductInfoJson);

    TSharedPtr<FJsonObject> UserInfoJson = MakeShareable(new FJsonObject());
    UserInfoJson->SetStringField(TEXT("onboard_user_id"), OnboardUserId);
    RequestJson->SetObjectField(TEXT("user_info"), UserInfoJson);

    FString RequestBody;
    TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&RequestBody);
    FJsonSerializer::Serialize(RequestJson.ToSharedRef(), Writer);

    UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, TEXT("VerifyPurchase JSON Body: %s"), *RequestBody);

    // Create the HTTP request
    FHttpRequestRef HttpRequest = FHttpModule::Get().CreateRequest();
    HttpRequest->SetURL(TEXT("https://securedapis-rare.embodyvr.io/v1.0/purchase-verification"));
    HttpRequest->SetVerb(TEXT("POST"));
    HttpRequest->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
    HttpRequest->SetContentAsString(RequestBody);

    HttpRequest->OnProcessRequestComplete().BindLambda([=](FHttpRequestPtr Request, FHttpResponsePtr Response, bool bConnectedSuccessfully)
        {
            if (!bConnectedSuccessfully || !Response.IsValid())
            {
                UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Error, TEXT("VerifyPurchase Request failed"));
                return;
            }

            const int32 ResponseCode = Response->GetResponseCode();
            const FString ResponseContent = Response->GetContentAsString();

            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, TEXT("VerifyPurchase HTTP Code: %d"), ResponseCode);
            UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, TEXT("VerifyPurchase Response: %s"), *ResponseContent);

            // Handle response
            TSharedPtr<FJsonObject> ResponseJson;
            TSharedRef<TJsonReader<>> JsonReader  = TJsonReaderFactory<>::Create(ResponseContent);
            if (FJsonSerializer::Deserialize(JsonReader, ResponseJson) && ResponseJson.IsValid())
            {
                int32 StatusCode = ResponseJson->GetIntegerField(TEXT("status_code"));
                int32 ReturnCode = ResponseJson->GetIntegerField(TEXT("return_code"));
                FString Message =  ResponseJson->GetStringField(TEXT("message"));

                UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, 
                       TEXT("VerifyPurchase status_code=%d, return_code=%d, message=%s"),
                       StatusCode, ReturnCode, *Message);

                FString CombinedResponseIntoString = FString::Printf(TEXT("Status: %d | Return: %d | Message: %s"),
                                                                     StatusCode, ReturnCode, *Message);

                USingletonManager::GetInstance()->SetVerifyPurchaseResponseAsString(CombinedResponseIntoString);
            }
            else
            {
                UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Error, TEXT("Failed to parse response JSON"));
            }
        }
    );

    HttpRequest->ProcessRequest();

    return;
}



#pragma optimize("", on)
