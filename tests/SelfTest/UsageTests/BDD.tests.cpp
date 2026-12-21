
//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_template_test_macros.hpp>

#include <tuple>
#include <vector>

namespace {

    static bool itDoesThis() { return true; }

    static bool itDoesThat() { return true; }

    // a trivial fixture example to support SCENARIO_METHOD tests
    struct Fixture {
        Fixture(): d_counter( 0 ) {}

        int counter() { return d_counter++; }

        int d_counter;
    };

    // a trivial templated fixture to support TEMPLATE_SCENARIO_METHOD tests
    template <typename T>
    struct TemplateFixture {
        T m_a{};
    };

    // a trivial templated fixture to support TEMPLATE_SCENARIO_METHOD_SIG
    // tests
    template <typename T, int V>
    struct TemplateSigFixture {
        T m_a{};
        int size() const { return V; }
    };

}


SCENARIO("Do that thing with the thing", "[Tags]") {
    GIVEN("This stuff exists") {
        // make stuff exist
        AND_GIVEN("And some assumption") {
            // Validate assumption
            WHEN("I do this") {
                // do this
                THEN("it should do this") {
                    REQUIRE(itDoesThis());
                    AND_THEN("do that") {
                        REQUIRE(itDoesThat());
                    }
                }
            }
        }
    }
}

SCENARIO( "Vector resizing affects size and capacity",
          "[vector][bdd][size][capacity]" ) {
    GIVEN( "an empty vector" ) {
        std::vector<int> v;
        REQUIRE( v.size() == 0 );

        WHEN( "it is made larger" ) {
            v.resize( 10 );
            THEN( "the size and capacity go up" ) {
                REQUIRE( v.size() == 10 );
                REQUIRE( v.capacity() >= 10 );

                AND_WHEN( "it is made smaller again" ) {
                    v.resize( 5 );
                    THEN(
                        "the size goes down but the capacity stays the same" ) {
                        REQUIRE( v.size() == 5 );
                        REQUIRE( v.capacity() >= 10 );
                    }
                }
            }
        }

        WHEN( "we reserve more space" ) {
            v.reserve( 10 );
            THEN( "The capacity is increased but the size remains the same" ) {
                REQUIRE( v.capacity() >= 10 );
                REQUIRE( v.size() == 0 );
            }
        }
    }
}

SCENARIO("This is a really long scenario name to see how the list command deals with wrapping",
         "[very long tags][lots][long][tags][verbose]"
                 "[one very long tag name that should cause line wrapping writing out using the list command]"
                 "[anotherReallyLongTagNameButThisOneHasNoObviousWrapPointsSoShouldSplitWithinAWordUsingADashCharacter]") {
    GIVEN("A section name that is so long that it cannot fit in a single console width") {
        WHEN("The test headers are printed as part of the normal running of the scenario") {
            THEN("The, deliberately very long and overly verbose (you see what I did there?) section names must wrap, along with an indent") {
                SUCCEED("boo!");
            }
        }
    }
}

SCENARIO_METHOD(Fixture,
                "BDD tests requiring Fixtures to provide commonly-accessed data or methods",
                "[bdd][fixtures]") {
    const int before(counter());
    GIVEN("No operations precede me") {
        REQUIRE(before == 0);
        WHEN("We get the count") {
            const int after(counter());
            THEN("Subsequently values are higher") {
                REQUIRE(after > before);
            }
        }
    }
}

TEMPLATE_SCENARIO( "Template BDD scenario",
                   "[bdd][template]",
                   int,
                   float ) {
    GIVEN( "An empty vector" ) {
        std::vector<TestType> v;
        REQUIRE( v.empty() );
        WHEN( "an element is added" ) {
            v.push_back( TestType{} );
            THEN( "the size increases" ) { REQUIRE( v.size() == 1u ); }
        }
    }
}

TEMPLATE_SCENARIO_SIG( "Template BDD scenario with signature",
                       "[bdd][template]",
                       ( ( typename T, int V ), T, V ),
                       ( int, 1 ),
                       ( float, 2 ) ) {
    GIVEN( "A value parameter" ) {
        THEN( "it is positive" ) { REQUIRE( V > 0 ); }
    }
}

TEMPLATE_SCENARIO_METHOD( TemplateFixture,
                          "Template BDD scenario with fixture",
                          "[bdd][template][fixtures]",
                          int,
                          char ) {
    GIVEN( "A default constructed fixture" ) {
        THEN( "its member is value-initialized" ) {
            REQUIRE( this->m_a == TestType() );
        }
    }
}

TEMPLATE_SCENARIO_METHOD_SIG( TemplateSigFixture,
                              "Template BDD scenario with fixture and signature",
                              "[bdd][template][fixtures]",
                              ( ( typename T, int V ), T, V ),
                              ( int, 1 ),
                              ( float, 3 ) ) {
    GIVEN( "A fixture with a value parameter" ) {
        THEN( "the value parameter is accessible" ) {
            REQUIRE( this->size() == V );
        }
    }
}

TEMPLATE_PRODUCT_SCENARIO( "Template product BDD scenario",
                           "[bdd][template][product]",
                           ( std::vector ),
                           ( int, float ) ) {
    GIVEN( "An empty container" ) {
        TestType container;
        WHEN( "an element is added" ) {
            container.push_back( typename TestType::value_type{} );
            THEN( "the size increases" ) { REQUIRE( container.size() == 1u ); }
        }
    }
}

using TemplateListScenarioTypes = std::tuple<int, char>;
TEMPLATE_LIST_SCENARIO( "Template list BDD scenario",
                        "[bdd][template][list]",
                        TemplateListScenarioTypes ) {
    GIVEN( "A type from the list" ) {
        THEN( "it is at least a byte" ) {
            REQUIRE( sizeof( TestType ) > 0u );
        }
    }
}
