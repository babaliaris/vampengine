#pragma once
#include <stddef.h>
#include <stdint.h> // IWYU pragma: keep (int32_t in VAMP_STRUCT_VERSION_FIELDS)

#define VAMP_UNUSED(x) ((void)(x))

// x64 Architecture.
#if defined(__x86_64__) || defined(_M_X64)
  #define VAMP_ARCHITECTURE_X64

  // Linux.
  #if defined(__linux__)
    #define VAMP_PLATFORM_LINUX_X64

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


  // Windows.
  #elif defined(_WIN32)
    #define VAMP_PLATFORM_WINDOWS_X64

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

#else
  #error Architecture is not supported.

#endif


// PC Platform.
#if defined(VAMP_PLATFORM_LINUX_X64) || defined (VAMP_PLATFORM_WINDOWS_X64)
  #define VAMP_PLATFORM_PC_X64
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

  // Use this in variadic (...) function for compile checking.
  #define VAMP_VARIADIC_GUARD(fmt_pos, args_pos)\
    __attribute__((format(printf, fmt_pos, args_pos)))

  // Use it to force the caller to store or use the return value of a function.
  #define VAMP_RETURN_GUARD __attribute__((warn_unused_result))

#else
  #define VAMP_VARIADIC_GUARD(fmt_pos, args_pos)
  #define VAMP_RETURN_GUARD
#endif


// Standard STRUCT fields for public structures.
#define VAMP_STRUCT_VERSION_FIELDS\
  int32_t vamp_struct_type_;\
  int32_t vamp_struct_version_

