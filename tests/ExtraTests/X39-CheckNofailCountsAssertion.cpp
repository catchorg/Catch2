//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0

/**\file
 * Checks that a failing `CHECK_NOFAIL` is counted in the assertion totals,
 * just like any other assertion (see issue #2385).
 *
 * The test case contains 2 passing `CHECK`s and 1 failing `CHECK_NOFAIL`,
 * so the run should report 3 assertions and should still pass.
 */

#include <catch2/catch_test_macros.hpp>

TEST_CASE( "CHECK_NOFAIL is counted in the assertion totals" ) {
    CHECK( true );
    CHECK( true );
    CHECK_NOFAIL( false );
}
