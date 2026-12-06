<#
.SYNOPSIS
  Scaffold a new LeetCode problem or Advent of Code day.

.EXAMPLE
  ./scripts/new.ps1 lc 42 trapping-rain-water
  ./scripts/new.ps1 aoc 2025 3            # creates aoc/2025/day03.cpp
  ./scripts/new.ps1 aoc 2025 3 -Fetch     # ...and downloads your input (needs $env:AOC_SESSION)
#>
param(
    [Parameter(Mandatory, Position = 0)][ValidateSet('lc', 'aoc')][string]$Kind,
    [Parameter(Mandatory, Position = 1)][int]$A,
    [Parameter(Position = 2)][string]$B,
    [switch]$Fetch
)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent

function Write-New($path, $content) {
    if (Test-Path $path) { Write-Host "exists: $path"; return }
    New-Item -ItemType Directory -Force (Split-Path $path) | Out-Null
    [IO.File]::WriteAllText($path, $content)
    Write-Host "created: $path"
}

if ($Kind -eq 'lc') {
    if (-not $B) { throw 'usage: new.ps1 lc <number> <slug>' }
    $file = Join-Path $root ("leetcode/{0:D4}-{1}.cpp" -f $A, $B)
    Write-New $file @"
// https://leetcode.com/problems/$B/
#include "lc.hpp"

class Solution {
public:
};

int main() {
    [[maybe_unused]] Solution s;
    // check_eq(s.method(args), expected);
    return report();
}
"@
    exit
}

$year = $A
$day = [int]$B
if (-not $day) { throw 'usage: new.ps1 aoc <year> <day> [-Fetch]' }
$name = 'day{0:D2}' -f $day
$file = Join-Path $root "aoc/$year/$name.cpp"
Write-New $file @"
// https://adventofcode.com/$year/day/$day
#include "aoc.hpp"

ll part1(const string& in) {
    auto ls = aoc::lines(in);
    return 0;
}

ll part2(const string& in) {
    auto ls = aoc::lines(in);
    return 0;
}

int main(int argc, char** argv) {
    return aoc::run(argc, argv, part1, part2, {
        // {example_input, "part1 answer" or nullopt, "part2 answer" or nullopt}
        {R"(
paste example here
)", nullopt, nullopt},
    });
}
"@

if ($Fetch) {
    if (-not $env:AOC_SESSION) { throw 'set $env:AOC_SESSION to your adventofcode.com session cookie' }
    $inputFile = Join-Path $root "aoc/$year/inputs/$name.txt"
    New-Item -ItemType Directory -Force (Split-Path $inputFile) | Out-Null
    $ua = if ($env:AOC_USER_AGENT) { $env:AOC_USER_AGENT } else { 'cpp-puzzles scripts/new.ps1' }
    Invoke-WebRequest "https://adventofcode.com/$year/day/$day/input" `
        -Headers @{ Cookie = "session=$env:AOC_SESSION" } -UserAgent $ua -OutFile $inputFile
    Write-Host "fetched: $inputFile"
}
