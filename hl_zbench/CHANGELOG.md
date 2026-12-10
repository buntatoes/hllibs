# Changelog

## [Unreleased]

### Added
- Added `hltensor` (`../hltensor`) dependency in [h.toml](h.toml) and tensor benchmark module [src/tensor_bench.hln](src/tensor_bench.hln) (re-exported via [src/lib.hln](src/lib.hln)).
- Added deterministic tensor corpus generators (`make_bf16_dense_corpus`, `make_bf16_sparse_corpus`, `make_fp16_corpus`, `make_fp32_corpus`) and lossless tensor compression benchmarks comparing `hltensor` `HLT1` across `BF16` (`-T1` and multi-threaded `PlanePool`), `FP16` (`mode_fp16_tans`), and `FP32` (`mode_fp32_tans`) against `hlz` raw and `hltensor` byte-plane splitting (`PlanePool`: `bf16_split`, `fp16_split`, `fp32_split`) + `hlz` (`run_hlt1_bench`, `run_plane_hlz_bench`).
- Added quantization, accuracy, `GEMV` (`M=1`), and batched `GEMM` (`M=batch`) benchmarks (`run_quant_matrix_suite`) across `FP32`, `Q8_0`, `Q8_K`, `Q8_K_REP`, `Q4_0`, `Q4_K`, and `Q4_K_REP` (`repack` timings, `w_cos`/`w_rmse`/`y_cos`, effective bandwidth `GB/s`, `GFLOP/s`, and `--scaling` thread sweeps), plus `run_dram_gemv_suite` for L3-bust (`>192 MiB`) cold-DRAM streaming GEMV sweeps.
- Defaulted `x86_64` Makefile builds to `HLC_CPU=x86-64-v3`, added `--suite <zip|tensor|all>`, `--tensor`, `--zip`, `--shape <RxC>`, `--batch <M>`, external `lz4` detection in `--vs`, and `-T`-threaded `.safetensors` checkpoint benchmarking (`inspect`, `pack-st`, `unpack-st`, `eval-st`) via `PlanePool`/`QuantPool` when passing `.safetensors` files.
- Streamlined [README.md](README.md) into a static overview linking to [BENCHMARKS.md](BENCHMARKS.md) and [CHANGELOG.md](CHANGELOG.md), and moved full recorded results into [BENCHMARKS.md](BENCHMARKS.md).
- Added unit tests in [tests/zbench_test.hln](tests/zbench_test.hln) covering tensor corpora, `HLT1` (`BF16` `1T`/`MT`, `FP16`, `FP32`), `plane+hlz` round-trips, `run_quant_matrix_suite`, and `run_dram_gemv_suite`.

### Verification & Recorded Suite Summary
See [BENCHMARKS.md](BENCHMARKS.md) for complete tables across `hl-zbench --zip`, `hl-zbench --tensor` (`4096x4096`, `14336x4096`, `28672x8192`), and `.safetensors` shard tests (`AMD Ryzen 9 7950X`, `hlc 0.3.3 -O3 --cpu x86-64-v3`, `make test`: `2 passed, 0 failed (31 checks)`):
- **Lossless Tensor Compression (`8,388,608 B` per corpus, `-T32`):**
  - `bf16-dense`: `hltensor HLT1 -T1` `5,523,433 B` (`65.8%`, `467.2 MB/s` / `1,648.7 MB/s`), `hltensor HLT1 -T32` `5,523,630 B` (`65.8%`, `4,454.8 MB/s` / `11,671.1 MB/s`; `-T32` scaling decode `12,611.4 MB/s`) vs `zstd -1` `6,524,139 B` (`77.8%`) and `bzip2 -9` `5,798,263 B` (`69.1%`).
  - `bf16-sparse` (`50%` zero blocks): `hltensor HLT1 -T32` `2,778,245 B` (`33.1%`, `6,365.2 MB/s` / `11,131.9 MB/s`; `-T8` decode `13,879.4 MB/s`) vs `zstd -1` `3,340,937 B` (`39.8%`).
  - `fp16-dense`: `hltensor HLT1 -T32` `7,063,706 B` (`84.2%`, `2,316.4 MB/s` / `4,629.2 MB/s`; `-T8` decode `7,298.5 MB/s`) vs `zstd -9` `7,695,562 B` (`91.7%`).
  - `fp32-dense`: `hltensor HLT1 -T32` `6,982,826 B` (`83.2%`, `4,019.1 MB/s` / `13,663.0 MB/s`; `-T32` scaling decode `14,470.9 MB/s`) vs `zstd -9` `7,754,900 B` (`92.4%`).
- **L3-Cached Quantization & Matmul (`4096x4096`, `batch=8`, `-T32`):**
  - `Q8_K` (`19,136,512 B`, `57.0%` of BF16): `GEMV 0.04 ms (411.80 GB/s)`, `GEMM M=8 0.19 ms (1,412.6 GF/s)`.
  - `Q8_K_REP` (`17,039,360 B`, `50.8%` of BF16, `402 us` MT repack): `GEMV 0.04 ms (386.23 GB/s)`, `GEMM M=8 0.19 ms (1,427.0 GF/s)`.
  - `Q4_K` (`9,437,184 B`, `28.1%` of BF16): `GEMV 0.05 ms (164.75 GB/s; -T32 scaling 195.00 GB/s)`, `GEMM M=8 0.18 ms (1,505.4 GF/s)`.
  - `Q4_K_REP` (`9,437,184 B`, `28.1%` of BF16, `91 us` MT repack): `GEMV 0.05 ms (164.80 GB/s; -T8 198.52 GB/s)`, `GEMM M=8 0.16 ms (1,681.9 GF/s)`.
- **Cold-DRAM Streaming GEMV Sweep (`22 x 4096x4096`, `198-401.5 MiB`, `-T32`):**
  - `Q8_K` (`401.50 MiB`): `6.32 ms` (`0.29 ms/layer`, `62.01 GB/s`)
  - `Q8_K_REP` (`357.50 MiB`): `5.62 ms` (`0.26 ms/layer`, `62.09 GB/s`)
  - `Q4_K` (`198.00 MiB`): `3.04 ms` (`0.14 ms/layer`, `63.54 GB/s`)
  - `Q4_K_REP` (`198.00 MiB`): `3.40 ms` (`0.15 ms/layer`, `56.82 GB/s`)

## 0.1.0

- Licensed under the Apache License, Version 2.0 (`Apache-2.0`, [LICENSE](LICENSE)).
- Initial release of `hl-zbench` CLI and H benchmark library (`src/lib.hln`).
- Added synthetic entropy-class corpus generators (`text`, `elf-x86`, `telemetry`, `random`) and file loader.
- Added adaptive multi-iteration `run_bench` API with `memcmp` verification, `-T` thread scaling (`--scaling`), and optional system tool comparisons (`--vs`).
- Added unit tests in `tests/zbench_test.hln`.
