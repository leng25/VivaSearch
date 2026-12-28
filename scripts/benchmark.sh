#!/usr/bin/env bash
# Runs every version once, with the documents already in memory, and prints a table.
# Usage: ./scripts/benchmark.sh                    (every version)
#        ./scripts/benchmark.sh bruteforce_mmap    (only the versions you name)
set -euo pipefail
export LC_ALL=C
cd "$(dirname "$0")/.."

VEC="data/cohere-v3-wikipedia-en-scattered-1024d.docs.first1M.vec"

# add new algorithms here; names must match the ones in src/main.cpp
ALGOS=(
    bruteforce_ifstream
    bruteforce_mmap
    bruteforce_multithread
)
if (( $# > 0 )); then ALGOS=("$@"); fi

rows=""

# progress goes to stderr, so "./scripts/benchmark.sh > results.txt" saves only the table
for algo in "${ALGOS[@]}"; do
    echo "$algo" >&2          # the program prints its own progress below this
    cat "$VEC" > /dev/null    # bring the documents into the page cache, not timed
    # RESULT line: recall, latency (ms), build time (ms), index size (MB)
    row=$(./build/vivasearch --algo "$algo" | awk -v algo="$algo" '
        /^RESULT/ {printf "%-22s %7.3f %12.2f ms %10.2f s %10.1f MB", algo, $2, $3, $4 / 1000, $5; ok=1}
        END {exit !ok}')
    rows+="$row"$'\n'
done

printf '%-22s %7s %15s %12s %13s\n' "Version" "Recall" "Latency" "Build time" "Index size"
echo "-------------------------------------------------------------------------"
printf '%s' "$rows"
