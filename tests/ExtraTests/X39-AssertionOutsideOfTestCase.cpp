//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0

/**\file
 * Checks that using an assertion macro while no test case is running
 * (here from a listener's `testRunStarting`) is reported with a clear
 * error message, instead of hitting an internal assert in the reporter,
 * dereferencing a null pointer, or being silently ignored.
 *
 * Define `CATCH_X39_FAILING_ASSERTION` to use a failing assertion
 * instead of a passing one.
 */

#include <catch2/catch_test_macros.hpp>
#include <catch2/reporters/catch_reporter_event_listener.hpp>
#include <catch2/reporters/catch_reporter_registrars.hpp>

namespace {

    void helperWithAssertion() {
#if defined( CATCH_X39_FAILING_ASSERTION )
        REQUIRE( 1 == 2 );
#else
        REQUIRE( 1 == 1 );
#endif
    }

    class AssertingListener : public Catch::EventListenerBase {
    public:
        using Catch::EventListenerBase::EventListenerBase;

        void testRunStarting( Catch::TestRunInfo const& ) override {
            helperWithAssertion();
        }
    };

} // namespace

CATCH_REGISTER_LISTENER( AssertingListener )

TEST_CASE( "X39 - trivial test case" ) { SUCCEED(); }
