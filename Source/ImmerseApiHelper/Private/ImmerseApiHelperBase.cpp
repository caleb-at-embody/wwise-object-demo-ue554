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

#include "UImmerseTestUtilities.h"
#include "ImmerseTypesReflection_generated.h"

#include "Wwise/API/WwiseSoundEngineAPI.h"
// (DIFFERENCE)
// #include "Wwise/WwiseSoundEngine_2022_1.h"
#include "Wwise/WwiseSoundEngine_2023_1.h"
#include "Wwise/EmbodyVRImmerse_WwiseUE.h"
#include <string>

#pragma optimize("", off)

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
// ImmerseInterfaceAsync.h
////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////
void UImmerseApiHelperBase::Initialize() {
  DBG_INFO("## UImmerseApiHelperBase::Initialize", 0);
  FString immerseApiLibraryPath = StaticInit.GetImmerseDllPath(); // FString(IMMERSEAPI_EXPECTED_PATH);
  FString dataStoragePath = TEXT("");
  // (DIFFERENCE)
  // bool initialized = EmbodyVRImmerse_WwiseUE::InitializeImmerse(immerseApiLibraryPath, dataStoragePath, ImmerseAsyncCallback, EhmUIPortalCallback);
  bool initialized = EmbodyVRImmerse_WwiseUE::InitializeImmerse(immerseApiLibraryPath, dataStoragePath, ImmerseAsyncCallback, nullptr);
  if (!initialized) {
    UImmerseTestUtilities* Manager = UImmerseTestUtilities::GetInstance();
    if (Manager) {
      FStatusMessageContents reported_callback_message;
      reported_callback_message.LastCallType = to_string(IMMERSE_API_CALL_INITIALIZE);
      reported_callback_message.MessageHeadline = "Initialization Failed";
      reported_callback_message.MessageBody = "Ensure ImmerseEngine library is correctly installed";
      Manager->SetStatusMessage(reported_callback_message);
    }
  }
}

////////////////////////////////////////////////////////////////
void UImmerseApiHelperBase::Terminate() {
  DBG_INFO("## UImmerseApiHelperBase::Terminate", 0);
  EmbodyVRImmerse_WwiseUE::Terminate();
}

////////////////////////////////////////////////////////////////
void UImmerseApiHelperBase::SetUserID(FString inUserId, bool isUnderage) {
  DBG_INFO("## UImmerseApiHelperBase::SetUserID: %s", *inUserId);
  EmbodyVRImmerse_WwiseUE::SetUserID(inUserId, isUnderage);
}

////////////////////////////////////////////////////////////////
void UImmerseApiHelperBase::ResetUser() {
  DBG_INFO("## UImmerseApiHelperBase::ResetUser", 0);
  EmbodyVRImmerse_WwiseUE::ResetUser();
}

////////////////////////////////////////////////////////////////
void UImmerseApiHelperBase::EnableImmerse(ESpatialAudioModeEnum mode) {
  DBG_INFO("## UImmerseApiHelperBase::EnableImmerse: %d", static_cast<int>(mode));
  EmbodyVRImmerse_WwiseUE::EnableImmerse(static_cast<SPATIAL_AUDIO_MODE>(mode));
}

////////////////////////////////////////////////////////////////
void UImmerseApiHelperBase::InitializeCommerce(int mStore, const FString& sonyUserIdAsString)
{
  DBG_INFO("## UImmerseApiHelperBase::InitializeCommerce", 0);
  EmbodyVRImmerse_WwiseUE::InitializeCommerce(static_cast<IMMERSE_COMMERCE_STORE>(mStore), sonyUserIdAsString);
}

////////////////////////////////////////////////////////////////
void UImmerseApiHelperBase::LaunchInAppPurchase() {
  DBG_INFO("## UImmerseApiHelperBase::LaunchInAppPurchase", 0);
  EmbodyVRImmerse_WwiseUE::LaunchInAppPurchase();
}

////////////////////////////////////////////////////////////////
void UImmerseApiHelperBase::CheckUserStatus() {
  DBG_INFO("## UImmerseApiHelperBase::CheckUserStatus", 0);
  EmbodyVRImmerse_WwiseUE::CheckUserStatus();
}

////////////////////////////////////////////////////////////////
void UImmerseApiHelperBase::EnableHPEQ(const FString &idAsString)
{
    DBG_INFO("## UImmerseApiHelperBase::EnableHPEQ %s", TCHAR_TO_ANSI(*idAsString));
    EmbodyVRImmerse_WwiseUE::EnableHPEQ(idAsString);
}

////////////////////////////////////////////////////////////////
void UImmerseApiHelperBase::SetCosmeticItemState(bool unlocked)
{
    DBG_INFO("## UImmerseApiHelperBase::SetCosmeticItemState: %d", unlocked);
    EmbodyVRImmerse_WwiseUE::SetCosmeticItemState(unlocked);
}

////////////////////////////////////////////////////////////////
// ImmerseUIInterface.h
////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////
void UImmerseApiHelperBase::OnPurchaseRequested()
{
    DBG_INFO("## UImmerseApiHelperBase::OnPurchaseRequested", 0);
    EmbodyVRImmerse_WwiseUE::OnPurchaseRequested();
}

////////////////////////////////////////////////////////////////
void UImmerseApiHelperBase::OnHeadsetIdRequested(const FString& headsetIdAsString)
{
    DBG_INFO("## UImmerseApiHelperBase::OnHeadsetIdRequested", 0);
    EmbodyVRImmerse_WwiseUE::OnHeadsetIdRequested(headsetIdAsString);
}

////////////////////////////////////////////////////////////////
void UImmerseApiHelperBase::OnEhmToggleRequested(const FString& inSpatialAudioModeAsString)
{
    DBG_INFO("## UImmerseApiHelperBase::OnEhmToggleRequested", 0);
    SPATIAL_AUDIO_MODE spatial_audio_mode;
    to_SPATIAL_AUDIO_MODE(TCHAR_TO_ANSI(*inSpatialAudioModeAsString), spatial_audio_mode);
    EmbodyVRImmerse_WwiseUE::OnEhmToggleRequested(spatial_audio_mode);
}

////////////////////////////////////////////////////////////////
void UImmerseApiHelperBase::SetLocalizationDataSource(const FString& inImmersePath)
{
    DBG_INFO("## UImmerseApiHelperBase::SetLocalizationDataSource", 0);
    EmbodyVRImmerse_WwiseUE::SetLocalizationDataSource(inImmersePath);
}

////////////////////////////////////////////////////////////////
void UImmerseApiHelperBase::ToggleUserImagePolling(bool inEnable)
{
    DBG_INFO("## UImmerseApiHelperBase::ToggleUserImagePolling", 0);
    EmbodyVRImmerse_WwiseUE::ToggleUserImagePolling(inEnable);
}

#pragma optimize("", on)
