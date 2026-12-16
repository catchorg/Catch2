
//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0
#include <catch2/internal/catch_singletons.hpp>

#include <vector>

namespace Catch {

    namespace {
        // Does not allocate, so it is safe to use during cleanup
        static auto getSingletonsStorage() -> std::vector<ISingleton*>*& {
            static std::vector<ISingleton*>* g_singletons = nullptr;
            return g_singletons;
        }

        static auto getSingletons() -> std::vector<ISingleton*>*& {
            auto& singletons = getSingletonsStorage();
            if( !singletons )
                singletons = new std::vector<ISingleton*>();
            return singletons;
        }
    }

    ISingleton::~ISingleton() = default;

    void addSingleton(ISingleton* singleton ) {
        getSingletons()->push_back( singleton );
    }
    void cleanupSingletons() {
        // Cleanup can run more than once (e.g. from both Session and
        // LeakDetector destructors), and must not allocate when it does.
        auto& singletons = getSingletonsStorage();
        if( !singletons )
            return;
        for( auto singleton : *singletons )
            delete singleton;
        delete singletons;
        singletons = nullptr;
    }

} // namespace Catch
