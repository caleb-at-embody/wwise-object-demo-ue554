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

#include <AK/Plugin/ImmerseObjectRendererFXFactory.h>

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
bool EmbodyVRImmerse_WwiseUE::EnableImmerse(SPATIAL_AUDIO_MODE mode)
{
	IMMERSE_RESULT immerseResult = Immerse_EnableImmerse(mode);
	if (immerseResult != IMMERSE_SUCCESS) {
		return false;
	}
	return true;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
char inPath_sz[4096];
char immerseDllPath_sz[4096];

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
bool EmbodyVRImmerse_WwiseUE::InitializeImmerse(const FString& immerseApiLibraryPath, const FString& dataStoragePath, void (*ImmerseAsyncCallback)(const SImmerseApiStatus*, void*)) {
	IMMERSE_RESULT immerseResult = Immerse_SetStatusCallback(ImmerseAsyncCallback, nullptr);
	if (immerseResult != IMMERSE_SUCCESS) {
		UE_LOG(____LOG_IMMERSE_INTEGRATION____, Log, TEXT("Immerse_SetStatusCallback failed: %d"), immerseResult);
		return false;
	}
	SImmerseInit sImmerseInit;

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

	UE_LOG(____LOG_IMMERSE_INTEGRATION____, Log, TEXT("EmbodyVRImmerse_WwiseUE::InitializeImmerse was successful"), 0);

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
bool EmbodyVRImmerse_WwiseUE::SetUserID(FString inUserId) {
	std::string UserID(TCHAR_TO_UTF8(*inUserId));
	SUserId userId;
	userId.mDisplayName = UserID.c_str();
	userId.mUniqueIdentifier = UserID.c_str();
	userId.mIsUnderage = false;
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
bool EmbodyVRImmerse_WwiseUE::InitializeCommerce(uint64 /*sonyUserId*/)
{
	bool result = false;
	SImmerseInitCommerce sImmerseCommerceInit;

#if (defined(PLATFORM_XSX) && PLATFORM_XSX) || (defined(PLATFORM_WINGDK) && PLATFORM_WINGDK)
	int defaultUserId = 0; // Don't disclose to the client!
	sImmerseCommerceInit.mStore = IMMERSE_COMMERCE_STORE_MICROSOFT;
	sImmerseCommerceInit.mMicrosoftCommerceParams.mUserId = defaultUserId; // Default user
	sImmerseCommerceInit.mMicrosoftCommerceParams.mStoreId = IMMERSE_STORE_ID; // check immerse_plugin_version.inc
	UE_LOG(____LOG_IMMERSE_INTEGRATION____, Log, TEXT("Using IMMERSE_COMMERCE_STORE_MICROSOFT"));
#elif (defined(PLATFORM_PS5) && PLATFORM_PS5)
	sImmerseCommerceInit.mStore = IMMERSE_COMMERCE_STORE_SONY;
	sImmerseCommerceInit.mSonyCommerceParams.mStoreId = IMMERSE_STORE_ID;
	sImmerseCommerceInit.mSonyCommerceParams.mServiceName = 0; // SCE_NP_SERVICE_PLAYSTATION_STORE_DELIVERED_CONTENTS;
	sImmerseCommerceInit.mSonyCommerceParams.mServiceLabel = 0;
	sImmerseCommerceInit.mSonyCommerceParams.mEntitlementLabel = "PSAL000000000003";
	sImmerseCommerceInit.mSonyCommerceParams.mEntitlementType = 1; // Unified
	sImmerseCommerceInit.mSonyCommerceParams.mUserId = 355842552;
	// sImmerseCommerceInit.mSonyCommerceParams.mUserId = 0;
	// sImmerseCommerceInit.mSonyCommerceParams.mUserId = sonyUserId;
#else
	sImmerseCommerceInit.mStore = IMMERSE_COMMERCE_STORE_EMBODY;
	UE_LOG(____LOG_IMMERSE_INTEGRATION____, Log, TEXT("Using IMMERSE_COMMERCE_STORE_EMBODY (no parameters applicable)"));
#endif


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
	bool result;
	std::string idString(TCHAR_TO_ANSI(*id));
	char* endPtr = nullptr;
	uint64_t parsedValue = strtoull(idString.c_str(), &endPtr, 10);
	IMMERSE_RESULT immerseResult = Immerse_EnableHPEQ(parsedValue);
	result = immerseResult == IMMERSE_SUCCESS;
	return result;
}

////////////////////////////////////////////////////////////////
bool EmbodyVRImmerse_WwiseUE::GetHeadsetList(const SImmerseHeadsetModel** headsets, size_t* num_headsets)
{
	if (!headsets) return false;
	if (!num_headsets) return false;
	IMMERSE_RESULT immerseResult = Immerse_GetHeadsetList(headsets, num_headsets);
	return immerseResult == IMMERSE_SUCCESS;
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

//-embody

