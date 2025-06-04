/*
  ==============================================================================

   Copyright (c) 2024 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

#ifndef _IMMERSE_INTERFACE_ASYNC_DEFINED_
#define _IMMERSE_INTERFACE_ASYNC_DEFINED_

// clang-format off

#include "ImmerseAsyncTypes.h"

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) || defined(__PROSPERO__)
#define EMBODY_EXPORT __declspec(dllexport)
#else
#define EMBODY_EXPORT
#endif

EMBODY_EXPORT IMMERSE_RESULT Immerse_GetVersion(const char** outVersion);
EMBODY_EXPORT IMMERSE_RESULT Immerse_SetMemoryInterface(const ImmerseMemoryInterface *inMemoryInterface);
EMBODY_EXPORT IMMERSE_RESULT Immerse_SetStatusCallback(ImmerseApiCallback inCallback, void* inUserData);
EMBODY_EXPORT IMMERSE_RESULT Immerse_Initialize(const SImmerseInit* inImmerseInit);
EMBODY_EXPORT IMMERSE_RESULT Immerse_Terminate();
EMBODY_EXPORT IMMERSE_RESULT Immerse_SetUserId(const SUserId* inUserId);
EMBODY_EXPORT IMMERSE_RESULT Immerse_ResetUser();
EMBODY_EXPORT IMMERSE_RESULT Immerse_CheckUserStatus();
EMBODY_EXPORT IMMERSE_RESULT Immerse_EnableImmerse(SPATIAL_AUDIO_MODE inEnableState);
EMBODY_EXPORT IMMERSE_RESULT Immerse_InitializeCommerce(const SImmerseInitCommerce* inImmerseInitCommerce);
EMBODY_EXPORT IMMERSE_RESULT Immerse_LaunchInAppPurchase();
EMBODY_EXPORT IMMERSE_RESULT Immerse_GetQRCodeURL();
EMBODY_EXPORT IMMERSE_RESULT Immerse_EnableHPEQ(headsetId inHeadSetId);
EMBODY_EXPORT IMMERSE_RESULT Immerse_GetHeadsetList(const SImmerseHeadsetModel** outHeadsetList, size_t* outNumHeadsets);
EMBODY_EXPORT IMMERSE_RESULT Immerse_SetCosmeticItemState(bool inUnlocked);
#ifdef __cplusplus
}
#endif

// clang-format on

#endif // #ifndef _IMMERSE_INTERFACE_ASYNC_DEFINED_
