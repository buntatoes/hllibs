# How `hlz` Benchmarks Work

This directory contains [compare.sh](compare.sh), a CLI comparison harness for checking `hlz` round-trip size and wall-clock speed against local system tools (`zstd`, `gzip`, `bzip2`, `xz`).

For the full **H** benchmark library, built-in corpus generators, adaptive multi-iteration timing, and recorded comparison tables, see sibling package **[`hl_zbench`](../../hl_zbench)** in `buntatoes/hllibs`.

## Measurement Modes

Two distinct benchmark paths are used because file I/O and process startup behave differently from raw codec speed:

1. **In-memory codec timing (`hlz --bench` and `hl-zbench`):**
   Reads the input file once into memory, runs `compress_bytes` and `decompress_bytes` using monotonic nanosecond timers (`std/time`), and verifies bit-exact reconstruction. Multiple timed iterations amortize jitter on fast levels. This isolates CPU, cache, and worker-thread scaling from disk speed.
2. **CLI end-to-end timing (`bench/compare.sh` and `hl-zbench --vs`):**
   Times each tool as an external process reading input bytes and writing compressed/decompressed output files. Process launch, memory mapping, and filesystem writes are included in wall time so tools are compared identically from a user CLI perspective.

## Workload Profiles

Compression behavior varies by input structure, so benchmarks evaluate four distinct stream shapes:

- **Structured text (`text` / source & header tars):** Repeated tokens, moderate entropy, long matches. Exercises LZ77 chain depth, lazy/DP parsing, and tANS symbol compression.
- **Executable machine code (`elf-x86` / shared libraries):** Contains x86 `E8` (`CALL`) and `E9` (`JMP`) relative offsets. Triggers the 25-bit bijective `bcj_x86` pre-filter so repeating call targets align cleanly before LZ matching.
- **Strided binary (`telemetry`):** 32-bit monotonic deltas across 4-byte lanes. Exercises `delta4` and `delta1` filters.
- **Incompressible data (`random`):** PRNG noise verifying fast `store` fallback without expansion (`~100.0%` ratio + minimal header overhead).

## Hardware Scaling Behavior

- **CPU cores & threads (`-T`):** Because `HLZ1` frames split payloads into independent `1 MiB`–`2 MiB` blocks, multi-block files scale across worker threads until memory bandwidth or storage throughput saturates. Small inputs (`< 1–2 MiB`) occupy only one block and depend strictly on single-core IPC/clock.
- **CPU cache:** Each 4-way tANS decode table uses `2048 * 4` bytes (`8 KiB`), fitting inside a core's L1 data cache during decompression. Level `-1` uses a `128 KiB` hash table to stay warm inside L2 cache, while `-6`..`-9` stress larger L2/L3 cache capacity during backward DP search.
- **Storage speed:** Multi-core `hlz -d` can sustain `> 5 GB/s` in memory on modern desktop CPUs, meaning Gen4/Gen5 NVMe drives prevent storage bottlenecks during uncached large-file decompression, while `-9` / `--ultra` compression stays CPU-bound regardless of drive speed.

## Running `compare.sh`

```sh
./bench/compare.sh                  # builds a ~5 MiB source corpus in /tmp
./bench/compare.sh path/to/file.bin # benchmark a specific file
```
