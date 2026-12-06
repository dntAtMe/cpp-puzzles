// https://adventofcode.com/2024/day/1
#include "aoc.hpp"

static pair<vector<ll>, vector<ll>> parse(const string& in) {
    vector<ll> l, r;
    for (const auto& line : aoc::lines(in)) {
        auto n = aoc::ints(line);
        l.push_back(n[0]);
        r.push_back(n[1]);
    }
    return {l, r};
}

ll part1(const string& in) {
    auto [l, r] = parse(in);
    ranges::sort(l);
    ranges::sort(r);
    ll sum = 0;
    for (size_t i = 0; i < l.size(); ++i) sum += llabs(l[i] - r[i]);
    return sum;
}

ll part2(const string& in) {
    auto [l, r] = parse(in);
    unordered_map<ll, ll> count;
    for (ll x : r) ++count[x];
    ll sum = 0;
    for (ll x : l) sum += x * count[x];
    return sum;
}

int main(int argc, char** argv) {
    return aoc::run(argc, argv, part1, part2, {
        {R"(
3   4
4   3
2   5
1   3
3   9
3   3
)", "11", "31"},
    });
}
