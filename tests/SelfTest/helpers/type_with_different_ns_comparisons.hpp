
//              Copyright Catch2 Authors
// Distributed under the Boost Software License, Version 1.0.
//   (See accompanying file LICENSE.txt or copy at
//        https://www.boost.org/LICENSE_1_0.txt)

// SPDX-License-Identifier: BSL-1.0

#ifndef CATCH_TEST_HELPERS_TYPE_WITH_DIFFERENT_NS_COMPARISONS_HPP_INCLUDED
#define CATCH_TEST_HELPERS_TYPE_WITH_DIFFERENT_NS_COMPARISONS_HPP_INCLUDED

/*\file
 * Defines a type that is in a namespace, but the comparison operators
 * are in global namespace. This is wrong way to do it, but apparently
 * common enough that we want to support it (if reasonably possible).
 */

namespace some_namespace {

struct Value {
  int value;
};

} // namespace some_namespace

// **Intentionally done wrong, in global ns**
constexpr bool operator==(some_namespace::Value const &lhs,
                          some_namespace::Value const &rhs) {
  return lhs.value == rhs.value;
}

constexpr bool operator!=(some_namespace::Value const &lhs,
                          some_namespace::Value const &rhs) {
  return lhs.value != rhs.value;
}

constexpr bool operator<(some_namespace::Value const &lhs,
                         some_namespace::Value const &rhs) {
  return lhs.value < rhs.value;
}

constexpr bool operator<=(some_namespace::Value const &lhs,
                          some_namespace::Value const &rhs) {
  return lhs.value <= rhs.value;
}

constexpr bool operator>(some_namespace::Value const &lhs,
                         some_namespace::Value const &rhs) {
  return lhs.value > rhs.value;
}

constexpr bool operator>=(some_namespace::Value const &lhs,
                          some_namespace::Value const &rhs) {
  return lhs.value >= rhs.value;
}

#endif // CATCH_TEST_HELPERS_TYPE_WITH_DIFFERENT_NS_COMPARISONS_HPP_INCLUDED
