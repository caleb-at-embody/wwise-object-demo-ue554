/*
  ==============================================================================

   Copyright (c) 2024 Embody - All Rights Reserved

   Unauthorized copying of this file via any medium is strictly prohibited
   Proprietary and confidential

  ==============================================================================
*/

#ifndef _IMMERSE_ASYNC_TYPES_DEFINED_
#define _IMMERSE_ASYNC_TYPES_DEFINED_

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32
typedef wchar_t ImmersePath;
#else
#include <stddef.h>
typedef char ImmersePath;
#endif
// Custom types.
typedef uint64_t audioProcessor;
typedef uint64_t headsetId;

// Synchronous result types.
typedef enum {
  IMMERSE_SUCCESS = 0,
  IMMERSE_FAIL
} IMMERSE_RESULT;

// Asynchronous result types.
typedef enum
{
  IMMERSE_STATUS_SUCCESS = 0,                          // Operation was successful
  IMMERSE_STATUS_FAIL = 1,                             // Failed due to a miscellaneous error
  IMMERSE_STATUS_NOT_INSTALLED = 2,                     // Immerse API library has not been found on the disk or cannot be loaded by the plugin
  IMMERSE_STATUS_DEFAULT = 3,                           // First time user
  IMMERSE_STATUS_NO_USER_ID = 4,                        // User ID has not been successfully sent to the Immerse API library
  IMMERSE_STATUS_NETWORK_ERROR = 5,                     // Cannot detect an Internet connection
  IMMERSE_STATUS_SERVER_ERROR = 6,                      // Cannot connect to the Embody servers
  IMMERSE_STATUS_NOT_AUTHORIZED = 7,                    // Product is not authorized to use the Immerse plugin
  IMMERSE_STATUS_NO_LICENSE = 8,                        // No Embody license has been assigned to the current user
  IMMERSE_STATUS_LICENSE_EXPIRED = 9,                   // Current Embody license has expired
  IMMERSE_STATUS_NO_IMAGE_DISABLED = 10,                 // Ear image not submitted, audio cannot be personalized
  IMMERSE_STATUS_HRTF_DATA_ERROR = 11,                   // Error downloading, saving, or reading personalized HRTF from disk
  IMMERSE_STATUS_PERSONALIZED_READY_DISABLED = 12,      // Personalized HRTF data has been downloaded, personalization is ready to be enabled
  IMMERSE_STATUS_ENABLED = 13,                          // Personalized spatial audio is enabled
  IMMERSE_STATUS_HPEQ_ENABLED = 14,                     // Personalized spatial audio and HPEQ is enabled
  IMMERSE_STATUS_PROCESSING = 15,                       // Immerse plugin is busy processing data
  IMMERSE_STATUS_NEW_HRTF = 16,                         // Personalized HRTF update is available
  IMMERSE_STATUS_DATA_STARTED = 17,                     // Function call started
  IMMERSE_STATUS_DATA_ONBOARDING = 18,                  // Creating a new user
  IMMERSE_STATUS_DATA_AUTHORIZING = 19,                 // Authorizing user
  IMMERSE_STATUS_DATA_PREPARING_DOWNLOAD = 20,          // Preparing to download HRTF
  IMMERSE_STATUS_DATA_DOWNLOADING = 21,                 // Now downloading new HRTF
  IMMERSE_STATUS_DATA_FINISHED = 22,                    // Function call finished
  IMMERSE_STATUS_FAIL_NETWORK = 23,                     // Failed due to a network error
  IMMERSE_STATUS_FAIL_DOWNLOAD = 24,                    // Failed while trying to download user data
  IMMERSE_STATUS_FAIL_SAVE = 25,                        // Failed while trying to save user data
  IMMERSE_STATUS_FAIL_SETUSERID_IMMERSE_ENABLED = 26,   // Set User ID failed because Immerse was enabled
  IMMERSE_STATUS_FAIL_SETUSERID_SAME_USER = 27,         // Set User ID failed because it was called with the same user
  IMMERSE_STATUS_FAIL_RESETUSER_IMMERSE_ENABLED = 28,   // Reset failed because Immerse was enabled
  IMMERSE_STATUS_INVALID = 29                           // Invalid.
} IMMERSE_STATUS;

// Simplified User State (license + hrtf info)
typedef enum {
  IMMERSE_USER_NOT_SET = 0,
  IMMERSE_TRIAL_NO_PERSONALIZED_HRTF = 1,
  IMMERSE_TRIAL_PERSONALIZED_HRTF_READY_DISABLED = 2,
  IMMERSE_TRIAL_PERSONALIZED_HRTF_ENABLED = 3,
  IMMERSE_TRIAL_HPEQ_ENABLED = 4,
  IMMERSE_TRIAL_LICENSE_EXPIRED = 5,
  IMMERSE_PURCHASED_NO_PERSONALIZED_HRTF = 6,
  IMMERSE_PURCHASED_PERSONALIZED_HRTF_READY_DISABLED = 7,
  IMMERSE_PURCHASED_PERSONALIZED_HRTF_ENABLED = 8,
  IMMERSE_PURCHASED_HPEQ_ENABLED = 9,
  IMMERSE_PURCHASED_LICENSE_EXPIRED = 10,
  IMMERSE_USER_UNDERAGE = 11,
  IMMERSE_ERROR = 12
} IMMERSE_USER_STATE;

typedef enum {
  IMMERSE_STEREODOWNMIX = 0,
  IMMERSE_PERSONALIZED = 1,
} SPATIAL_AUDIO_MODE;

