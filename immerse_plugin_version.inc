
// Modify this file to reflect the currently included version of the plugin
#define IMMERSE_PLUGIN_VERSION "2022.1.18.3115"
#define IMMERSE_PLUGIN_GT_ENABLED "NO"
#define IMMERSE_PLUGIN_CLIENT "GEARS"

// PS5
#if PLATFORM_PS5
#define IMMERSE_STORE_NAME  "SONY"
#define IMMERSE_STORE_ID    "IV0002-NPXS45006_00-PSAL000000000003"

// Xbox or Windows GDK
#elif (defined(PLATFORM_XSX) && PLATFORM_XSX) || (defined(PLATFORM_WINGDK) && PLATFORM_WINGDK)
#define IMMERSE_STORE_NAME  "MICROSOFT"
//  #define IMMERSE_STORE_ID    "9NQ9MNTTMH1N"   // Used before 2025-03-31; not to be used until the further notice
#define IMMERSE_STORE_ID    "9NGM7PJQ01V0"   // Used since 2025-03-31

// Windows non-GDK
#elif (defined(_WIN32) || defined(PLATFORM_WINDOWS))
#define IMMERSE_STORE_NAME  "EMBODY STORE"
#define IMMERSE_STORE_ID    ""

#else
#define IMMERSE_STORE_NAME  "UNDEFINED STORE"
#define IMMERSE_STORE_ID    ""

#endif


