#!/bin/sh
set -eu
SRC=$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT HUP INT TERM
cp -R "$SRC"/. "$TMP/"
cd "$TMP/public_github_review_20270101"
CXX=${CXX:-g++}
"$CXX" -O3 -std=c++17 cross_prune.cpp -o cross_prune
./cross_prune > cross_prune.log
python3 independent_cross_prune.py
"$CXX" -O3 -std=c++17 independent_extension.cpp -o independent_extension
"$CXX" -O3 -std=c++17 independently_recheck.cpp -o independently_recheck
for i in $(seq 0 40 2667); do
 ./independent_extension "$i" "$((i+40))" > "independent_blocks/block_$i.log"
 ./independently_recheck "$i" "$((i+40))" > "recheck_blocks/block_$i.log"
done
python3 ../scripts/verify_snapshot.py
