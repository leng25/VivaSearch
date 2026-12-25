#!/usr/bin/env bash
# Runs every algorithm cold, then warm, and prints a table of average times.
# Usage: ./scripts/benchmark.sh            (RUNS=1 ./scripts/benchmark.sh for a quick check)
set -euo pipefail
export LC_ALL=C
cd "$(dirname "$0")/.."

VEC="data/cohere-v3-wikipedia-en-scattered-1024d.docs.first1M.vec"
RUNS=${RUNS:-5}

# add new algorithms here; names must match the ones in src/main.cpp
ALGOS=(
    bruteforce_ifstream
    bruteforce_mmap
)

# evict the data file from the page cache (no sudo needed), and check that it left
drop_cache() {
    dd if="$VEC" iflag=nocache count=0 status=none
    local left
    left=$(fincore -nb -o RES "$VEC" | tr -d ' ')
    if (( left > 10000000 )); then
        echo "warning: $left bytes still cached, run is not fully cold" >&2
    fi
}

# prints the end-to-end time in ms (last field of the RESULT line)
run_once() {
    ./build/vivasearch --algo "$1" | awk '/^RESULT/ {print $4; ok=1} END {exit !ok}'
}

# average of stdin (one time per line), converted from ms to seconds
average() {
    awk '{sum += $1} END {printf "%.2f", sum / NR / 1000}'
}

to_seconds() {
    awk -v ms="$1" 'BEGIN {printf "%.2f", ms / 1000}'
}

rows=""

# progress goes to stderr, so "./scripts/benchmark.sh > results.txt" saves only the table
for algo in "${ALGOS[@]}"; do
    cold=""
    warm=""

    for ((i = 1; i <= RUNS; i++)); do
        drop_cache
        printf '%s: cold %d/%d  ' "$algo" "$i" "$RUNS" >&2
        ms=$(run_once "$algo")
        echo "$(to_seconds "$ms") s" >&2
        cold+="$ms"$'\n'
    done

    run_once "$algo" > /dev/null   # warm-up, not counted

    for ((i = 1; i <= RUNS; i++)); do
        printf '%s: warm %d/%d  ' "$algo" "$i" "$RUNS" >&2
        ms=$(run_once "$algo")
        echo "$(to_seconds "$ms") s" >&2
        warm+="$ms"$'\n'
    done

    c=$(printf '%s' "$cold" | average)
    w=$(printf '%s' "$warm" | average)
    rows+=$(printf '%-24s %10s %10s' "$algo" "$c s" "$w s")$'\n'
done

echo >&2
printf '%-24s %10s %10s\n' "Version" "Cold" "Warm"
echo "----------------------------------------------"
printf '%s' "$rows"
