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

// +embody_internal
#include <AK/Plugin/ImmerseAsyncTypes.h>
#include "HttpModule.h"
#include "Interfaces/IHttpRequest.h"
#include "Interfaces/IHttpResponse.h"
#include "Json.h"
#include "JsonUtilities.h"
// -embody_internal

#include "ImmerseApiHelperBase.generated.h"

UENUM(BlueprintType)
// Kept in sync with ImmerseAsyncTypes.h
enum class ESpatialAudioModeEnum : uint8
{
    IMMERSE_PERSONALIZED  = SPATIAL_AUDIO_MODE::IMMERSE_PERSONALIZED     UMETA(DisplayName = "Personalized"),
    // IMMERSE_UNIVERSAL     = SPATIAL_AUDIO_MODE::IMMERSE_UNIVERSAL        UMETA(DisplayName = "Universal"),
    IMMERSE_STEREODOWNMIX = SPATIAL_AUDIO_MODE::IMMERSE_STEREODOWNMIX    UMETA(DisplayName = "Stereo Downmix")
};

UCLASS()
class USingletonManager : public UObject {
  GENERATED_BODY()

public:
  UFUNCTION(BlueprintCallable, Category = "Singleton")
  static USingletonManager *GetInstance();
  static void DestroyInstance();
  void SetQRImageFilePath(const FString &FilePath);
  void SetQRCodeUrl(const FString& qrCodeUrl);
  void SetStatusMessage(const FString &CallType, const FString &MessageHeadline,
                        const FString &MessageBody, const FString &LicenseType,
                        int LicenseDaysRemaining, const FString &SpatialAudioMode, const FString &ProfileName, const FString &ImmerseStatus, const FString &UserState,
                        const FString& cosmeticItemState,
                        const FString& pingServerForLicenseStatus,
                        const FString& productNameForServerAPI);

  UFUNCTION(BlueprintCallable, Category = "Singleton")
  FString GetQRFilePath(FString& OutHash);

  UFUNCTION(BlueprintCallable, Category = "Singleton")
  bool ProcessQRImageUpdate(FString& QrCodePath, FString& QrCodeFileHash, const FString& NewPath, const FString& NewHash);

  UFUNCTION(BlueprintCallable, Category = "Singleton")
  FString GetLastCallType();

  UFUNCTION(BlueprintCallable, Category = "Singleton")
  FString GetStatusCodeMessageHeadline();

  UFUNCTION(BlueprintCallable, Category = "Singleton")
  FString GetStatusCodeMessageBody();

  UFUNCTION(BlueprintCallable, Category = "Singleton")
  FString GetStatusCodeMessageLicenseType();

  UFUNCTION(BlueprintCallable, Category = "Singleton")
  int GetStatusCodeMessageLicenseDaysRemaining();

  UFUNCTION(BlueprintCallable, Category = "Singleton")
  FString GetStatusSpatialAudioMode();

  UFUNCTION(BlueprintCallable, Category = "Singleton")
  FString GetStatusProfileName();

  UFUNCTION(BlueprintCallable, Category = "Singleton")
  static void SetVerifyPurchaseResponseAsString(const FString& InString);

  UFUNCTION(BlueprintCallable, Category = "Singleton")
  FString GetStatusImmerseStatus();

  UFUNCTION(BlueprintCallable, Category = "Singleton")
  FString GetStatusUserState();

  UFUNCTION(BlueprintCallable, Category = "Singleton")
  FString GetVerifyPurchaseResponseAsString();

  UFUNCTION(BlueprintCallable, Category = "Singleton")
  FString GetStatusCosmeticItemState();

  UFUNCTION(BlueprintCallable, Category = "Singleton")
  FString GetStatusPingForLicenseStatus();

  UFUNCTION(BlueprintCallable, Category = "Singleton")
  FString GetStatusProductNameForServerAPI();


private:
  static USingletonManager *SingletonInstance;
  static FString QRImagePath;
  static FString LastCallType;
  static FString StatusCodeMessageHeadline;
  static FString StatusCodeMessageBody;
  static FString StatusCodeMessageLicenseType;
  static FString StatusSpatialAudioMode;
  static FString StatusProfileName;
  static FString StatusImmerseStatus;
  static FString StatusUserState;
  static FString StatusCosmeticItemState;
  static FString StatusPingServerForLicenseStatus;
  static FString StatusProductNameForServerAPI;
  static int StatusCodeMessageLicenseDaysRemaining;
  static FString VerifyPurchaseNetworkCallResponse;
public:
  bool AllowDrawingQRCodeImage{false};
  static FString LatestQrCodeUrl;
  static bool LatestQrCodeUrlReported;
};
/**
 *
 */
UCLASS()
class IMMERSEAPIHELPER_API UImmerseApiHelperBase
    : public UBlueprintFunctionLibrary {
  GENERATED_BODY()

  UFUNCTION(BlueprintCallable, Category = "Immerse")
  static void Initialize();

  UFUNCTION(BlueprintCallable, Category = "Immerse")
  static void Terminate();

  UFUNCTION(BlueprintCallable, Category = "Immerse")
  static void SetUserID(FString inUserId);

  UFUNCTION(BlueprintCallable, Category = "Immerse")
  static void ResetUser();

  UFUNCTION(BlueprintCallable, Category = "Immerse")
  static void CheckUserStatus();

  UFUNCTION(BlueprintCallable, Category = "Immerse")
  static void EnableImmerse(ESpatialAudioModeEnum mode);

  UFUNCTION(BlueprintCallable, Category = "Immerse")
  static void InitializeCommerce();

  UFUNCTION(BlueprintCallable, Category = "Immerse")
  static void LaunchInAppPurchase();

  UFUNCTION(BlueprintCallable, Category = "Immerse")
  static void GetVersionAlt(FString& pluginVersion, FString& GTEnabled);

  UFUNCTION(BlueprintCallable, Category = "Immerse")
  static void GetStoreInfo(FString& outStoreName, FString& outStoreID);

  UFUNCTION(BlueprintCallable, Category = "Immerse")
  static void EnableHPEQ(const FString& idAsString);

  UFUNCTION(BlueprintCallable, Category = "Immerse")
  static void GetHPEQHeadsetList(TArray<FString>& OutKeys, TArray<FString>& OutValues);

  UFUNCTION(BlueprintCallable, Category = "Immerse")
  static int GetMaxHPEQEnumIndex();

  UFUNCTION(BlueprintCallable, Category = "Immerse")
  static void SetCosmeticItemState(bool unlocked);

  // Demonstrates an HTTP request to Embody's server for purchase verification (see "Cosmetic item purchase flow" doc)
  UFUNCTION(BlueprintCallable, Category = "Immerse")
  static void VerifyPurchase(const FString& ClientKey, const FString& ProductName,
                             const FString& ProductVersion, const FString& OnboardUserId);

  UFUNCTION(BlueprintCallable, Category = "Immerse")
  static bool GetLatestQrCode(FString& output);

public:
  static void UpdateQRImageFilePath(const FString &FilePath);
  static void UpdateStatusMessage(const FString &CallType,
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
                                  const FString& productNameForServerAPI);
};
