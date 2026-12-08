#!/usr/bin/env bash
set -euo pipefail

BIN="${1:-./barrier_sim}"
ROWS="${2:-256}"
COLS="${3:-256}"
GENS="${4:-200}"
REPEATS="${5:-5}"
OUT_DIR="results"

mkdir -p "$OUT_DIR"

if [ ! -x "$BIN" ]; then
    echo "Khong tim thay file chay: $BIN"
    exit 1
fi

for BARRIER in central sense pthread std; do
    for N in 1 2 4 8; do
        OUT_FILE="${OUT_DIR}/gol_${BARRIER}_N${N}.csv"
        echo "=== Running barrier=${BARRIER}, N=${N}, grid=${ROWS}x${COLS}, gens=${GENS} ==="
        "$BIN" --mode benchmark --barrier "$BARRIER" --threads "$N" \
               --rows "$ROWS" --cols "$COLS" --generations "$GENS" \
               --repeats "$REPEATS" --output "$OUT_FILE"
    done
done

echo "Hoan tat benchmark ca 4 thuat toan. Cac file CSV nam trong thu muc ${OUT_DIR}/"
