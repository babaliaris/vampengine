#pragma once

// Linux x64 macros.
#if defined(VAMP_PLATFORM_LINUX_X64)

  // GNU compiler symbols.
  #if defined(__GNUC__)

    #ifdef VAMP_EXPORT_SYMBOLS
      #define VAMP_API __attribute__((visibility("default")))

    #else
      #define VAMP_API

    #endif

  #else
    #error Compiler is not supported.

  #endif

// Windows x64 macros.
#elif defined(VAMP_PLATFORM_WINDOWS_X64)

  // Microsoft Visual Studio Compiler.
  #if defined(_MSC_VER)

    #ifdef VAMP_EXPORT_SYMBOLS
      #define VAMP_API __declspec(dllexport)

    #else
      #define VAMP_API __declspec(dllimport)

    #endif

  #else
    #error Compiler is not supported.

  #endif

#else
  #error Platform is not supported.

#endif

// Extern "C" for C++ and nothing for C.
#ifdef __cplusplus
  #define VAMP_C_BEGIN extern "C" {
  #define VAMP_C_END }

#else
  #define VAMP_C_BEGIN
  #define VAMP_C_END
#endif

// Function guards for the GNU Compiler.
#if defined(__GNUC__)
  #define VAMP_VARIADIC_GUARD(fmt_pos, args_pos)\
    __attribute__((format(printf, fmt_pos, args_pos)))

  #define VAMP_RETURN_GUARD __attribute__((warn_unused_result))

#else
  #define VAMP_VARIADIC_GUARD(fmt_pos, args_pos)
  #define VAMP_RETURN_GUARD
#endif

#define VAMP_STRUCT_VERSION_FIELDS\
  int32_t vamp_struct_type_;\
  int32_t vamp_struct_version_

