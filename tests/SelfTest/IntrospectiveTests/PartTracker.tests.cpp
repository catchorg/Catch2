
//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/internal/catch_test_case_tracker.hpp>
#include <catch2/internal/catch_path_filter.hpp>

#include <stdexcept>


using namespace Catch;

namespace {
Catch::TestCaseTracking::NameAndLocationRef makeNAL( StringRef name ) {
    return Catch::TestCaseTracking::NameAndLocationRef( name, Catch::SourceLineInfo("",0) );
}
}

TEST_CASE( "Tracker" ) {

    TrackerContext ctx;
    ITracker& root = ctx.startRun();
    std::vector<PathFilter> dummyFilters;
    root.setFilters( &dummyFilters, false );
    ctx.startCycle();


    ITracker& testCase = SectionTracker::acquire( ctx, makeNAL( "Testcase" ) );
    REQUIRE( testCase.isOpen() );

    ITracker& s1 = SectionTracker::acquire( ctx, makeNAL( "S1" ) );
    REQUIRE( s1.isOpen() );

    SECTION( "successfully close one section" ) {
        s1.close();
        REQUIRE( s1.isSuccessfullyCompleted() );
        REQUIRE( testCase.isComplete() == false );

        testCase.close();
        REQUIRE( ctx.completedCycle() );
        REQUIRE( testCase.isSuccessfullyCompleted() );
    }

    SECTION( "fail one section" ) {
        s1.fail();
        REQUIRE( s1.isComplete() );
        REQUIRE( s1.isSuccessfullyCompleted() == false );
        REQUIRE( testCase.isComplete() == false );

        testCase.close();
        REQUIRE( ctx.completedCycle() );
        REQUIRE( testCase.isSuccessfullyCompleted() == false );

        SECTION( "re-enter after failed section" ) {
            ctx.startCycle();
            ITracker& testCase2 = SectionTracker::acquire( ctx, makeNAL( "Testcase" ) );
            REQUIRE( testCase2.isOpen() );

            ITracker& s1b = SectionTracker::acquire( ctx, makeNAL( "S1" ) );
            REQUIRE( s1b.isOpen() == false );

            testCase2.close();
            REQUIRE( ctx.completedCycle() );
            REQUIRE( testCase.isComplete() );
            REQUIRE( testCase.isSuccessfullyCompleted() );
        }
        SECTION( "re-enter after failed section and find next section" ) {
            ctx.startCycle();
            ITracker& testCase2 = SectionTracker::acquire( ctx, makeNAL( "Testcase" ) );
            REQUIRE( testCase2.isOpen() );

            ITracker& s1b = SectionTracker::acquire( ctx, makeNAL( "S1" ) );
            REQUIRE( s1b.isOpen() == false );

            ITracker& s2 = SectionTracker::acquire( ctx, makeNAL( "S2" ) );
            REQUIRE( s2.isOpen() );

            s2.close();
            REQUIRE( ctx.completedCycle() );

            testCase2.close();
            REQUIRE( testCase.isComplete() );
            REQUIRE( testCase.isSuccessfullyCompleted() );
        }
    }

    SECTION( "successfully close one section, then find another" ) {
        s1.close();

        ITracker& s2 = SectionTracker::acquire( ctx, makeNAL( "S2" ) );
        REQUIRE( s2.isOpen() == false );

        testCase.close();
        REQUIRE( testCase.isComplete() == false );

        SECTION( "Re-enter - skips S1 and enters S2" ) {
            ctx.startCycle();
            ITracker& testCase2 = SectionTracker::acquire( ctx, makeNAL( "Testcase" ) );
            REQUIRE( testCase2.isOpen() );

            ITracker& s1b = SectionTracker::acquire( ctx, makeNAL( "S1" ) );
            REQUIRE( s1b.isOpen() == false );

            ITracker& s2b = SectionTracker::acquire( ctx, makeNAL( "S2" ) );
            REQUIRE( s2b.isOpen() );

            REQUIRE( ctx.completedCycle() == false );

            SECTION ("Successfully close S2") {
                s2b.close();
                REQUIRE( ctx.completedCycle() );

                REQUIRE( s2b.isSuccessfullyCompleted() );
                REQUIRE( testCase2.isComplete() == false );

                testCase2.close();
                REQUIRE( testCase2.isSuccessfullyCompleted() );
            }
            SECTION ("fail S2") {
                s2b.fail();
                REQUIRE( ctx.completedCycle() );

                REQUIRE( s2b.isComplete() );
                REQUIRE( s2b.isSuccessfullyCompleted() == false );

                testCase2.close();
                REQUIRE( testCase2.isSuccessfullyCompleted() == false );

                // Need a final cycle
                ctx.startCycle();
                ITracker& testCase3 = SectionTracker::acquire( ctx, makeNAL( "Testcase" ) );
                REQUIRE( testCase3.isOpen() );

                ITracker& s1c = SectionTracker::acquire( ctx, makeNAL( "S1" ) );
                REQUIRE( s1c.isOpen() == false );

                ITracker& s2c = SectionTracker::acquire( ctx, makeNAL( "S2" ) );
                REQUIRE( s2c.isOpen() == false );

                testCase3.close();
                REQUIRE( testCase3.isSuccessfullyCompleted() );
            }
        }
    }

    SECTION( "open a nested section" ) {
        ITracker& s2 = SectionTracker::acquire( ctx, makeNAL( "S2" ) );
        REQUIRE( s2.isOpen() );

        s2.close();
        REQUIRE( s2.isComplete() );
        REQUIRE( s1.isComplete() == false );

        s1.close();
        REQUIRE( s1.isComplete() );
        REQUIRE( testCase.isComplete() == false );

        testCase.close();
        REQUIRE( testCase.isComplete() );
    }

    SECTION( "reach the end of the test case, then fail the last section" ) {
        ctx.markAsReachedEnd( s1 );
        s1.close();
        REQUIRE( s1.hasReachedEnd() );

        ITracker& s2 = SectionTracker::acquire( ctx, makeNAL( "S2" ) );
        REQUIRE( s2.isOpen() == false );

        ctx.markAsReachedEnd( testCase );
        REQUIRE( testCase.hasReachedEnd() );
        REQUIRE( s2.hasReachedEnd() == false );
        testCase.close();
        REQUIRE( testCase.isComplete() == false );

        ctx.startCycle();
        ITracker& testCase2 = SectionTracker::acquire( ctx, makeNAL( "Testcase" ) );
        REQUIRE( testCase2.isOpen() );

        ITracker& s1b = SectionTracker::acquire( ctx, makeNAL( "S1" ) );
        REQUIRE( s1b.isOpen() == false );

        ITracker& s2b = SectionTracker::acquire( ctx, makeNAL( "S2" ) );
        REQUIRE( s2b.isOpen() );

        s2b.fail();
        REQUIRE( ctx.completedCycle() );
        REQUIRE( s2b.isComplete() );
        REQUIRE( s2b.isSuccessfullyCompleted() == false );

        // All sections of the test case are known and done, so unlike in
        // "fail S2" above, there is no need for a final cycle (#2721)
        testCase2.close();
        REQUIRE( testCase2.isSuccessfullyCompleted() );
    }

    SECTION( "reach the end of a nested section, then fail its last child" ) {
        ITracker& s1_1 = SectionTracker::acquire( ctx, makeNAL( "S1-1" ) );
        REQUIRE( s1_1.isOpen() );
        ctx.markAsReachedEnd( s1_1 );
        s1_1.close();

        ITracker& s1_2 = SectionTracker::acquire( ctx, makeNAL( "S1-2" ) );
        REQUIRE( s1_2.isOpen() == false );

        ctx.markAsReachedEnd( s1 );
        s1.close();
        REQUIRE( s1.isComplete() == false );

        bool testCaseReachedEnd = false;
        SECTION( "after the test case has reached its end" ) {
            ctx.markAsReachedEnd( testCase );
            testCaseReachedEnd = true;
            REQUIRE( testCase.hasReachedEnd() );
        }
        SECTION( "while the test case has not reached its end" ) {
            // e.g. because an assertion after S1 failed
            REQUIRE( testCase.hasReachedEnd() == false );
        }
        testCase.close();
        REQUIRE( testCase.isComplete() == false );

        ctx.startCycle();
        ITracker& testCase2 = SectionTracker::acquire( ctx, makeNAL( "Testcase" ) );
        ITracker& s1b = SectionTracker::acquire( ctx, makeNAL( "S1" ) );
        REQUIRE( s1b.isOpen() );
        ITracker& s1_1b = SectionTracker::acquire( ctx, makeNAL( "S1-1" ) );
        REQUIRE( s1_1b.isOpen() == false );
        ITracker& s1_2b = SectionTracker::acquire( ctx, makeNAL( "S1-2" ) );
        REQUIRE( s1_2b.isOpen() );

        s1_2b.fail();
        // The failure unwinds through S1 and the test case, closing them
        s1b.close();
        testCase2.close();

        // If the code after S1 has never run until the end, there might be
        // more sections after S1, so S1 has to be entered again to find them.
        REQUIRE( s1b.isSuccessfullyCompleted() == testCaseReachedEnd );
        REQUIRE( testCase2.isSuccessfullyCompleted() == testCaseReachedEnd );
    }
}

