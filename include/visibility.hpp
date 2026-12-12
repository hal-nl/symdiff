/*
 * File:   visibility.hpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#pragma once

/**
 * @brief Platform-independent symbol visibility macros.
 *
 * Build modes:
 * - SYMDIFF_EXPORTS : defined while building the shared library -> dllexport.
 * - SYMDIFF_STATIC  : defined while building or consuming the static library
 *                     -> no import machinery.
 * - otherwise       : consuming the shared library -> dllimport on Windows.
 */

#if defined(_WIN32) || defined(__CYGWIN__)
   #if defined(SYMDIFF_EXPORTS)
      #define DLL_PUBLIC __declspec(dllexport)
   #elif defined(SYMDIFF_STATIC)
      #define DLL_PUBLIC
   #else
      #define DLL_PUBLIC __declspec(dllimport)
   #endif
   #define DLL_LOCAL
#else
   #if defined(__GNUC__) || defined(__clang__)
      #define DLL_PUBLIC __attribute__((visibility("default")))
      #define DLL_LOCAL  __attribute__((visibility("hidden")))
   #else
      #define DLL_PUBLIC
      #define DLL_LOCAL
   #endif
#endif