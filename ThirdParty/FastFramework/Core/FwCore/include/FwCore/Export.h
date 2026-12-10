#pragma once

// This file is overwritten by CMake's generate_export_header() at build time.
// The build-generated version lives in the binary directory.
// If you see this file, make sure to build the project first.

#ifdef FWCORE_STATIC_DEFINE
#  define FWCORE_EXPORT
#  define FWCORE_NO_EXPORT
#else
#  ifndef FWCORE_EXPORT
#    ifdef FwCore_EXPORTS
#      if defined(_MSC_VER) || defined(__MINGW32__)
#        define FWCORE_EXPORT __declspec(dllexport)
#      else
#        define FWCORE_EXPORT __attribute__((visibility("default")))
#      endif
#    else
#      if defined(_MSC_VER) || defined(__MINGW32__)
#        define FWCORE_EXPORT __declspec(dllimport)
#      else
#        define FWCORE_EXPORT __attribute__((visibility("default")))
#      endif
#    endif
#  endif
#  ifndef FWCORE_NO_EXPORT
#    if defined(_MSC_VER) || defined(__MINGW32__)
#      define FWCORE_NO_EXPORT
#    else
#      define FWCORE_NO_EXPORT __attribute__((visibility("hidden")))
#    endif
#  endif
#endif
