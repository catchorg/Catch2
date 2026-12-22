//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0

/**\file
 * Checks that a `GENERATE` inside of a `SECTION` keeps producing values
 * after an assertion aborts the section, that is, every value is visited
 * regardless of whether the section fails (#2248).
 *
 * The test cases that fail on purpose are marked as `[!shouldfail]`, and
 * the last test case verifies which generated values were seen. This
 * relies on test cases running in declaration order.
 */

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>

#include <vector>

namespace {
    using values_t = std::vector<int>;

    values_t& seen_require() { static values_t v; return v; }
    values_t& seen_fail() { static values_t v; return v; }
    values_t& seen_check() { static values_t v; return v; }
    values_t& seen_nested() { static values_t v; return v; }
    values_t& seen_after_subsection() { static values_t v; return v; }
    values_t& seen_siblings() { static values_t v; return v; }
} // namespace

TEST_CASE( "Generator in section, failing REQUIRE",
           "[!shouldfail][generators]" ) {
    SECTION( "section" ) {
        auto i = GENERATE( 1, 2, 3 );
        seen_require().push_back( i );
        REQUIRE( i != 2 );
    }
}

TEST_CASE( "Generator in section, FAIL", "[!shouldfail][generators]" ) {
    SECTION( "section" ) {
        auto i = GENERATE( 1, 2, 3 );
        seen_fail().push_back( i );
        if ( i == 2 ) { FAIL( "Failing on purpose" ); }
    }
}

TEST_CASE( "Generator in section, failing CHECK",
           "[!shouldfail][generators]" ) {
    SECTION( "section" ) {
        auto i = GENERATE( 1, 2, 3 );
        seen_check().push_back( i );
        CHECK( i != 2 );
    }
}

TEST_CASE( "Generator in nested section, failing REQUIRE",
           "[!shouldfail][generators]" ) {
    SECTION( "outer" ) {
        SECTION( "inner" ) {
            auto i = GENERATE( 1, 2, 3 );
            seen_nested().push_back( i );
            REQUIRE( i != 2 );
        }
    }
}

TEST_CASE( "Generator in subsection, failing REQUIRE in parent section",
           "[!shouldfail][generators]" ) {
    SECTION( "outer" ) {
        SECTION( "inner" ) {
            auto i = GENERATE( 1, 2, 3 );
            seen_after_subsection().push_back( i );
        }
        // Fails on every run, but the generator still has to be advanced
        REQUIRE( false );
    }
}

TEST_CASE( "Sibling sections still run after a section with a generator fails",
           "[!shouldfail][generators]" ) {
    SECTION( "first" ) {
        auto i = GENERATE( 1, 2, 3 );
        seen_siblings().push_back( i );
        REQUIRE( i != 2 );
    }
    SECTION( "second" ) {
        seen_siblings().push_back( 0 );
    }
}

TEST_CASE( "All generated values were visited", "[generators]" ) {
    CHECK( seen_require() == values_t{ 1, 2, 3 } );
    CHECK( seen_fail() == values_t{ 1, 2, 3 } );
    CHECK( seen_check() == values_t{ 1, 2, 3 } );
    CHECK( seen_nested() == values_t{ 1, 2, 3 } );
    CHECK( seen_after_subsection() == values_t{ 1, 2, 3 } );
    CHECK( seen_siblings() == values_t{ 1, 2, 3, 0 } );
}
