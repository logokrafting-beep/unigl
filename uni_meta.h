#pragma once
//======================================================================
//  uni/uni-core/uni_meta.h
//  Compile-time configuration, version and feature switches.
//----------------------------------------------------------------------
// 
// 
//======================================================================

#define UNIGL_VERSION_MAJOR 1
#define UNIGL_VERSION_MINOR 0
#define UNIGL_VERSION_PATCH 1
#define UNIGL_VERSION_STRING "v1.0.1"

// --- language level -------------------------------------------------
#if defined(_MSVC_LANG)
#  define UNI_CPLUSPLUS _MSVC_LANG
#else
#  define UNI_CPLUSPLUS __cplusplus
#endif

#if UNI_CPLUSPLUS < 201703L
#  error "uni requires C++17 or newer (/std:c++17, -std=c++17)"
#endif

// --- logging switches -----------------------------------------------
// UNI_NO_LOG         : compile all log output away (LOG_FAIL still throws)
// UNI_LOG_TIMESTAMP  : prefix every message with [HH:MM:SS.mmm]
// UNI_LOG_THREAD_ID  : prefix every message with the thread id
#if !defined(UNI_NO_LOG)
#  define UNI_NO_LOG 0
#endif
