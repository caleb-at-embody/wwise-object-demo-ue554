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

#include "ImmerseTypesReflection_generated.h"
#include "UImmerseTestUtilities.generated.h"

////////////////////////////////////////////////////////////////
void ImmerseAsyncCallback(const SImmerseApiStatus* inDataStatus, void* inUserData);

// (DIFFERENCE)
// void EhmUIPortalCallback(const SEhmUiParameters* InUiParams);

////////////////////////////////////////////////////////////////
USTRUCT(BlueprintType)
struct FStatusMessageContents
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FStatusMessageContents")
    FString LastCallType;

    /*
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FStatusMessageContents")
    FString MessageHeadline;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FStatusMessageContents")
    FString MessageBody;
    */

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FStatusMessageContents")
    FString StatusCode;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FStatusMessageContents")
    FString MessageLicenseType;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FStatusMessageContents")
    FString LicenseDaysRemaining;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FStatusMessageContents")
    FString SpatialAudioMode;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FStatusMessageContents")
    FString ImmerseStatus;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FStatusMessageContents")
    bool isPurchasedUser = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FStatusMessageContents")
    FString ProfileName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FStatusMessageContents")
    FString UserState;

    // Cosmetic flow implementation
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FStatusMessageContents")
    FString CosmeticItemState;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FStatusMessageContents")
    FString PingServerForLicenseStatus;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FStatusMessageContents")
    FString ProductNameForServerAPI;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "FStatusMessageContents")
    FString VerifyPurchaseNetworkCallResponse;
};

////////////////////////////////////////////////////////////////
UCLASS()
class UImmerseTestUtilities : public UObject
{
    GENERATED_BODY()

private:
    static UImmerseTestUtilities *SingletonInstance;
    static FStatusMessageContents LastCallbackMessageContents;
    static FString QRImagePath; // Image file containing the QR image
    static FString LatestQrCodeUrl; // URL embedded in the QR image
    static FString UtilizedStore; // Store name as string used to initialize commerce
    static bool LatestQrCodeUrlWasReported; // true = An update has been successfully reported to the test app
    static bool QrCodeDrawingEnabled;

public:
    UFUNCTION(BlueprintCallable, Category = "ImmerseTestUtilities")

    static UImmerseTestUtilities *GetInstance();
    static void DestroyInstance();

    void SetStatusMessage(const FStatusMessageContents& recent_callback_message);
    void SetQRImageFilePath(const FString &FilePath);
    void SetQRCodeUrl(const FString& qrCodeUrl);

    void EnableQrCodeDrawing();
    bool IsQrCodeDrawingEnabled();

    UFUNCTION(BlueprintPure, Category = "ImmerseTestUtilities")
    const FStatusMessageContents& GetLastCallbackMessageContents() const;

    UFUNCTION(BlueprintCallable, Category = "ImmerseTestUtilities")
    static void GetVersionAlt(FString& clientName, FString& pluginVersion, FString& GTEnabled);

    UFUNCTION(BlueprintCallable, Category = "ImmerseTestUtilities")
    static void GetStoreInfo(FString& ImmerseStoreSonyStoreId, FString& ImmerseStoreSonyEntitlementLabel, FString& ImmerseStoreMicrosoftStoreId);

    UFUNCTION(BlueprintCallable, Category = "ImmerseTestUtilities")
    static void StoreVerifyPurchaseResponseAsString(const FString& InString);

    UFUNCTION(BlueprintCallable, Category = "ImmerseTestUtilities")
    static void StoreUtilizedStore(int mStore);

    UFUNCTION(BlueprintCallable, Category = "ImmerseTestUtilities")
    FString GetUtilizedStore();

    UFUNCTION(BlueprintCallable, Category = "ImmerseTestUtilities")
    FString GetVerifyPurchaseResponseAsString();

    UFUNCTION(BlueprintCallable, Category = "ImmerseTestUtilities")
    bool ProcessQRImageUpdate(FString& QrCodePath, FString& QrCodeFileHash, const FString& NewPath, const FString& NewHash);

    // Return true if the app hasn't processed the latest QR code yet
    UFUNCTION(BlueprintCallable, Category = "ImmerseTestUtilities")
    static bool GetLatestOnboardingUrl(FString& output);

    UFUNCTION(BlueprintCallable, Category = "ImmerseTestUtilities")
    FString GetQRFilePath(FString& OutHash);

    // Demonstrates an HTTP request to Embody's server for purchase verification (see "Cosmetic item purchase flow" doc)
    UFUNCTION(BlueprintCallable, Category = "ImmerseTestUtilities")
    static void VerifyPurchase(const FString& ClientKey, const FString& ProductName, const FString& ProductVersion, const FString& OnboardUserId);

    ////////////////////////////////
    // UI Portal Interface

    /*
    void ReflectPortalData(const SEhmUiParameters *InDataRaw);

    FCriticalSection* GetCriticalSection();

    const SINGLE_FIELD& GetReflectedRawUiData() const
    { 
        return ReflectedPortalData; 
    };

    SINGLE_FIELD ReflectedPortalData;
    mutable FCriticalSection Mutex;
    */
};

////////////////////////////////////////////////////////////////
