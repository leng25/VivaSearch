#!/usr/bin/env bash
# Downloads the Cohere v3 Wikipedia dataset (~5.3G) into data/.
# Same files luceneutil uses for its HNSW benchmarks.
# .csv = paragraph text, .vec = matching 1024-dim float32 vectors (row i <-> vector i).
set -euo pipefail

BASE_URL="https://pub-a0911d22bca84510bc906f76af183a65.r2.dev"
DATA_DIR="$(dirname "$0")/../data"

FILES=(
  "cohere-v3-wikipedia-en-scattered-1024d.docs.first1M.csv"
  "cohere-v3-wikipedia-en-scattered-1024d.docs.first1M.vec"
  "cohere-v3-wikipedia-en-scattered-1024d.queries.first200K.csv"
  "cohere-v3-wikipedia-en-scattered-1024d.queries.first200K.vec"
)

mkdir -p "$DATA_DIR"
for f in "${FILES[@]}"; do
  echo "Downloading $f"
  curl -fL -C - -o "$DATA_DIR/$f" "$BASE_URL/$f"
done
echo "Done. Files are in $DATA_DIR"
