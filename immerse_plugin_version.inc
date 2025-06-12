
// Modify this file to reflect the currently included version of the plugin
#define IMMERSE_PLUGIN_VERSION "2023.1.13.8732"
#define IMMERSE_PLUGIN_GT_ENABLED "NO"
#define IMMERSE_PLUGIN_CLIENT "TECHLAND"

// PS5
#if PLATFORM_PS5
#define IMMERSE_STORE_NAME  "SONY"
#define IMMERSE_STORE_ID    ""

// Xbox or Windows GDK
#elif (defined(PLATFORM_XSX) && PLATFORM_XSX) || (defined(PLATFORM_WINGDK) && PLATFORM_WINGDK)
#define IMMERSE_STORE_NAME  "MICROSOFT"
#define IMMERSE_STORE_ID    ""

// Windows non-GDK
#elif (defined(_WIN32) || defined(PLATFORM_WINDOWS))
#define IMMERSE_STORE_NAME  "EMBODY STORE"
#define IMMERSE_STORE_ID    ""

#else
#define IMMERSE_STORE_NAME  "UNDEFINED STORE"
#define IMMERSE_STORE_ID    ""

#endif


