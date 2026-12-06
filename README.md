# cpp-puzzles

LeetCode and Advent of Code solutions in C++20. Every solution is its own
executable that checks itself; CMake picks new files up automatically.

```
include/
  common.hpp   std headers, ll, check()/check_eq()/report(), container printing
  lc.hpp       ListNode, TreeNode, make_list, make_tree, to_vector, to_level_order
  aoc.hpp      read_file, lines, blocks, split, ints, DIRS4/DIRS8, aoc::run
leetcode/      NNNN-slug.cpp
aoc/<year>/    dayNN.cpp   (inputs/ is gitignored)
scripts/new.ps1
```

C++ refresher for puzzle work (containers, algorithms, patterns, gotchas):
[docs/cpp-algo-cheatsheet.md](docs/cpp-algo-cheatsheet.md).

## Build & test

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Run one: `ctest --test-dir build -C Release -R two-sum` (or run the exe directly).

## New problem

```powershell
./scripts/new.ps1 lc 42 trapping-rain-water
./scripts/new.ps1 aoc 2025 3 -Fetch   # needs $env:AOC_SESSION (your session cookie)
```

New files are picked up by the next `cmake --build build`. After deleting or
renaming a file, re-run `cmake -S . -B build` first (the Visual Studio
generator tries to build the stale target before re-globbing).

## LeetCode

Paste the `Solution` class, then assert in `main`:

```cpp
check_eq(s.maxDepth(make_tree({3, 9, 20, null, null, 15, 7})), 3);
return report();
```

## Advent of Code

Write `part1`/`part2` taking the whole input as a string, list examples with
expected answers in `main`. The exe:

- `dayNN` — checks examples, then solves `aoc/<year>/inputs/dayNN.txt`
- `dayNN path.txt` — checks examples, then solves another file
- `dayNN --example` — examples only (what ctest and CI run)
