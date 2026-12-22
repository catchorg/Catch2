
//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0
#ifndef CATCH_PLATFORM_HPP_INCLUDED
#define CATCH_PLATFORM_HPP_INCLUDED

// See e.g.:
// https://opensource.apple.com/source/CarbonHeaders/CarbonHeaders-18.1/TargetConditionals.h.auto.html
#ifdef __APPLE__
#  ifndef __has_extension
#    define __has_extension(x) 0
#  endif
#  include <TargetConditionals.h>
// `TARGET_OS_MAC` is set for all Apple platforms, including iOS, so it
// can only be used as a fallback for old SDKs that do not provide
// `TARGET_OS_OSX`, after `TARGET_OS_IPHONE` has been checked. Mac Catalyst
// sets `TARGET_OS_IPHONE`, but runs on macOS, so it is detected as Mac.
#  if defined(TARGET_OS_OSX) && TARGET_OS_OSX == 1
#    define CATCH_PLATFORM_MAC
#  elif defined(TARGET_OS_IPHONE) && TARGET_OS_IPHONE == 1 && \
      !( defined(TARGET_OS_MACCATALYST) && TARGET_OS_MACCATALYST == 1 )
#    define CATCH_PLATFORM_IPHONE
#  elif defined(TARGET_OS_MAC) && TARGET_OS_MAC == 1
#    define CATCH_PLATFORM_MAC
#  endif

#elif defined(linux) || defined(__linux) || defined(__linux__)
#  define CATCH_PLATFORM_LINUX

#elif defined(__QNX__)
#  define CATCH_PLATFORM_QNX

#elif defined(WIN32) || defined(__WIN32__) || defined(_WIN32) || defined(_MSC_VER) || defined(__MINGW32__)
#  define CATCH_PLATFORM_WINDOWS

#  if defined( WINAPI_FAMILY ) && ( WINAPI_FAMILY == WINAPI_FAMILY_APP )
#      define CATCH_PLATFORM_WINDOWS_UWP
#  endif

#elif defined(__ORBIS__) || defined(__PROSPERO__)
#  define CATCH_PLATFORM_PLAYSTATION

#endif

#endif // CATCH_PLATFORM_HPP_INCLUDED
