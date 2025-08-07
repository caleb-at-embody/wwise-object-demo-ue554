/*
  ==============================================================================

   Copyright (c) 2025 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

#ifndef _IMMERSE_UI_INTERFACE_
#define _IMMERSE_UI_INTERFACE_

#include "ImmerseUITypes.h"
#include "ImmerseAsyncTypes.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32) || defined(__PROSPERO__)
#define EMBODY_EXPORT __declspec(dllexport)
#else
#define EMBODY_EXPORT
#endif

EMBODY_EXPORT IMMERSE_RESULT Immerse_SetUICallback(UICallback inUiCallback);
EMBODY_EXPORT IMMERSE_RESULT Immerse_OnPurchaseRequested();
EMBODY_EXPORT IMMERSE_RESULT Immerse_OnHeadsetIdRequested(headsetId inImmerseHeadsetId);
EMBODY_EXPORT IMMERSE_RESULT Immerse_OnEhmToggleRequested(SPATIAL_AUDIO_MODE inSpatialAudioMode);
EMBODY_EXPORT IMMERSE_RESULT Immerse_SetLocalizationDataSource(const ImmersePath *inFilePath);
EMBODY_EXPORT IMMERSE_RESULT Immerse_ToggleUserImagePolling(bool inEnable);

// Deprecated (kept for backward compatibility)
EMBODY_EXPORT IMMERSE_RESULT Immerse_OnEhmPortalRequested(const SUserId* inUserId,
                                    SPATIAL_AUDIO_MODE inSpatialAudioMode,
                                    headsetId inImmerseHeadsetId);
EMBODY_EXPORT IMMERSE_RESULT Immerse_OnSwitchToUniversalRequested();

#ifdef __cplusplus
}
#endif

#endif // #ifndef _IMMERSE_UI_INTERFACE_
