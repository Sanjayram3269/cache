#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
make clean
make
mkdir -p results
tmp="$(mktemp)"
trap 'rm -f "$tmp"' EXIT
echo "N,block_size,repetitions,baseline_median_ms,blocked_median_ms,speedup,max_abs_difference" > "$tmp"
for n in 128 256 384 512 768; do
  ./build/matmul_bench "$n" 5 | tail -n 1 >> "$tmp"
done
mv "$tmp" results/benchmark.csv
trap - EXIT
echo "Wrote results/benchmark.csv"
