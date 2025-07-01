/*
  ==============================================================================

   Copyright (c) 2024, 2025 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

#pragma once

#include "CoreMinimal.h"
#include "ImmerseApiHelperModule.h"
#include "Kismet/BlueprintFunctionLibrary.h"

#include "Engine/Engine.h"
#include "UObject/NoExportTypes.h"
#include "Components/ComboBoxString.h"

#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "Json.h"
#include "JsonUtilities.h"

#include <AK/Plugin/ImmerseAsyncTypes.h>
#include <AK/Plugin/ImmerseUITypes.h>

#include "ImmerseApiHelperBase.generated.h"

////////////////////////////////////////////////////////////////
DECLARE_LOG_CATEGORY_EXTERN(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, All);

////////////////////////////////////////////////////////////////
UENUM(BlueprintType)
// Kept in sync with ImmerseAsyncTypes.h
enum class ESpatialAudioModeEnum : uint8
{
    IMMERSE_PERSONALIZED  = SPATIAL_AUDIO_MODE::IMMERSE_PERSONALIZED     UMETA(DisplayName = "Personalized"),
    // (DIFFERENCE)
    // IMMERSE_UNIVERSAL     = SPATIAL_AUDIO_MODE::IMMERSE_UNIVERSAL        UMETA(DisplayName = "Universal"),
    IMMERSE_STEREODOWNMIX = SPATIAL_AUDIO_MODE::IMMERSE_STEREODOWNMIX    UMETA(DisplayName = "Stereo Downmix")
};

////////////////////////////////////////////////////////////////
UCLASS()
class IMMERSEAPIHELPER_API UImmerseApiHelperBase : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:

    // ImmerseInterfaceAsync.h

    UFUNCTION(BlueprintCallable, Category = "ImmerseInterfaceAsync")
    static void Initialize();

    UFUNCTION(BlueprintCallable, Category = "ImmerseInterfaceAsync")
    static void Terminate();

    UFUNCTION(BlueprintCallable, Category = "ImmerseInterfaceAsync")
    static void SetUserID(FString inUserId, bool isUnderage);

    UFUNCTION(BlueprintCallable, Category = "ImmerseInterfaceAsync")
    static void ResetUser();

    UFUNCTION(BlueprintCallable, Category = "ImmerseInterfaceAsync")
    static void CheckUserStatus();

    UFUNCTION(BlueprintCallable, Category = "ImmerseInterfaceAsync")
    static void EnableImmerse(ESpatialAudioModeEnum mode);

    UFUNCTION(BlueprintCallable, Category = "ImmerseInterfaceAsync")
    static void InitializeCommerce(int mStore, const FString& sonyUserIdAsString);

    UFUNCTION(BlueprintCallable, Category = "ImmerseInterfaceAsync")
    static void LaunchInAppPurchase();

    UFUNCTION(BlueprintCallable, Category = "ImmerseInterfaceAsync")
    static void EnableHPEQ(const FString& idAsString);

    UFUNCTION(BlueprintCallable, Category = "ImmerseInterfaceAsync")
    static void SetCosmeticItemState(bool unlocked);

    // ImmerseUIInterface.h

    UFUNCTION(BlueprintCallable, Category = "ImmerseUIInterface")
    static void OnPurchaseRequested();

    UFUNCTION(BlueprintCallable, Category = "ImmerseUIInterface")
    static void OnHeadsetIdRequested(const FString& headsetIdAsString);

    UFUNCTION(BlueprintCallable, Category = "ImmerseUIInterface")
    static void OnEhmToggleRequested(const FString& inSpatialAudioModeAsString);

    UFUNCTION(BlueprintCallable, Category = "ImmerseUIInterface")
    static void SetLocalizationDataSource(const FString& inImmersePath);

    UFUNCTION(BlueprintCallable, Category = "ImmerseUIInterface")
    static void ToggleUserImagePolling(bool inEnable);
};
