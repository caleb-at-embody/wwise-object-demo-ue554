/*
  ==============================================================================

   Copyright (c) 2024, 2025 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

#include "UImmerseTestUtilities.h"
#include "ImmerseApiHelperBase.h"
#include <string>
#include <cassert>

#include <AK/Plugin/ImmerseAsyncTypes.h>
#include <AK/Plugin/ImmerseInterfaceAsync.h>

#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Blueprint/UserWidget.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/Font.h"

#include "Wwise/API/WwiseSoundEngineAPI.h"
// (DIFFERENCE)
// #include "Wwise/WwiseSoundEngine_2022_1.h"
#include "Wwise/WwiseSoundEngine_2023_1.h"
#include "Wwise/EmbodyVRImmerse_WwiseUE.h"
#include "ImmerseTypesReflection_generated.h"

// Version number and Microsoft store IDs are defined here:
#include "../../../immerse_plugin_version.inc"

////////////////////////////////////////////////////////////////
DECLARE_LOG_CATEGORY_EXTERN(____LOG_IMMERSE_INTEGRATION_HELPER____, Log, All);

////////////////////////////////////////////////////////////////
UImmerseTestUtilities   *UImmerseTestUtilities::SingletonInstance = nullptr;
FString                 UImmerseTestUtilities::QRImagePath;
FString                 UImmerseTestUtilities::LatestQrCodeUrl;
FString                 UImmerseTestUtilities::UtilizedStore;
FStatusMessageContents  UImmerseTestUtilities::LastCallbackMessageContents;
bool                    UImmerseTestUtilities::LatestQrCodeUrlWasReported = false;
bool                    UImmerseTestUtilities::QrCodeDrawingEnabled = false;

////////////////////////////////////////////////////////////////
UImmerseTestUtilities *UImmerseTestUtilities::GetInstance()
{
  if (!SingletonInstance)
  {
    SingletonInstance = NewObject<UImmerseTestUtilities>((UObject *)GetTransientPackage(), UImmerseTestUtilities::StaticClass());
    // Prevents garbage collection
    SingletonInstance->AddToRoot();
  }
  return SingletonInstance;
}

////////////////////////////////////////////////////////////////
FCriticalSection* UImmerseTestUtilities::GetCriticalSection()
{
    if (IsEngineExitRequested())
    {
        return nullptr;
    }
    return &Mutex;
}

////////////////////////////////////////////////////////////////
void UImmerseTestUtilities::DestroyInstance()
{
  if (SingletonInstance)
  {
    SingletonInstance->RemoveFromRoot();
    SingletonInstance = nullptr;
  }
}

////////////////////////////////////////////////////////////////
void UImmerseTestUtilities::SetQRImageFilePath(const FString &FilePath)
{
  QRImagePath = FilePath;
}

////////////////////////////////////////////////////////////////
void UImmerseTestUtilities::SetQRCodeUrl(const FString& qrCodeUrl)
{
    if (qrCodeUrl.Len() > 0)
    {
        LatestQrCodeUrlWasReported = false;
        LatestQrCodeUrl = qrCodeUrl;
    }
}

////////////////////////////////////////////////////////////////
void UImmerseTestUtilities::SetStatusMessage(const FStatusMessageContents& recent_callback_message)
{
    LastCallbackMessageContents = recent_callback_message;
}

////////////////////////////////////////////////////////////////
FString UImmerseTestUtilities::GetQRFilePath(FString& OutHash)
{
  FString FilePath = QRImagePath;
  if (FPaths::FileExists(FilePath))
  {
    FMD5Hash FileHash = FMD5Hash::HashFile(*FilePath);
    if (FileHash.IsValid())
    {
      OutHash = LexToString(FileHash);
    }
    else
    {
      OutHash = FString::Printf(TEXT("Failed to compute hash for file: %s"), *FilePath);
    }
  }
  else 
  {
    OutHash = FString::Printf(TEXT("File does not exist: %s"), *FilePath);
  }
  return FilePath;
}

////////////////////////////////////////////////////////////////
bool UImmerseTestUtilities::ProcessQRImageUpdate(FString& QrCodePath, FString& QrCodeFileHash, const FString& NewPath, const FString& NewHash)
{
  bool result = false;
  if (NewPath.IsEmpty() || NewHash.IsEmpty() || !UImmerseTestUtilities::GetInstance()->IsQrCodeDrawingEnabled())
  {
    return result;
  }
  result = QrCodePath != NewPath || QrCodeFileHash != NewHash;
  if (result)
  {
    QrCodePath = NewPath;
    QrCodeFileHash = NewHash;
  }
  return result;
}

////////////////////////////////////////////////////////////////
const FStatusMessageContents& UImmerseTestUtilities::GetLastCallbackMessageContents() const
{
    return LastCallbackMessageContents;
}

////////////////////////////////////////////////////////////////
void UImmerseTestUtilities::StoreVerifyPurchaseResponseAsString(const FString& InString)
{
    LastCallbackMessageContents.VerifyPurchaseNetworkCallResponse = InString;
}

////////////////////////////////////////////////////////////////
FString UImmerseTestUtilities::GetVerifyPurchaseResponseAsString()
{
    return LastCallbackMessageContents.VerifyPurchaseNetworkCallResponse;
}

////////////////////////////////////////////////////////////////
void UImmerseTestUtilities::VerifyPurchase(const FString& ClientKey, const FString& ProductName,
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
    HttpRequest->SetURL(TEXT("https://cosmetics.embodyvr.io/v1.0/purchase-verification"));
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
            TSharedRef<TJsonReader<>> JsonReader = TJsonReaderFactory<>::Create(ResponseContent);
            if (FJsonSerializer::Deserialize(JsonReader, ResponseJson) && ResponseJson.IsValid())
            {
                int32 StatusCode = ResponseJson->GetIntegerField(TEXT("status_code"));
                int32 ReturnCode = ResponseJson->GetIntegerField(TEXT("return_code"));
                FString Message = ResponseJson->GetStringField(TEXT("message"));

                UE_LOG(____LOG_IMMERSE_INTEGRATION_HELPER____, Log,
                    TEXT("VerifyPurchase status_code=%d, return_code=%d, message=%s"),
                    StatusCode, ReturnCode, *Message);

                FString CombinedResponseIntoString = FString::Printf(TEXT("Status: %d | Return: %d | Message: %s"),
                    StatusCode, ReturnCode, *Message);

                UImmerseTestUtilities::GetInstance()->StoreVerifyPurchaseResponseAsString(CombinedResponseIntoString);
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

////////////////////////////////////////////////////////////////
void UImmerseTestUtilities::GetVersionAlt(FString& clientName, FString& pluginVersion, FString& GTEnabled)
{
    clientName = IMMERSE_PLUGIN_CLIENT;
    pluginVersion = IMMERSE_PLUGIN_VERSION;
    GTEnabled = IMMERSE_PLUGIN_GT_ENABLED;
}

////////////////////////////////////////////////////////////////
void UImmerseTestUtilities::GetStoreInfo(FString& ImmerseStoreSonyStoreId, FString& ImmerseStoreSonyEntitlementLabel, FString& ImmerseStoreMicrosoftStoreIdD)
{
    ImmerseStoreSonyStoreId = IMMERSE_STORE_SONY_STORE_ID;
    ImmerseStoreSonyEntitlementLabel = IMMERSE_STORE_SONY_ENTITLEMENT_LABEL;
    ImmerseStoreMicrosoftStoreIdD = IMMERSE_STORE_MICROSOFT_STORE_ID;
}

////////////////////////////////////////////////////////////////
bool UImmerseTestUtilities::GetLatestOnboardingUrl(FString& output)
{
    bool was_reported = LatestQrCodeUrlWasReported;
    if (!was_reported)
    {
        DBG_INFO("## UImmerseApiHelperBase::GetLatestQrCode getting reported %s", *LatestQrCodeUrl);
        LatestQrCodeUrlWasReported = true;
    }
    output = LatestQrCodeUrl;
    return !was_reported;
}

////////////////////////////////////////////////////////////////
void UImmerseTestUtilities::EnableQrCodeDrawing()
{
    QrCodeDrawingEnabled = true;
}

////////////////////////////////////////////////////////////////
bool UImmerseTestUtilities::IsQrCodeDrawingEnabled()
{
    return QrCodeDrawingEnabled;
}

////////////////////////////////////////////////////////////////
void UImmerseTestUtilities::StoreUtilizedStore(int mStore)
{
    UtilizedStore = to_string(static_cast<IMMERSE_COMMERCE_STORE>(mStore));
}

////////////////////////////////////////////////////////////////
FString UImmerseTestUtilities::GetUtilizedStore()
{
    return UtilizedStore;
}

////////////////////////////////////////////////////////////////
void UImmerseTestUtilities::ReflectPortalData(const SEhmUiParameters* InDataRaw)
{
    /* (DIFFERENCE)
    ReflectedPortalData = reflect_SEhmUiParameters(InDataRaw);
    */
}
