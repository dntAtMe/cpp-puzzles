#pragma once
// Everything a puzzle solution usually needs, plus a tiny self-check harness.

#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <climits>
#include <cmath>
#include <cstdint>
#include <deque>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <ranges>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

using ll = long long;
using ull = unsigned long long;

// ---- printing (used by check_eq failure messages) ---------------------------

// Declared up front so the container printer can find them for nested elements.
template <typename A, typename B>
ostream& operator<<(ostream& os, const pair<A, B>& p);
template <typename T>
ostream& operator<<(ostream& os, const optional<T>& o);

template <typename C>
// Strings are ranges too but already print fine. (Asking "is C printable?" here
// instead would make clang recurse into this very overload.)
  requires(ranges::range<C> && !is_convertible_v<const C&, string_view>)
ostream& operator<<(ostream& os, const C& c) {
    os << '[';
    bool first = true;
    for (const auto& x : c) {
        if (!first) os << ", ";
        os << x;
        first = false;
    }
    return os << ']';
}

template <typename A, typename B>
ostream& operator<<(ostream& os, const pair<A, B>& p) {
    return os << '(' << p.first << ", " << p.second << ')';
}

template <typename T>
ostream& operator<<(ostream& os, const optional<T>& o) {
    return o ? os << *o : os << "null";
}

// ---- self-check harness -----------------------------------------------------

namespace check_detail {
inline int passed = 0;
inline int failed = 0;
}  // namespace check_detail

#define check(expr)                                                                    \
    do {                                                                               \
        if (expr) {                                                                    \
            ++check_detail::passed;                                                    \
        } else {                                                                       \
            ++check_detail::failed;                                                    \
            cerr << __FILE__ << ':' << __LINE__ << ": FAILED check(" #expr ")\n";      \
        }                                                                              \
    } while (0)

#define check_eq(actual, expected)                                                     \
    do {                                                                               \
        auto&& check_a_ = (actual);                                                    \
        auto&& check_e_ = (expected);                                                  \
        if (check_a_ == check_e_) {                                                    \
            ++check_detail::passed;                                                    \
        } else {                                                                       \
            ++check_detail::failed;                                                    \
            cerr << __FILE__ << ':' << __LINE__ << ": FAILED " #actual "\n"            \
                 << "  expected: " << check_e_ << "\n"                                 \
                 << "  actual:   " << check_a_ << "\n";                                \
        }                                                                              \
    } while (0)

// Return value for main(): prints a summary, nonzero if anything failed.
inline int report() {
    cout << (check_detail::failed ? "FAIL" : "OK") << "  " << check_detail::passed
         << " passed, " << check_detail::failed << " failed\n";
    return check_detail::failed ? 1 : 0;
}
