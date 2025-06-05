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

class __declspec(dllexport) EmbodyVRImmerse_WwiseUE final
{
public:
	static bool EnableImmerse(SPATIAL_AUDIO_MODE mode);
	static bool SetImmerseEnginePath(const FString& inPath);
	static bool InitializeImmerse(const FString& immerseApiLibraryPath, const FString& dataStoragePath, void (*ImmerseAsyncCallback)(const SImmerseApiStatus* , void* ));
	static bool Terminate();
	static bool SetUserID(FString inUserId);
	static bool ResetUser();
	static bool CheckUserStatus();
	static bool InitializeCommerce(uint64 sonyUserId);
	static bool LaunchInAppPurchase();
	static bool EnableHPEQ(const FString& idAsString);
	static bool SetCosmeticItemState(bool unlocked);
	static bool GetHeadsetList(const SImmerseHeadsetModel** headsets, size_t* num_headsets);

private:
	static const int msImmerseEnginePathMax{ 1024 };
	static wchar_t msImmerseEnginePath[msImmerseEnginePathMax];
};
