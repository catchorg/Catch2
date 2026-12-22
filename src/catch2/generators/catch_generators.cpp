
//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0

#include <catch2/generators/catch_generators.hpp>
#include <catch2/interfaces/catch_interfaces_capture.hpp>
#include <catch2/internal/catch_assertion_handler.hpp>
#include <catch2/internal/catch_result_type.hpp>

namespace Catch {

    IGeneratorTracker::~IGeneratorTracker() = default;

namespace Generators {

    namespace {
        // Set while a generator expression is being evaluated, so that
        // a `GENERATE` nested inside another one's arguments can be detected
        bool g_evaluatingGeneratorExpression = false;
    } // namespace

    namespace Detail {
        GeneratorExpressionGuard::GeneratorExpressionGuard(
            SourceLineInfo const& lineInfo ):
            m_previous( g_evaluatingGeneratorExpression ) {
            if ( m_previous ) {
                AssertionHandler handler( "GENERATE"_catch_sr,
                                          lineInfo,
                                          StringRef(),
                                          ResultDisposition::Normal );
                handler.handleMessage(
                    ResultWas::ExplicitFailure,
                    "GENERATE cannot be nested inside another GENERATE's "
                    "arguments (nested generators are not supported)" );
                handler.complete();
            }
            g_evaluatingGeneratorExpression = true;
        }
        GeneratorExpressionGuard::~GeneratorExpressionGuard() {
            g_evaluatingGeneratorExpression = m_previous;
        }
    } // namespace Detail

    GeneratorUntypedBase::~GeneratorUntypedBase() = default;

    IGeneratorTracker* acquireGeneratorTracker(StringRef generatorName, SourceLineInfo const& lineInfo ) {
        return getResultCapture().acquireGeneratorTracker( generatorName, lineInfo );
    }

    IGeneratorTracker* createGeneratorTracker( StringRef generatorName,
                                 SourceLineInfo lineInfo,
                                 GeneratorBasePtr&& generator ) {
        return getResultCapture().createGeneratorTracker(
            generatorName, lineInfo, CATCH_MOVE( generator ) );
    }

} // namespace Generators
} // namespace Catch
