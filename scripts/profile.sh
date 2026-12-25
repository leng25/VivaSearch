#!/usr/bin/env bash
# Profiles every algorithm cold, then warm, and saves the results in
# profiles/<algorithm>/cold/ and profiles/<algorithm>/warm/
# Every run replaces the previous results.
# Usage: ./scripts/profile.sh
set -euo pipefail
export LC_ALL=C
cd "$(dirname "$0")/.."

VEC="data/cohere-v3-wikipedia-en-scattered-1024d.docs.first1M.vec"

# keep in sync with scripts/benchmark.sh; names must match the ones in src/main.cpp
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

make build

OUT="profiles"
mkdir -p "$OUT"

# each tool gets its own run, so they don't slow each other down
# $1 = algorithm, $2 = cold or warm
profile() {
    local algo=$1 state=$2
    local dir="$OUT/$algo/$state"
    local cmd=(./build/vivasearch --algo "$algo")
    mkdir -p "$dir"
    # remove the previous results, so old and new never mix
    rm -f "$dir"/{stat.txt,perf.data,report.txt,strace.txt}

    echo "$algo: $state perf stat"
    if [[ $state == cold ]]; then drop_cache; fi
    perf stat -o "$dir/stat.txt" "${cmd[@]}" > /dev/null

    echo "$algo: $state perf record"
    if [[ $state == cold ]]; then drop_cache; fi
    perf record -g -o "$dir/perf.data" "${cmd[@]}" > /dev/null
    perf report -i "$dir/perf.data" --stdio -g none > "$dir/report.txt"

    # strace slows the program down: use the call counts, not the times
    echo "$algo: $state strace"
    if [[ $state == cold ]]; then drop_cache; fi
    strace -f -c -o "$dir/strace.txt" "${cmd[@]}" > /dev/null
}

for algo in "${ALGOS[@]}"; do
    profile "$algo" cold
    ./build/vivasearch --algo "$algo" > /dev/null   # fill the cache, not saved
    profile "$algo" warm
done

echo
echo "Done. Results are in $OUT"
