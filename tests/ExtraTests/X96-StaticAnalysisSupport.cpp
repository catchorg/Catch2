//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0

/**\file
 * Checks that with static analysis support enabled, the compiler (and thus
 * static analyzers that use the same control flow graph, e.g. clang-tidy's
 * `bugprone-unchecked-optional-access`) can see that a failed `REQUIRE`
 * does not fall through to the code after it.
 *
 * Static analysis mode is not meant to be runnable, so this file is only
 * compiled, never linked. The test is that a non-void function ending in an
 * always-failing `REQUIRE` compiles without "control reaches end of non-void
 * function" diagnostics, which are turned into errors for this target.
 *
 * When compiled with `CATCH_CONFIG_PREFIX_ALL`, the `CATCH_` prefixed
 * variants are checked instead.
 */

#if !defined( CATCH_CONFIG_EXPERIMENTAL_STATIC_ANALYSIS_SUPPORT )
#    define CATCH_CONFIG_EXPERIMENTAL_STATIC_ANALYSIS_SUPPORT
#endif

#include <catch2/catch_test_macros.hpp>

#include <memory>

#if defined( CATCH_CONFIG_PREFIX_ALL )
#    define SA_REQUIRE CATCH_REQUIRE
#    define SA_REQUIRE_FALSE CATCH_REQUIRE_FALSE
#    define SA_CHECK CATCH_CHECK
#else
#    define SA_REQUIRE REQUIRE
#    define SA_REQUIRE_FALSE REQUIRE_FALSE
#    define SA_CHECK CHECK
#endif

#if defined( CATCH_CPP17_OR_GREATER )
#    include <optional>
#endif

namespace {

    // The analyzer must know that a failed REQUIRE does not continue past
    // the assertion, so these functions never "fall off" their end.
    int require_false_does_not_fall_through() { SA_REQUIRE( false ); }

    int require_false_with_comparison_does_not_fall_through() {
        SA_REQUIRE( 1 == 2 );
    }

    int require_false_false_does_not_fall_through() {
        SA_REQUIRE_FALSE( true );
    }

    int require_false_false_with_comparison_does_not_fall_through() {
        SA_REQUIRE_FALSE( 1 == 1 );
    }

    // The macros must remain usable as a single statement.
    void requires_are_single_statements( bool b ) {
        if ( b )
            SA_REQUIRE( b );
        else
            SA_REQUIRE_FALSE( b );
    }

    // Common argument types must still compile in this mode.
    void various_argument_types() {
        int i = 1;
        int* ptr = &i;
        SA_REQUIRE( ptr );
        SA_REQUIRE( *ptr == 1 );
        SA_REQUIRE_FALSE( *ptr == 2 );

        std::unique_ptr<int> uptr( new int( 2 ) );
        SA_REQUIRE( uptr );
        SA_CHECK( *uptr == 2 );
    }

#if defined( CATCH_CPP17_OR_GREATER )
    // The pattern from issue #3170: after `REQUIRE(opt)` the access is safe
    // and should not be flagged by bugprone-unchecked-optional-access.
    void issue_3170_optional_access() {
        std::optional<int> opt( 42 );
        SA_REQUIRE( opt );
        SA_CHECK( *opt == 42 );
    }
#endif

} // namespace

// Use the functions so that they are not reported as unused.
int static_analysis_support_use_all( bool b );
int static_analysis_support_use_all( bool b ) {
    requires_are_single_statements( b );
    various_argument_types();
#if defined( CATCH_CPP17_OR_GREATER )
    issue_3170_optional_access();
#endif
    return require_false_does_not_fall_through() +
           require_false_with_comparison_does_not_fall_through() +
           require_false_false_does_not_fall_through() +
           require_false_false_with_comparison_does_not_fall_through();
}
