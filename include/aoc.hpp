#pragma once
// Advent of Code helpers: input parsing plus a runner shared by every day.

#include <fstream>
#include <regex>

#include "common.hpp"

namespace aoc {

inline string read_file(const string& path) {
    ifstream f(path, ios::binary);
    if (!f) throw runtime_error("cannot open " + path);
    stringstream ss;
    ss << f.rdbuf();
    string s = ss.str();
    erase(s, '\r');
    return s;
}

inline vector<string> split(string_view s, string_view delim) {
    vector<string> out;
    size_t start = 0;
    while (true) {
        size_t pos = s.find(delim, start);
        out.emplace_back(s.substr(start, pos - start));
        if (pos == string_view::npos) break;
        start = pos + delim.size();
    }
    return out;
}

// Lines without the trailing empty one a final newline would produce.
inline vector<string> lines(string_view s) {
    auto out = split(s, "\n");
    while (!out.empty() && out.back().empty()) out.pop_back();
    return out;
}

// Paragraphs separated by blank lines.
inline vector<string> blocks(string_view s) {
    auto out = split(s, "\n\n");
    while (!out.empty() && out.back().find_first_not_of('\n') == string::npos) out.pop_back();
    return out;
}

// All integers in a string, signs included: "x=-3, y=14" -> {-3, 14}.
inline vector<ll> ints(string_view s) {
    vector<ll> out;
    static const regex re(R"(-?\d+)");
    string str(s);
    for (auto it = sregex_iterator(str.begin(), str.end(), re); it != sregex_iterator(); ++it)
        out.push_back(stoll(it->str()));
    return out;
}

inline vector<string> grid(string_view s) { return lines(s); }

constexpr array<pair<int, int>, 4> DIRS4{{{-1, 0}, {0, 1}, {1, 0}, {0, -1}}};
constexpr array<pair<int, int>, 8> DIRS8{
    {{-1, 0}, {-1, 1}, {0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, -1}}};

template <typename T>
string to_str(const T& v) {
    ostringstream os;
    os << v;
    return os.str();
}

struct Example {
    string_view input;
    optional<string> part1;  // nullopt = not checked yet
    optional<string> part2;
};

// main() for a day:
//   dayNN              -> solve aoc/<year>/inputs/dayNN.txt
//   dayNN <file>       -> solve <file>
//   dayNN --example    -> check examples only (what ctest runs)
template <typename P1, typename P2>
int run(int argc, char** argv, P1 part1, P2 part2, const vector<Example>& examples) {
    string arg = argc > 1 ? argv[1] : "";

    for (size_t i = 0; i < examples.size(); ++i) {
        const auto& ex = examples[i];
        string in(ex.input);
        if (!in.empty() && in.front() == '\n') in.erase(0, 1);  // allow R"(\n...)"
        if (ex.part1) check_eq(to_str(part1(in)), *ex.part1);
        if (ex.part2) check_eq(to_str(part2(in)), *ex.part2);
    }
    if (arg == "--example") return report();
    if (check_detail::failed) {
        cerr << "example checks failed, not running real input\n";
        return 1;
    }

    string path = arg.empty() ? AOC_INPUT : arg;
    string input;
    try {
        input = read_file(path);
    } catch (const exception& e) {
        cerr << e.what() << "\n(run scripts/new.ps1 -Fetch, or save your input there)\n";
        return 1;
    }
    cout << "part 1: " << part1(input) << '\n';
    cout << "part 2: " << part2(input) << '\n';
    return 0;
}

}  // namespace aoc
