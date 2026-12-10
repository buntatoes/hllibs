#!/usr/bin/env bash
# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 buntatoes
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
ROOT_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
HLZ="${HLZ:-$ROOT_DIR/build/hlz}"

if [ ! -x "$HLZ" ]; then
  make -C "$ROOT_DIR" build
fi

TMP_CORPUS=""
cleanup() {
  rm -rf /tmp/hlz_bench_work.$$
  if [ -n "$TMP_CORPUS" ]; then
    rm -f "$TMP_CORPUS"
  fi
}
trap cleanup EXIT

mkdir -p /tmp/hlz_bench_work.$$

if [ $# -ge 1 ] && [ -f "$1" ]; then
  INPUT="$1"
else
  TMP_CORPUS="/tmp/hlz_default_corpus.$$.bin"
  cat "$ROOT_DIR"/src/*.hln "$ROOT_DIR"/tests/*.hln > "$TMP_CORPUS"
  # Replicate to ~4 MB so multi-block parallelism is exercised
  for _ in 1 2 3 4 5 6; do
    cat "$TMP_CORPUS" "$TMP_CORPUS" > "${TMP_CORPUS}.next"
    mv "${TMP_CORPUS}.next" "$TMP_CORPUS"
    if [ "$(wc -c < "$TMP_CORPUS")" -ge 4194304 ]; then
      break
    fi
  done
  INPUT="$TMP_CORPUS"
fi

RAW_SIZE="$(wc -c < "$INPUT")"
WORK="/tmp/hlz_bench_work.$$"
THREADS="${THREADS:-$(nproc 2>/dev/null || echo 4)}"

echo "Input: $INPUT ($RAW_SIZE bytes), threads=$THREADS"
echo "------------------------------------------------------------------------"
printf "%-20s %12s %8s %12s %12s\n" "Codec" "Size (B)" "Ratio" "Comp (MB/s)" "Dec (MB/s)"
echo "------------------------------------------------------------------------"

measure_tool() {
  local label="$1"
  local ext="$2"
  local comp_cmd="$3"
  local dec_cmd="$4"

  local out="$WORK/out.$ext"
  local dec="$WORK/dec.bin"

  local t0 t1 t2 t3
  t0="$(date +%s%N)"
  eval "$comp_cmd"
  t1="$(date +%s%N)"

  local csize
  csize="$(wc -c < "$out")"

  t2="$(date +%s%N)"
  eval "$dec_cmd"
  t3="$(date +%s%N)"

  if ! cmp -s "$INPUT" "$dec"; then
    echo "ERROR: roundtrip mismatch for $label" >&2
    exit 1
  fi
  rm -f "$out" "$dec"

  awk -v lbl="$label" -v raw="$RAW_SIZE" -v cmp="$csize" -v dtc="$((t1 - t0))" -v dtd="$((t3 - t2))" '
    BEGIN {
      ratio = (cmp * 100.0) / raw
      cmbs = (dtc > 0) ? (raw / 1048576.0) / (dtc / 1e9) : 0
      dmbs = (dtd > 0) ? (raw / 1048576.0) / (dtd / 1e9) : 0
      printf "%-20s %12d %7.2f%% %12.1f %12.1f\n", lbl, cmp, ratio, cmbs, dmbs
    }
  '
}

for lv in 1 5 9; do
  measure_tool "hlz -$lv -T$THREADS" "hlz" \
    "\"$HLZ\" -$lv -T\"$THREADS\" -f -q \"$INPUT\" -o \"$WORK/out.hlz\"" \
    "\"$HLZ\" -d -T\"$THREADS\" -f -q \"$WORK/out.hlz\" -o \"$WORK/dec.bin\""
done

if command -v zstd >/dev/null 2>&1; then
  for lv in 1 3 9 19; do
    measure_tool "zstd -$lv -T$THREADS" "zst" \
      "zstd -$lv -T\"$THREADS\" -f -q \"$INPUT\" -o \"$WORK/out.zst\"" \
      "zstd -d -f -q \"$WORK/out.zst\" -o \"$WORK/dec.bin\""
  done
fi

if command -v gzip >/dev/null 2>&1; then
  for lv in 1 6 9; do
    measure_tool "gzip -$lv" "gz" \
      "gzip -$lv -c \"$INPUT\" > \"$WORK/out.gz\"" \
      "gzip -d -c \"$WORK/out.gz\" > \"$WORK/dec.bin\""
  done
fi

if command -v bzip2 >/dev/null 2>&1; then
  measure_tool "bzip2 -9" "bz2" \
    "bzip2 -9 -c \"$INPUT\" > \"$WORK/out.bz2\"" \
    "bzip2 -d -c \"$WORK/out.bz2\" > \"$WORK/dec.bin\""
fi

if command -v xz >/dev/null 2>&1; then
  measure_tool "xz -6 -T$THREADS" "xz" \
    "xz -6 -T\"$THREADS\" -c \"$INPUT\" > \"$WORK/out.xz\"" \
    "xz -d -T\"$THREADS\" -c \"$WORK/out.xz\" > \"$WORK/dec.bin\""
fi
