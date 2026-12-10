# Changelog

## 0.2.0

- Added pure-H `LZ4` block/frame codec (`src/lz4.hln`, `xxh32` checksums, dependent/independent blocks, skippable/concatenated frames).
- Added pure-H `Zstandard` RFC 8878 codec (`src/zstd.hln`, `xxh64` content checksums, Huffman literal and FSE sequence coders, repeat offsets).
- Updated `hlz` CLI and top-level `hl_zip` library exports for `--format <hlz|lz4|zstd>` and automatic magic detection (single-threaded per frame for LZ4/Zstd; external `DictID` dictionaries unsupported).

## 0.1.0

- Initial release of `hl_zip` (`hlz` CLI and H library, `Apache-2.0`).
- Implemented `HLZ1` container format with per-block CRC-32 checksums and worker-pool multi-threading (`std/thread`).
- Added `@[nogc]` reversible pre-filters (`none`, bijective 25-bit `bcj_x86`, `delta1`, `delta4`).
- Implemented stack-allocated 4-way interleaved 11-bit tANS entropy coder with RLE single-symbol mode and 4-byte bitbuffer refills.
- Implemented split-stream `lz_tans` compressor with greedy (`-1`..`-2`), lazy (`-3`..`-5`), backward DP (`-6`..`-9`), bit-packed offset slots, and inline 8-byte copy fast paths.
- Added unit and integrity tests (`tests/hlz_test.hln`), shell comparison helper (`bench/compare.sh`), and benchmark methodology notes (`bench/README.md`).
