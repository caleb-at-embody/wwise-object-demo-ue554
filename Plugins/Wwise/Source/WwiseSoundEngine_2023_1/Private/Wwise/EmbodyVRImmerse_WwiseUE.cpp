/*
  ==============================================================================

   Copyright (c) 2024, 2025 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

#include "../Public/Wwise/EmbodyVRImmerse_WwiseUE.h"
#include "CoreMinimal.h"
#include <string>

// (DIFFERENCE)
// #include <AK/Plugin/ImmerseAudioRendererFXFactory.h>
#include <AK/Plugin/ImmerseObjectRendererFXFactory.h>
#include "c:\repos\ImmerseDemo_UE554\Source\ImmerseApiHelper\Public\ImmerseTypesReflection_generated.h"

#ifdef _WIN32
#include <cstring>
#include <Windows.h>
#define VSLog(msg) OutputDebugStringA(msg)
#else
#define VSLog(msg)
#endif

#include "../../../../../../immerse_plugin_version.inc"

#define IMMERSE_INFO(x, ...)

DECLARE_LOG_CATEGORY_EXTERN(____LOG_IMMERSE_INTEGRATION____, Log, All);
DEFINE_LOG_CATEGORY(____LOG_IMMERSE_INTEGRATION____);

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
wchar_t EmbodyVRImmerse_WwiseUE::msImmerseEnginePath[EmbodyVRImmerse_WwiseUE::msImmerseEnginePathMax] = L"";

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
uint64_t EmbodyVRImmerse_WwiseUE::ParseFStringAsDecadicInteger(const FString& input)
{
	std::string idString(TCHAR_TO_ANSI(*input));
	char* endPtr = nullptr;
	uint64_t parsedValue = strtoull(idString.c_str(), &endPtr, 10);
	return parsedValue;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool EmbodyVRImmerse_WwiseUE::EnableImmerse(SPATIAL_AUDIO_MODE mode)
{
	IMMERSE_RESULT immerseResult = Immerse_EnableImmerse(mode);
	if (immerseResult != IMMERSE_SUCCESS) {
		return false;
	}
	return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
ImmersePath localizationDataSource_sz[4096];
char inPath_sz[4096];
char immerseDllPath_sz[4096];

// (DIFFERENCE)
#ifdef _WIN32
extern "C" bool SetImmerseEnginePath(const wchar_t* inPath);
#else
extern "C" bool SetImmerseEnginePath(const char* inPath);
#endif

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool EmbodyVRImmerse_WwiseUE::SetImmerseEnginePath(const FString& inPath) {
	if (!inPath.IsEmpty()) {
		size_t length = inPath.Len();
		if (length >= msImmerseEnginePathMax) {
			length = msImmerseEnginePathMax - 1;
		}
		std::wmemcpy(msImmerseEnginePath, *inPath, length);
		msImmerseEnginePath[length] = L'\0';

#ifdef _WIN32
		::SetImmerseEnginePath(*inPath);
#else
		strcpy(inPath_sz, TCHAR_TO_ANSI(*inPath));
		::SetImmerseEnginePath(inPath_sz);
#endif

		return true;
	}
	return false;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool EmbodyVRImmerse_WwiseUE::InitializeImmerse(const FString& immerseApiLibraryPath, const FString& dataStoragePath, void (*ImmerseAsyncCallback)(const SImmerseApiStatus*, void*), void (*UICallback)(const SEhmUiParameters*))
{
	////////
	// Low-level Functions Callback

	IMMERSE_RESULT immerseResult = Immerse_SetStatusCallback(ImmerseAsyncCallback, nullptr);
	if (immerseResult != IMMERSE_SUCCESS) {
		UE_LOG(____LOG_IMMERSE_INTEGRATION____, Log, TEXT("Immerse_SetStatusCallback failed: %d"), immerseResult);
		return false;
	}
	
	/*
	////////
	// UI Callback

	immerseResult = Immerse_SetUICallback(UICallback);
	if (immerseResult != IMMERSE_SUCCESS)
	{
		UE_LOG(____LOG_IMMERSE_INTEGRATION____, Error, TEXT("Immerse_SetUICallback failed: %d"), immerseResult);
		return false;
	}
	UE_LOG(____LOG_IMMERSE_INTEGRATION____, Log, TEXT("EmbodyVRImmerse_WwiseUE::InitializeImmerse Immerse_SetUICallback was successful"), 0);
	*/

	////////
	// Initialization

	SImmerseInit sImmerseInit;
	memset(&sImmerseInit, 0, sizeof(sImmerseInit));
#ifdef _WIN32
	sImmerseInit.mImmerseDllPath = *immerseApiLibraryPath;
	sImmerseInit.mDataStoragePath = *dataStoragePath;
