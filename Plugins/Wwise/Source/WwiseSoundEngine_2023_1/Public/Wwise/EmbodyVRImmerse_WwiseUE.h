/*
  ==============================================================================

   Copyright (c) 2024, 2025 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

#pragma once

#include "AkInclude.h"
#include <AK/Plugin/ImmerseAsyncTypes.h>
#include <AK/Plugin/ImmerseInterfaceAsync.h>
#include <AK/Plugin/ImmerseUIInterface.h>

class __declspec(dllexport) EmbodyVRImmerse_WwiseUE final
{
private:
	static uint64_t ParseFStringAsDecadicInteger(const FString& input);

public:
	// ImmerseInterfaceAsync.h

	static bool EnableImmerse(SPATIAL_AUDIO_MODE mode);
	static bool SetImmerseEnginePath(const FString& inPath);
	static bool InitializeImmerse(const FString& immerseApiLibraryPath, const FString& dataStoragePath, void (*ImmerseAsyncCallback)(const SImmerseApiStatus* , void* ), void (*UICallback)(const SEhmUiParameters*));
	static bool Terminate();
	static bool SetUserID(const FString& inUserId, bool isUnderage);
	static bool ResetUser();
	static bool CheckUserStatus();
	// * embodyCommerceStore ... name of the commerce store (pass one of the IMMERSE_COMMERCE_STORE values as a string, e.g. "IMMERSE_COMMERCE_STORE_EMBODY")
	// * sonyUserId ... mUserId only for SONY store (ignored on platforms other than PS5)
	static bool InitializeCommerce(IMMERSE_COMMERCE_STORE embodyCommerceStore, const FString& sonyUserId);
	static bool LaunchInAppPurchase(); 
	static bool EnableHPEQ(const FString& idAsString);
	static bool SetCosmeticItemState(bool unlocked);
	static void GetHeadsetList(const SImmerseHeadsetModel** headsets, size_t *num_headsets);

	// ImmerseUIInterface.h

	static bool OnPurchaseRequested();
	static bool OnHeadsetIdRequested(const FString& headsetIdAsString);
	static bool OnEhmToggleRequested(SPATIAL_AUDIO_MODE inSpatialAudioMode);
	static bool SetLocalizationDataSource(const FString& LocalizationCsvPath);
	static bool ToggleUserImagePolling(bool inEnable);

private:
	static const int msImmerseEnginePathMax{ 1024 };
	static wchar_t msImmerseEnginePath[msImmerseEnginePathMax];
};
