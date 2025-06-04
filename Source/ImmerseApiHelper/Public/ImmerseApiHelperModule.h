/*
  ==============================================================================

   Copyright (c) 2024, 2025 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

#pragma once

#include "Modules/ModuleManager.h"

DECLARE_LOG_CATEGORY_EXTERN(LogImmerse, Log, All);

#define DBG_INFO(x, ...)                                                      \
  if (GEngine) {                                                              \
    GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green,                 \
                                     FString::Printf(TEXT(x), __VA_ARGS__));  \
  }
#define DBG_WARN(x, ...)                                                      \
  if (GEngine) {                                                              \
    GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red,                   \
                                     FString::Printf(TEXT(x), __VA_ARGS__));  \
  }

class IImmerseApiHelperModule : public IModuleInterface {
public:
  /**
   * Singleton-like access to this module's interface.  This is just for
   * convenience! Beware of calling this during the shutdown phase, though. Your
   * module might have been unloaded already.
   *
   * @return Returns singleton instance, loading the module on demand if needed
   */
  static inline IImmerseApiHelperModule &Get() {
    return FModuleManager::LoadModuleChecked<IImmerseApiHelperModule>(
        TEXT("ImmerseApiHelper"));
  }

  /**
   * Checks to see if this module is loaded and ready.  It is only valid to call
   * Get() if IsAvailable() returns true.
   *
   * @return True if the module is loaded and ready to use
   */
  static inline bool IsAvailable() {
    return FModuleManager::Get().IsModuleLoaded(TEXT("ImmerseApiHelper"));
  }
};

class FImmerseApiHelperModule : public IImmerseApiHelperModule {
public:
  /** IModuleInterface Implementation */
  virtual void StartupModule() override;
  virtual void ShutdownModule() override;

  static FImmerseApiHelperModule *ImmerseApiHelperModuleInstance;

private:
};