static bool previouslyRun = false;
static bool previouslyRunNested = false;

TEST_CASE( "#1394", "[.][approvals][tracker]" ) {
    // -- Don't re-run after specified section is done
    REQUIRE(previouslyRun == false);

    SECTION( "RunSection" ) {
        previouslyRun = true;
    }
    SECTION( "SkipSection" ) {
        // cause an error if this section is called because it shouldn't be
        REQUIRE(1 == 0);
    }
}

TEST_CASE( "#1394 nested", "[.][approvals][tracker]" ) {
    REQUIRE(previouslyRunNested == false);

    SECTION( "NestedRunSection" ) {
        SECTION( "s1" ) {
            previouslyRunNested = true;
        }
    }
    SECTION( "NestedSkipSection" ) {
        // cause an error if this section is called because it shouldn't be
        REQUIRE(1 == 0);
    }
}

// Selecting a "not last" section inside a test case via -c "section" would
// previously only run the first subsection, instead of running all of them.
// This allows us to check that `"#1670 regression check" -c A` leads to
// 2 successful assertions.
TEST_CASE("#1670 regression check", "[.approvals][tracker]") {
    SECTION("A") {
        SECTION("1") SUCCEED();
        SECTION("2") SUCCEED();
    }
    SECTION("B") {
        SECTION("1") SUCCEED();
        SECTION("2") SUCCEED();
    }
}

