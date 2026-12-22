
//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0
#ifndef CATCH_MATCHERS_CONTAINER_PROPERTIES_HPP_INCLUDED
#define CATCH_MATCHERS_CONTAINER_PROPERTIES_HPP_INCLUDED

#include <catch2/matchers/catch_matchers_templated.hpp>
#include <catch2/internal/catch_container_nonmembers.hpp>
#include <catch2/internal/catch_move_and_forward.hpp>
#include <catch2/internal/catch_preprocessor.hpp>

#include <iterator>

namespace Catch {
    namespace Detail {
        namespace RangeProperties {
#if defined( CATCH_CONFIG_POLYFILL_NONMEMBER_CONTAINER_ACCESS )
            using Catch::Detail::empty;
            using Catch::Detail::size;
#else
            using std::empty;
            using std::size;
#endif
            using std::begin;
            using std::end;

            template <typename RangeLike>
            constexpr auto range_empty( RangeLike& rng, priority_tag<1> )
                -> decltype( empty( rng ) ) {
                return empty( rng );
            }
            // Fallback for ranges that provide neither (const-callable)
            // `empty` nor ADL-found `empty`, e.g. ranges that can only be
            // iterated through a non-const reference.
            template <typename RangeLike>
            constexpr auto range_empty( RangeLike& rng, priority_tag<0> )
                -> decltype( void( begin( rng ) != end( rng ) ), bool() ) {
                return !( begin( rng ) != end( rng ) );
            }

            template <typename RangeLike>
            constexpr auto range_size( RangeLike& rng, priority_tag<1> )
                -> decltype( size( rng ) ) {
                return size( rng );
            }
            // Fallback for ranges without `size`, which counts the elements.
            template <typename RangeLike>
            constexpr auto range_size( RangeLike& rng, priority_tag<0> )
                -> decltype( void( begin( rng ) != end( rng ) ),
                             std::size_t() ) {
                std::size_t count = 0;
                const auto last = end( rng );
                for ( auto it = begin( rng ); it != last; ++it ) { ++count; }
                return count;
            }
        } // end namespace RangeProperties
    } // end namespace Detail

    namespace Matchers {

        class IsEmptyMatcher final : public MatcherGenericBase {
        public:
            template <typename RangeLike>
            constexpr bool match(RangeLike&& rng) const {
                return Catch::Detail::RangeProperties::range_empty(
                    rng, Catch::Detail::priority_tag<1>{} );
            }

            std::string describe() const override;
        };

        class HasSizeMatcher final : public MatcherGenericBase {
            std::size_t m_target_size;
        public:
            constexpr explicit HasSizeMatcher(std::size_t target_size):
                m_target_size(target_size)
            {}

            template <typename RangeLike>
            constexpr bool match(RangeLike&& rng) const {
                return Catch::Detail::RangeProperties::range_size(
                           rng, Catch::Detail::priority_tag<1>{} ) == m_target_size;
            }

            std::string describe() const override;
        };

        template <typename Matcher>
        class SizeMatchesMatcher final : public MatcherGenericBase {
            Matcher m_matcher;
        public:
            constexpr explicit SizeMatchesMatcher(Matcher m):
                m_matcher(CATCH_MOVE(m))
            {}

            template <typename RangeLike>
            constexpr bool match(RangeLike&& rng) const {
                return m_matcher.match( Catch::Detail::RangeProperties::range_size(
                    rng, Catch::Detail::priority_tag<1>{} ) );
            }

            std::string describe() const override {
                return "size matches " + m_matcher.describe();
            }
        };


        //! Creates a matcher that accepts empty ranges/containers
        inline CATCH_DESTRUCTOR_CONSTEXPR IsEmptyMatcher IsEmpty() { return {}; }
        //! Creates a matcher that accepts ranges/containers with specific size
        inline CATCH_DESTRUCTOR_CONSTEXPR HasSizeMatcher SizeIs( std::size_t sz ) {
            return HasSizeMatcher{ sz };
        }
        template <typename Matcher>
        constexpr std::enable_if_t<Detail::is_matcher_v<Matcher>,
        SizeMatchesMatcher<Matcher>> SizeIs(Matcher&& m) {
            return SizeMatchesMatcher<Matcher>{CATCH_FORWARD(m)};
        }

    } // end namespace Matchers
} // end namespace Catch

#endif // CATCH_MATCHERS_CONTAINER_PROPERTIES_HPP_INCLUDED
