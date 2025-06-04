/*
  ==============================================================================

   Copyright (c) 2024, 2025 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

#include "ImmerseApiHelperModule.h"

#if PLATFORM_ANDROID
#include <Android/AndroidApplication.h>
#endif

DEFINE_LOG_CATEGORY(LogImmerse);

IMPLEMENT_MODULE(FImmerseApiHelperModule, ImmerseApiHelper);
FImmerseApiHelperModule
    *FImmerseApiHelperModule::ImmerseApiHelperModuleInstance = nullptr;

void FImmerseApiHelperModule::StartupModule() {
  // singleton pattern
  if (ImmerseApiHelperModuleInstance)
    return;

  ImmerseApiHelperModuleInstance = this;

#if PLATFORM_ANDROID
  UE_LOG(LogImmerse, Display,
         TEXT("Android: FImmerseApiHelperModule::StartupModule()"));
  DBG_INFO("Android: FImmerseApiHelperModule::StartupModule()", NULL);

  if (JNIEnv *Env = FAndroidApplication::GetJavaEnv()) {
    UE_LOG(LogImmerse, Display, TEXT("-- Retrieved Env!"));
    DBG_INFO("-- Retrieved Env!", NULL);

    // FAndroidApplication::GetGameActivityThis();
    if (FAndroidApplication::GetGameActivityThis()) {
      UE_LOG(LogImmerse, Display, TEXT("-- Retrieved Ctx!"));
      DBG_INFO("-- Retrieved Ctx!", NULL);
    } else {
      UE_LOG(LogImmerse, Display, TEXT("-- Could not retrieve Ctx!"));
      DBG_INFO("-- Could not retrieve Ctx!", NULL);
    }
  } else {
    UE_LOG(LogImmerse, Display, TEXT("-- Could not retrieve Env!"));
    DBG_INFO("-- Could not retrieve Env!", NULL);
  }

#elif PLATFORM_WINDOWS
  UE_LOG(LogImmerse, Display,
         TEXT("Windows: FImmerseApiHelperModule::StartupModule()"));
  DBG_INFO("Windows: FImmerseApiHelperModule::StartupModule()", NULL);
#endif

  // Initialize embodyAudio
}

void FImmerseApiHelperModule::ShutdownModule() {
  ImmerseApiHelperModuleInstance = nullptr;
}