#else
	strcpy(immerseDllPath_sz, TCHAR_TO_ANSI(*immerseApiLibraryPath));
	sImmerseInit.mImmerseDllPath = immerseDllPath_sz;
	sImmerseInit.mDataStoragePath = "";
#endif

	immerseResult = Immerse_Initialize(&sImmerseInit);
	if (immerseResult != IMMERSE_SUCCESS) {
		UE_LOG(____LOG_IMMERSE_INTEGRATION____, Log, TEXT("Immerse_Initialize failed: %d"), immerseResult);
		return false;
	}
	UE_LOG(____LOG_IMMERSE_INTEGRATION____, Log, TEXT("EmbodyVRImmerse_WwiseUE::InitializeImmerse Immerse_Initialize was successful"), 0);
	
	return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool EmbodyVRImmerse_WwiseUE::Terminate() {
	IMMERSE_RESULT immerseResult = Immerse_Terminate();
	if (immerseResult != IMMERSE_SUCCESS) {
		UE_LOG(____LOG_IMMERSE_INTEGRATION____, Log, TEXT("Immerse_Terminate failed: %d"), immerseResult);
		return false;
	}
	return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool EmbodyVRImmerse_WwiseUE::SetUserID(const FString& inUserId, bool isUnderage) {
	std::string UserID(TCHAR_TO_UTF8(*inUserId));
	SUserId userId;
	userId.mDisplayName = UserID.c_str();
	userId.mUniqueIdentifier = UserID.c_str();
	userId.mIsUnderage = isUnderage;
	IMMERSE_RESULT immerseResult = Immerse_SetUserId(&userId);
	if (immerseResult != IMMERSE_SUCCESS) {
		UE_LOG(____LOG_IMMERSE_INTEGRATION____, Log, TEXT("Immerse_SetUserId failed: %d"), immerseResult);
		return false;
	}
	else {
		UE_LOG(____LOG_IMMERSE_INTEGRATION____, Log, TEXT("Immerse_SetUserId %s succeeded: %d"), *inUserId, immerseResult);
	}
	return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool EmbodyVRImmerse_WwiseUE::ResetUser() {
	IMMERSE_RESULT immerseResult = Immerse_ResetUser();
	if (immerseResult != IMMERSE_SUCCESS) {
		UE_LOG(____LOG_IMMERSE_INTEGRATION____, Log, TEXT("Immerse_ResetUser failed: %d"), immerseResult);
		return false;
	}
	return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool EmbodyVRImmerse_WwiseUE::CheckUserStatus() {
	IMMERSE_RESULT immerseResult = Immerse_CheckUserStatus();
	if (immerseResult != IMMERSE_SUCCESS) {
		UE_LOG(____LOG_IMMERSE_INTEGRATION____, Log, TEXT("Immerse_CheckUserStatus failed: %d"), immerseResult);
		return false;
	}
	return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool EmbodyVRImmerse_WwiseUE::InitializeCommerce(IMMERSE_COMMERCE_STORE embodyCommerceStore, const FString& sonyUserId)
{
	SImmerseInitCommerce sImmerseCommerceInit;

	sImmerseCommerceInit.mStore = embodyCommerceStore;

	std::string sonyUserIdString(TCHAR_TO_UTF8(*sonyUserId));
	char* endPtr = nullptr;
	uint64_t parsedValue = strtoull(sonyUserIdString.c_str(), &endPtr, 10);

	switch (embodyCommerceStore)
	{
	case IMMERSE_COMMERCE_STORE_SONY:
		{
			sImmerseCommerceInit.mSonyCommerceParams.mStoreId = IMMERSE_STORE_SONY_STORE_ID;
			sImmerseCommerceInit.mSonyCommerceParams.mServiceName = 0; // SCE_NP_SERVICE_PLAYSTATION_STORE_DELIVERED_CONTENTS;
			sImmerseCommerceInit.mSonyCommerceParams.mServiceLabel = 0;
			sImmerseCommerceInit.mSonyCommerceParams.mEntitlementLabel = IMMERSE_STORE_SONY_ENTITLEMENT_LABEL;
			sImmerseCommerceInit.mSonyCommerceParams.mEntitlementType = 1; // Unified
			sImmerseCommerceInit.mSonyCommerceParams.mUserId = parsedValue;
			// Previously mentioned mUserId values at this point were:
			// 355842552, 458999562 (0x1b5bc70a), 0x1b5bc70b, 0x1b5bc70a, 0
		} break;
	case IMMERSE_COMMERCE_STORE_MICROSOFT:
		{
			int defaultUserId = 0; // Don't disclose to the client!
			sImmerseCommerceInit.mMicrosoftCommerceParams.mUserId = defaultUserId; // Default user
			sImmerseCommerceInit.mMicrosoftCommerceParams.mStoreId = IMMERSE_STORE_MICROSOFT_STORE_ID; // check immerse_plugin_version.inc
		} break;
	}

	IMMERSE_RESULT immerseResult = Immerse_InitializeCommerce(&sImmerseCommerceInit);
	if (immerseResult != IMMERSE_SUCCESS)
	{
		UE_LOG(____LOG_IMMERSE_INTEGRATION____, Log, TEXT("Immerse_InitializeCommerce failed: %d"), immerseResult);
		return false;
	}

	return immerseResult == IMMERSE_SUCCESS;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool EmbodyVRImmerse_WwiseUE::LaunchInAppPurchase() {
	bool result = false;
	IMMERSE_RESULT immerseResult = Immerse_LaunchInAppPurchase();
	result = immerseResult == IMMERSE_SUCCESS;
	return result;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool EmbodyVRImmerse_WwiseUE::EnableHPEQ(const FString& id)
{
	auto idAsInt = ParseFStringAsDecadicInteger(id);
	bool result;
	IMMERSE_RESULT immerseResult = Immerse_EnableHPEQ(idAsInt);
	result = immerseResult == IMMERSE_SUCCESS;
	return result;
}

////////////////////////////////////////////////////////////////
void EmbodyVRImmerse_WwiseUE::GetHeadsetList(const SImmerseHeadsetModel** headsets, size_t* num_headsets)
{
	if (!headsets) return;
	if (!num_headsets) return;
	Immerse_GetHeadsetList(headsets, num_headsets);
}

////////////////////////////////////////////////////////////////
bool EmbodyVRImmerse_WwiseUE::SetCosmeticItemState(bool unlocked)
{
	IMMERSE_RESULT immerseResult = Immerse_SetCosmeticItemState(unlocked);
	if (immerseResult != IMMERSE_SUCCESS)
	{
		UE_LOG(____LOG_IMMERSE_INTEGRATION____, Log, TEXT("Immerse_SetCosmeticItemState failed: %d"), immerseResult);
		return false;
	}

	UE_LOG(____LOG_IMMERSE_INTEGRATION____, Log,
		TEXT("Immerse_SetCosmeticItemState(%s) succeeded"),
		unlocked ? TEXT("true") : TEXT("false"));

	return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool EmbodyVRImmerse_WwiseUE::OnPurchaseRequested()
{
	/* (DIFFERENCE)
	IMMERSE_RESULT immerseResult = Immerse_OnPurchaseRequested();
	return immerseResult == IMMERSE_SUCCESS;
	*/
	return false;
}

////////////////////////////////////////////////////////////////
bool EmbodyVRImmerse_WwiseUE::OnHeadsetIdRequested(const FString& headsetIdAsString)
{
	/* (DIFFERENCE)
	auto idAsInt = ParseFStringAsDecadicInteger(headsetIdAsString);
	bool result;
	IMMERSE_RESULT immerseResult = Immerse_OnHeadsetIdRequested(idAsInt);
	result = immerseResult == IMMERSE_SUCCESS;
	return result;
	*/
	return false;
}

////////////////////////////////////////////////////////////////
bool EmbodyVRImmerse_WwiseUE::OnEhmToggleRequested(SPATIAL_AUDIO_MODE inSpatialAudioMode)
{
	/*
	IMMERSE_RESULT immerseResult = Immerse_OnEhmToggleRequested(inSpatialAudioMode);
	return immerseResult == IMMERSE_SUCCESS;
	*/
	return false;
}

////////////////////////////////////////////////////////////////
bool EmbodyVRImmerse_WwiseUE::SetLocalizationDataSource(const FString& inFilePath)
{
#ifdef _WIN32
	wcscpy_s(localizationDataSource_sz, 4096, *inFilePath);
#else
	strcpy(localizationDataSource_sz, TCHAR_TO_ANSI(*inFilePath));
#endif
	/* (DIFFERENCE)
	IMMERSE_RESULT immerseResult = Immerse_SetLocalizationDataSource(localizationDataSource_sz);
	return immerseResult == IMMERSE_SUCCESS;
	*/

	return false;
}

////////////////////////////////////////////////////////////////
bool EmbodyVRImmerse_WwiseUE::ToggleUserImagePolling(bool inEnable)
{
  UE_LOG(____LOG_IMMERSE_INTEGRATION____, Error, TEXT("ToggleUserImagePolling not implemented by the plugin"));

  /* (DIFFERENCE)
  Immerse_ToggleUserImagePolling()
  */

  return false;
}

