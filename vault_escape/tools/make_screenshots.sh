#!/usr/bin/env sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT"

BIN="$ROOT/vault_escape"
OUT="$ROOT/docs/screenshots"
MID_STEPS=3
END_STEPS=10000

if [ ! -x "$BIN" ]; then
    echo "Missing executable: $BIN (build the game first)." >&2
    exit 1
fi

mkdir -p "$OUT"

index=0
for id in 1_1 1_2 2_1 2_2 3_1 3_2 4_1 4_2 5_1 5_2; do
    "$BIN" --shot "$index" "$MID_STEPS" "$OUT/level_${id}_mid.png"
    "$BIN" --shot "$index" "$END_STEPS" "$OUT/level_${id}_end.png"
    index=$((index + 1))
done

echo "Wrote 20 screenshots to $OUT"
