
//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0

#include <catch2/catch_session.hpp>
#include <catch2/interfaces/catch_interfaces_registry_hub.hpp>
#include <catch2/internal/catch_leak_detector.hpp>

#include <cstdlib>
#include <new>

namespace {
    bool failAllocations = false;
    std::size_t allocationAttempts = 0;

    bool cleanupDoesNotAllocate() {
        allocationAttempts = 0;
        failAllocations = true;
        {
            Catch::LeakDetector detector;
        }
        Catch::cleanUp();
        failAllocations = false;
        return allocationAttempts == 0;
    }
} // namespace

void* operator new( std::size_t size ) {
    if ( failAllocations ) {
        ++allocationAttempts;
        throw std::bad_alloc{};
    }
    if ( auto* memory = std::malloc( size == 0 ? 1 : size ) ) {
        return memory;
    }
    throw std::bad_alloc{};
}

void operator delete( void* memory ) noexcept {
    std::free( memory );
}

void operator delete( void* memory, std::size_t ) noexcept {
    std::free( memory );
}

int main() {
    // No singletons have been registered yet.
    if ( !cleanupDoesNotAllocate() ) {
        return 1;
    }

    // Session registers singletons and cleans them up in its destructor.
    {
        Catch::Session session;
    }

    // Catch2WithMain destroys its LeakDetector after destroying the Session.
    if ( !cleanupDoesNotAllocate() ) {
        return 2;
    }
    return 0;
}
