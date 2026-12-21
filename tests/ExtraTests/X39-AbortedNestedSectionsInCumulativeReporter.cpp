
//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0

/**\file
 * Checks that when a test case is aborted by a failure (here `FAIL`)
 * inside nested sections, the cumulative reporters (e.g. JUnit) still
 * report the sections with their correct names, in their correct
 * nesting order. See issue #1650.
 */

#include <catch2/catch_test_macros.hpp>

TEST_CASE( "aborted nested sections" ) {
    SECTION( "Outer" ) {
        SECTION( "Middle" ) {
            SECTION( "First" ) { REQUIRE( true ); }
            SECTION( "Inner" ) { FAIL( "boom" ); }
        }
    }
    SECTION( "Other" ) { REQUIRE( true ); }
}