typedef enum {
  IMMERSE_FIVE_ONE = 0,
  IMMERSE_SEVEN_ONE = 1,
  IMMERSE_SEVEN_ONE_FOUR = 2,
  IMMERSE_SEVEN_ONE_FOUR_FOUR = 3,
  IMMERSE_AMBISONIC_1OA = 4,
  IMMERSE_AMBISONIC_2OA = 5,
  IMMERSE_AMBISONIC_3OA = 6,
  IMMERSE_AMBISONIC_5OA = 7,
  IMMERSE_AMBISONIC_INVALID = 8
} CHANNEL_CONFIG;

typedef enum {
    IMMERSE_TUNING_1 = 0,
    IMMERSE_TUNING_2 = 1,
    IMMERSE_TUNING_3 = 2,
    IMMERSE_TUNING_INVALID = 3
} IMMERSE_TUNING;

// Initialization Commerce parameters
typedef enum {
  IMMERSE_COMMERCE_STORE_EMBODY = 0,
  IMMERSE_COMMERCE_STORE_MICROSOFT = 1,
  IMMERSE_COMMERCE_STORE_SONY = 2,
  IMMERSE_COMMERCE_STORE_BATTLENET = 3,
  IMMERSE_COMMERCE_STORE_STEAM = 4,
  IMMERSE_COMMERCE_STORE_UBISOFT = 5,
} IMMERSE_COMMERCE_STORE;

typedef struct {
  const char *mStoreId;
  uint64_t mUserId;
} SMicrosoftCommerceParams;

typedef struct {
  const char *mStoreId;
  int32_t mServiceName;
  uint32_t mServiceLabel;
  const char *mEntitlementLabel;
  int32_t mEntitlementType;
  uint64_t mUserId;
} SSonyCommerceParams;

typedef struct {
  IMMERSE_COMMERCE_STORE mStore;
  SMicrosoftCommerceParams mMicrosoftCommerceParams;
  SSonyCommerceParams mSonyCommerceParams;
} SImmerseInitCommerce;

// User Id parameters
typedef struct {
  const char *mUniqueIdentifier;
  const char *mDisplayName;
  bool mIsUnderage;
} SUserId;

// API status callback interface.
typedef enum {
  IMMERSE_API_CALL_INITIALIZE = 0,
  IMMERSE_API_CALL_SETUSERID = 1,
  IMMERSE_API_CALL_ENABLEIMMERSE = 2,
  IMMERSE_API_CALL_GETIMMERSEAPIWEBAPPQRCODE = 3,
  IMMERSE_API_CALL_CHECKUSERSTATUS = 4,
  IMMERSE_API_CALL_RESETUSER = 5,
  IMMERSE_API_CALL_LAUNCHINAPPPURCHASE = 6,
  IMMERSE_API_CALL_INITIALIZECOMMERCE = 7,
  IMMERSE_API_CALL_ENABLEHPEQ = 8,
  IMMERSE_API_CALL_SETCOSMETICITEMSTATE = 9,
} IMMERSE_API_CALL_TYPE;

// Immerse User Status Info
typedef struct {
  const char *mStatusMessageBody;
  const char *mStatusMessageHeadline;
  const char *mLicenseType;
  int mLicenseDaysRemaining;
  const ImmersePath *mQRCodeFilePath;
  const char *mQRCodeEmbeddedUrl;
  const char *mBuyNowUrl;
  SPATIAL_AUDIO_MODE mSpatialAudioMode;
  const char* mProfileName;
} SImmerseStatusInfo;

// Initialization parameters
typedef struct {
  const char *mGameID;
  const char *mGameLanguage;
  int mAudioBlockSize;
  int mAudioSampleRate;
  int mNumSupportedChannelConfigs;
  CHANNEL_CONFIG mSupportedChannelConfigs[IMMERSE_AMBISONIC_INVALID];
  const ImmersePath *mImmerseDllPath;
  const ImmersePath *mDataStoragePath;
} SImmerseInit;

typedef struct {
  bool mPingServerForLicenseStatus;
  bool mCosmeticItemUnlocked;
  const char *mProductNameForServerAPI;
} SImmerseCosmeticItemInfo;

typedef struct {
  IMMERSE_API_CALL_TYPE mApiCallType;
  IMMERSE_STATUS mStatus;
  SImmerseStatusInfo mStatusInfo;
  IMMERSE_USER_STATE mUserState;
  SImmerseCosmeticItemInfo mCosmeticItemInfo;
} SImmerseApiStatus;

// Info for headsets
typedef struct {
  headsetId mHeadsetId;
  const char* mHeadsetName;
} SImmerseHeadsetModel;

typedef void (*ImmerseApiCallback)(const SImmerseApiStatus *inDataStatus,
                                   void *inUserData);

// Custom memory interface.
typedef void* (*ImmerseMemory_Malloc)(size_t);
typedef void (*ImmerseMemory_Free)(void*);
typedef void* (*ImmerseMemory_Calloc)(size_t, size_t);
typedef void* (*ImmerseMemory_Realloc)(void*, size_t);

typedef struct ImmerseMemoryInterface {
  ImmerseMemory_Malloc Malloc;
  ImmerseMemory_Calloc Calloc;
  ImmerseMemory_Realloc Realloc;
  ImmerseMemory_Free Free;
} ImmerseMemoryInterface;

// Custom thread interface.
typedef void *(*ImmerseThread_Create)(void*(*)(void* inObject), void* inObject);
typedef void (*ImmerseThread_Join)(void* inThread);

typedef struct ImmerseThreadInterface {
  ImmerseThread_Create CreateThread;
  ImmerseThread_Join JoinThread;
} ImmerseThreadInterface;

#ifdef __cplusplus
}
#endif

#endif // #ifndef _IMMERSE_ASYNC_TYPES_DEFINED_
