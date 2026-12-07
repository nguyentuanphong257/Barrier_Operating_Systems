#!/usr/bin/env bash
set -euo pipefail

BIN="${1:-./build-release/barrier_sim}"
BARRIER="${2:-pthread}"
ROWS="${3:-256}"
COLS="${4:-256}"
GENS="${5:-200}"
REPEATS="${6:-5}"
OUT_DIR="results"

mkdir -p "$OUT_DIR"

if [ ! -x "$BIN" ]; then
    echo "Khong tim thay file chay: $BIN"
    echo "Hay build truoc roi chay lai: ./scripts/run_benchmark.sh <duong_dan_bin>"
    exit 1
fi

for N in 1 2 4 8; do
    OUT_FILE="${OUT_DIR}/gol_${BARRIER}_N${N}.csv"
    echo "=== Running barrier=${BARRIER}, N=${N}, grid=${ROWS}x${COLS}, gens=${GENS} ==="
    "$BIN" --mode benchmark --barrier "$BARRIER" --threads "$N" \
           --rows "$ROWS" --cols "$COLS" --generations "$GENS" \
           --repeats "$REPEATS" --output "$OUT_FILE"
done

echo "Hoan tat benchmark. Cac file CSV nam trong thu muc ${OUT_DIR}/"