// #1938 required a rework on how generator tracking works, so that `GENERATE`
// supports being sandwiched between two `SECTION`s. The following tests check
// various other scenarios through checking output in approval tests.
TEST_CASE("#1938 - GENERATE after a section", "[.][regression][generators]") {
    SECTION("A") {
        SUCCEED("A");
    }
    auto m = GENERATE(1, 2, 3);
    SECTION("B") {
        REQUIRE(m);
    }
}

TEST_CASE("#1938 - flat generate", "[.][regression][generators]") {
    auto m = GENERATE(1, 2, 3);
    REQUIRE(m);
}

TEST_CASE("#1938 - nested generate", "[.][regression][generators]") {
    auto m = GENERATE(1, 2, 3);
    auto n = GENERATE(1, 2, 3);
    REQUIRE(m);
    REQUIRE(n);
}

TEST_CASE("#1938 - mixed sections and generates", "[.][regression][generators]") {
    auto i = GENERATE(1, 2);
    SECTION("A") {
        SUCCEED("A");
    }
    auto j = GENERATE(3, 4);
    SECTION("B") {
        SUCCEED("B");
    }
    auto k = GENERATE(5, 6);
    CAPTURE(i, j, k);
    SUCCEED();
}

TEST_CASE("#1938 - Section followed by flat generate", "[.][regression][generators]") {
    SECTION("A") {
        REQUIRE(1);
    }
    auto m = GENERATE(2, 3);
    REQUIRE(m);
}

// #2721: Leaving the last section irregularly (`SKIP`, `REQUIRE`, exception)
// used to cause Catch2 to enter the test case once more, without entering
// any section, to check whether there are more sections after it. This is
// unnecessary when the code after the section has already run until its end
// in an earlier run, because then all sections after it are already known.
//
// The following tests fail if the test case is entered without entering
// any of its leaf sections.
TEST_CASE( "#2721 - skipping the last section does not run the test case again",
           "[tracker][regression][skipping][approvals]" ) {
    int foo = 0;
    SECTION( "1" ) {
        foo = 1;
        SUCCEED();
    }
    SECTION( "2" ) { SKIP(); }
    REQUIRE( foo != 0 );
}

TEST_CASE( "#2721 - skipping the last nested section does not run the test case again",
           "[tracker][regression][skipping][approvals]" ) {
    int entered = 0;
    SECTION( "A" ) {
        ++entered;
        SUCCEED();
    }
    SECTION( "B" ) {
        SECTION( "B1" ) {
            ++entered;
            SUCCEED();
        }
        SECTION( "B2" ) { SKIP(); }
        REQUIRE( entered == 1 );
    }
    REQUIRE( entered == 1 );
}

TEST_CASE( "#2721 - skipping the last dynamic section does not run the test case again",
           "[tracker][regression][skipping][approvals]" ) {
    int entered = 0;
    for ( int i = 0; i < 3; ++i ) {
        DYNAMIC_SECTION( "i = " << i ) {
            ++entered;
            if ( i == 2 ) { SKIP(); }
            SUCCEED();
        }
    }
    REQUIRE( entered == 1 );
}

