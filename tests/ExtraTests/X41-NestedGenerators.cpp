//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0

/**\file
 * Uses `GENERATE` inside the arguments of another `GENERATE`.
 *
 * This is not supported, but it used to make Catch2 loop forever
 * (see issue #2734). Instead, the test case should fail with an error
 * message and the run should finish.
 */

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <string>
#include <tuple>

TEST_CASE( "Nested GENERATE inside table", "[generators][nested]" ) {
    SECTION( "Inside section 1" ) {
        SECTION( "Inside section 2" ) {
            auto row = GENERATE( Catch::Generators::table<std::string, std::string>(
                { { "myStr0.1", "myStr0.2" },
                  { GENERATE( "myStr1.1", "myStr1.2" ), "myStr2.1" } } ) );
            CHECK( std::get<0>( row ) != "" );
        }
    }
}

TEST_CASE( "Generator declared first, then used in table",
           "[generators][supported]" ) {
    std::string myStr1 = GENERATE( "myStr1.1", "myStr1.2" );
    auto row =
        GENERATE_COPY( Catch::Generators::table<std::string, std::string>(
            { { "myStr0.1", "myStr0.2" }, { myStr1, "myStr2.1" } } ) );
    CHECK( std::get<0>( row ) != "" );
}
