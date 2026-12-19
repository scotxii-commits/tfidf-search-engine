#!/usr/bin/env bash
# Ranking tests: a known query must rank the expected document first.
set -euo pipefail
cd "$(dirname "$0")"

g++ -std=c++17 -O2 -Wall -Wextra -o search_engine main.cpp

assert_first() {
    local query="$1" expected="$2"
    local first
    first="$(./search_engine sample_docs "$query" | grep -E '^  1\.' || true)"
    if [[ "$first" != *"$expected"* ]]; then
        echo "FAIL: query '$query' expected $expected first, got: $first"
        exit 1
    fi
    echo "PASS: '$query' -> $expected"
}

assert_first "espresso coffee brewing" "coffee.txt"
assert_first "python automation script" "python-automation.txt"
assert_first "fusion reactor energy" "space.txt"
assert_first "tomato sauce cooking" "cooking.txt"
assert_first "football striker goalkeeper" "football.txt"

# Unknown terms must return no results, not crash.
./search_engine sample_docs "zzzzqqqq" | grep -q "No documents matched"
echo "PASS: unknown query returns no results"

echo "ALL SEARCH TESTS PASSED"
