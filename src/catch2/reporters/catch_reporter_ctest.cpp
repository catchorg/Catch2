//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0

#include <catch2/catch_test_case_info.hpp>
#include <catch2/interfaces/catch_interfaces_registry_hub.hpp>
#include <catch2/internal/catch_test_spec_parser.hpp>
#include <catch2/reporters/catch_reporter_ctest.hpp>
#include <catch2/reporters/catch_reporter_helpers.hpp>

#include <sstream>
#include <string>

namespace Catch {
    namespace {
        std::string serializeTestName( std::string const& name ) {
            // Parse a quoted test name, escaping the two characters that are
            // meaningful inside Catch2's quoted-name syntax. Streaming the
            // resulting TestSpec then guarantees the filter is round-trippable
            // according to Catch2's own parser and serializer.
            std::string filter = "\"";
            for ( char c : name ) {
                if ( c == '\\' || c == ',' || c == '"' ) {
                    filter += '\\';
                }
                filter += c;
            }
            filter += '"';

            TestSpecParser parser{ getRegistryHub().getTagAliasRegistry() };
            std::ostringstream serialized;
            serialized << parser.parse( filter ).testSpec();
            return serialized.str();
        }

        void writeTag( std::ostream& out, StringRef tag ) {
            for ( char c : tag ) {
                // CTest uses semicolons to separate LABELS. Escape embedded
                // semicolons so that a tag remains a single label.
                if ( c == ';' ) {
                    out << '\\';
                }
                out << c;
            }
        }
    } // namespace

    CTestReporter::CTestReporter( ReporterConfig&& config ):
        StreamingReporterBase( CATCH_MOVE( config ) ) {
        rejectSuperfluousConfigKeys( m_customOptions, {} );
        m_preferences.shouldReportAllAssertionStarts = false;
    }

    CTestReporter::~CTestReporter() = default;

    void CTestReporter::listTests(
        std::vector<TestCaseHandle> const& tests ) {
        for ( auto const& test : tests ) {
            auto const& info = test.getTestCaseInfo();
            m_stream << "TEST\t" << info.name << '\t'
                     << serializeTestName( info.name ) << '\t';

            bool firstTag = true;
            for ( auto const& tag : info.tags ) {
                if ( !firstTag ) {
                    m_stream << ';';
                }
                firstTag = false;
                writeTag( m_stream, tag.original );
            }
            m_stream << '\n';
        }
    }
} // namespace Catch