TEST_CASE( "#2721 - skipping the last section after a generator does not run the test case again",
           "[tracker][regression][skipping][generators][approvals]" ) {
    auto i = GENERATE( 1, 2 );
    CAPTURE( i );
    int entered = 0;
    SECTION( "A" ) {
        ++entered;
        SUCCEED();
    }
    SECTION( "B" ) { SKIP(); }
    REQUIRE( entered == 1 );
}

TEST_CASE( "#2721 - skipping the last section after a generator in a section does not run the test case again",
           "[tracker][regression][skipping][generators][approvals]" ) {
    int entered = 0;
    SECTION( "A" ) {
        auto i = GENERATE( 1, 2 );
        CAPTURE( i );
        SECTION( "A1" ) {
            ++entered;
            SUCCEED();
        }
        SECTION( "A2" ) { SKIP(); }
        REQUIRE( entered == 1 );
    }
    REQUIRE( entered == 1 );
}

TEST_CASE( "#2721 - an exception leaving the last section does not run the test case again",
           "[tracker][regression][!throws][approvals]" ) {
    int entered = 0;
    SECTION( "A" ) {
        ++entered;
        SUCCEED();
    }
    try {
        SECTION( "B" ) {
            ++entered;
            SUCCEED();
            throw std::runtime_error( "leaves section B early" );
        }
    } catch ( std::runtime_error const& ) {}
    REQUIRE( entered == 1 );
}

// The following tests check cases where the test case has to be run again,
// because some of its sections have not been discovered yet. Section "Q"
// fails if section "P" completes without the inner section that can only be
// found by running "P" again.
TEST_CASE( "#2721 - sections skipped over by a caught exception are still run",
           "[tracker][regression][!throws][approvals]" ) {
    static bool cEntered = false;
    SECTION( "P" ) {
        // The exception from "A" skips over "B" and "C", and the exception
        // from "B" skips over "C", even though both exceptions are caught.
        try {
            SECTION( "A" ) {
                SUCCEED();
                throw std::runtime_error( "leaves section A early" );
            }
            SECTION( "B" ) {
                SUCCEED();
                throw std::runtime_error( "leaves section B early" );
            }
            SECTION( "C" ) {
                cEntered = true;
                SUCCEED();
            }
        } catch ( std::runtime_error const& ) {}
    }
    SECTION( "Q" ) { REQUIRE( cEntered ); }
}

TEST_CASE( "#2721 - sections that exist only for later generator elements are still run",
           "[tracker][regression][skipping][generators][approvals]" ) {
    static bool bEntered = false;
    SECTION( "P" ) {
        auto i = GENERATE( 1, 2 );
        CAPTURE( i );
        SECTION( "A" ) {
            if ( i == 2 ) { SKIP(); }
            SUCCEED();
        }
        if ( i == 2 ) {
            SECTION( "B" ) {
                bEntered = true;
                SUCCEED();
            }
        }
    }
    SECTION( "Q" ) { REQUIRE( bEntered ); }
}

TEST_CASE( "#2721 - failing the last section does not run the test case again",
           "[tracker][regression][!shouldfail][approvals]" ) {
    int entered = 0;
    SECTION( "A" ) { ++entered; SUCCEED(); }
    SECTION( "B" ) { REQUIRE( false ); }
    CHECK( entered == 1 );
}

TEST_CASE( "#2721 - an unexpected exception in the last section does not run the test case again",
           "[tracker][regression][!shouldfail][!throws][approvals]" ) {
    int entered = 0;
    SECTION( "A" ) { ++entered; SUCCEED(); }
    SECTION( "B" ) { throw std::runtime_error( "unexpected" ); }
    CHECK( entered == 1 );
}

TEST_CASE( "#2721 - skipping the only section has to run the test case again",
           "[tracker][regression][skipping][approvals]" ) {
    static int tailRuns = 0;
    SECTION( "A" ) { SKIP(); }
    // The code after "A" has never run, so there might be more sections
    // here. The only way to find out is entering the test case again.
    ++tailRuns;
    REQUIRE( tailRuns == 1 );
}

TEST_CASE( "#2721 - sections after code that never ran until the end are still run",
           "[tracker][regression][skipping][approvals]" ) {
    static bool bEntered = false;
    int x = 0;
    SECTION( "A" ) {
        SECTION( "A1" ) {
            x = 1;
            SUCCEED( "A1" );
        }
        SECTION( "A2" ) { SKIP(); }
    }
    // When "A2" is skipped, "A" has already run until its end, but the rest
    // of the test case has not, because it is skipped after entering "A1".
    if ( x == 1 ) { SKIP(); }
    SECTION( "B" ) {
        bEntered = true;
        SUCCEED( "B" );
    }
    SECTION( "C" ) { REQUIRE( bEntered ); }
}
