//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0
#ifndef CATCH_REPORTER_CTEST_HPP_INCLUDED
#define CATCH_REPORTER_CTEST_HPP_INCLUDED

#include <catch2/reporters/catch_reporter_streaming_base.hpp>

namespace Catch {
    /**
     * Reporter that emits test discovery records for CMake's generic
     * discover_tests() command.
     */
    class CTestReporter final : public StreamingReporterBase {
    public:
        CTestReporter( ReporterConfig&& config );
        ~CTestReporter() override;

        static std::string getDescription() {
            return "Outputs test listings in a format suitable for CTest discovery";
        }

        void listTests( std::vector<TestCaseHandle> const& tests ) override;
    };
} // namespace Catch

#endif // CATCH_REPORTER_CTEST_HPP_INCLUDED
