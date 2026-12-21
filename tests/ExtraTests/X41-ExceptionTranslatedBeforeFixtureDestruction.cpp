//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0

/**\file
 * Checks that an exception escaping a fixture-based test case is translated
 * into a message (via `what()` or a registered translator) while the
 * fixture is still alive, as exceptions can refer to fixture-owned state.
 *
 * Each exception's message reports whether the fixture was alive at the
 * time it was retrieved, and the CMake test checks the reported message.
 */

#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_translate_exception.hpp>

#include <exception>
#include <string>

namespace {
    static bool fixture_alive = false;

    const char* fixture_state() {
        return fixture_alive ? "fixture alive" : "fixture destroyed";
    }

    struct Fixture {
        Fixture() { fixture_alive = true; }
        ~Fixture() { fixture_alive = false; }
    };

    template <typename T>
    struct TemplatedFixture {
        TemplatedFixture() { fixture_alive = true; }
        ~TemplatedFixture() { fixture_alive = false; }
    };

    struct ErrorUsingFixture : std::exception {
        const char* what() const noexcept override { return fixture_state(); }
    };

    // Not derived from std::exception, so it has to go through the
    // registered translator.
    struct CustomErrorUsingFixture {};
} // namespace

CATCH_TRANSLATE_EXCEPTION( CustomErrorUsingFixture const& ) {
    return fixture_state();
}

TEST_CASE_METHOD( Fixture, "std exception from test case method" ) {
    throw ErrorUsingFixture();
}

TEST_CASE_METHOD( Fixture, "custom exception from test case method" ) {
    throw CustomErrorUsingFixture();
}

TEST_CASE_METHOD( Fixture, "std exception from section in test case method" ) {
    SECTION( "some section" ) { throw ErrorUsingFixture(); }
}

TEMPLATE_TEST_CASE_METHOD( TemplatedFixture,
                           "std exception from template test case method",
                           "",
                           int ) {
    throw ErrorUsingFixture();
}
