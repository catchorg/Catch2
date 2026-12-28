
//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0

#include <catch2/catch_test_macros.hpp>

#include <csignal>
#include <iostream>

// On Windows we need SEH to exercise the fatal error handler.
#if defined( _MSC_VER )
#    include <windows.h>
#endif

TEST_CASE( "reports output before a fatal error" ) {
    SECTION( "completes" ) {
        std::cout << "Earlier partial stdout. ";
        std::cerr << "Earlier partial stderr. ";
    }
    SECTION( "crashes" ) {
        std::cout << "Before assertion stdout. ";
        std::cerr << "Before assertion stderr. ";
        CHECK( true );

        std::cout << "Before crash stdout.";
        std::cerr << "Before crash stderr.";
#if defined( _MSC_VER )
        RaiseException( 0xC0000005, 0, 0, NULL );
#else
        std::raise( SIGSEGV );
#endif
    }
}
