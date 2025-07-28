/*
  ==============================================================================

   Copyright (c) 2024, 2025 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

#include "ImmerseApiHelperModule.h"

DEFINE_LOG_CATEGORY(LogImmerse);

IMPLEMENT_MODULE(FImmerseApiHelperModule, ImmerseApiHelper);
FImmerseApiHelperModule
    *FImmerseApiHelperModule::ImmerseApiHelperModuleInstance = nullptr;

void FImmerseApiHelperModule::StartupModule() {
  // singleton pattern
  if (ImmerseApiHelperModuleInstance)
    return;

  ImmerseApiHelperModuleInstance = this;

#if PLATFORM_WINDOWS
  UE_LOG(LogImmerse, Display,
         TEXT("Windows: FImmerseApiHelperModule::StartupModule()"));
  DBG_INFO("Windows: FImmerseApiHelperModule::StartupModule()", NULL);
#endif

  // Initialize embodyAudio
}

void FImmerseApiHelperModule::ShutdownModule() {
  ImmerseApiHelperModuleInstance = nullptr;
}
