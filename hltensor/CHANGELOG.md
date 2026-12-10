# Changelog

## [Unreleased]

### License
- Licensed under the Apache License, Version 2.0 (`Apache-2.0`, `Copyright (c) 2026 buntatoes`) in [LICENSE](LICENSE), [README.md](README.md), and source headers.

### Added
- Byte-level GPT-2 and SentencePiece BPE tokenizer (`src/tokenizer.hln`) loading HuggingFace `tokenizer.json` (`model.vocab`, string and `[left, right]` merges, `added_tokens` special tokens, `encode`, `decode`, and `StreamingDecoder` holding incomplete UTF-8 byte tails across streamed tokens).
- HuggingFace checkpoint loader and model runtime updates (`src/weights.hln`, `src/model.hln`, `src/safetensors.hln`): tensor `"shape"` parsing, configurable `rms_norm_eps`, optional `q_proj`/`k_proj`/`v_proj` biases, `apply_rope_neox` split-half RoPE, automatic linear fallback (`Q4_K_REP`/`Q8_K_REP` -> `Q4_0`/`Q8_0` -> `F32`) when tensor column counts are not super-block aligned, `tie_word_embeddings` support, and streaming per-tensor quantization into `TransformerWeights`.
- Sampling and KV-cache generation loop (`src/sample.hln`): greedy argmax, temperature, min-heap Top-K, Top-P, Min-P, repetition penalty, deterministic seeded xorshift64 RNG, ChatML / LLaMA-3 prompt formatting, and `TransformerSession` multi-turn KV state re-exported via `src/lib.hln`.
- End-to-end CLI subcommands `hltensor generate` and interactive `hltensor chat` (`--quant`, `--temp`, `--top-k`, `--top-p`, `--min-p`, `--repeat-penalty`, `--ctx`, `--max-tokens`, `--seed`, `--stats`, `-T`) in `src/main.hln`, plus deterministic tests in `tests/hltensor_test.hln` (`test_bpe_tokenizer_bytelevel_and_special`, `test_sampler_determinism_and_top_kp`, `test_checkpoint_load_and_end_to_end_generate`).
- `HLT1` mode 2 (`mode_bf16_zblk`): 64-byte sparse zero-block bitmap compression layered before nibble exponent packing, plus `mode_bf16_tans` (mode 3) 4-way 11-bit tANS entropy coding over split sign+exponent and mantissa streams (`src/tans.hln`, `src/plane.hln`) with single-exponent constant submode (`tans_sub_const`).
- `BF16`/`FP16` scalar and buffer conversions (`f32_buffer_to_bf16`, `f32_buffer_to_fp16`) and `FP16` byte-plane splitting (`fp16_split_forward`/`inverse`) in `src/plane.hln`.
- `Q8_K` (256-weight super-blocks with `I16` sub-block sums) and `Q4_K` (4.5 bpw 256-weight super-blocks with 6-bit sub-block scales/mins) quantization, dequantization, and dot-product kernels, plus online weight repacking (`repack_q8_k` -> `rep_q8k_block_bytes = 260`, `repack_q4_k` -> compact `rep_q4k_block_bytes = 144` with packed 6-bit scales/mins matching `Q4_K` size, `repack_dispatch`, `QuantPool.repack`, `dequantize_q8k_rep`, `dequantize_q4k_rep`) in `src/quant.hln`, `src/simd_x86.hln`, and `src/lib.hln`.
- `FP16` (`mode_fp16_tans`, mode 4) and `FP32` (`mode_fp32_tans`, mode 5) lossless byte-plane tANS `HLT1` packing and unpacking (`fp16_pack_slice`/`mt`, `fp32_pack_slice`/`mt`, and inverse decoders) in `src/plane.hln`.
- Multi-shard `.safetensors` directory and `model.safetensors.index.json` resolution (`resolve_safetensors_shards`), `.hlt` header-only `inspect`, and quantized `.hlt` checkpoint packing/unpacking (`pack-st --quant <q8_0|q4_0|q8_k|q4_k|q8_k_rep|q4_k_rep>` and streaming `unpack-st` dequantization back to `.safetensors`) in `src/safetensors.hln` and `src/main.hln`.
- Baseline ARMv8-A `NEON` assembly dot and tiled GEMV kernels (`hlt_dot_q8k_q8k_neon`, `hlt_gemv_q8_q8_neon`, `hlt_gemv_q4_q8_neon`, `hlt_gemv_q8k_rep_neon`, `hlt_gemv_q4k_rep_neon`) in `src/simd_arm64.hln`, dispatched cleanly on `@[cfg(arch = "aarch64")]` inside `src/quant.hln`.
- Minimal LLaMA-style Transformer forward decode harness (`src/model.hln` + `hltensor bench-model` CLI + `run_transformer_eval_suite` library API) combining `RMSNorm`, `RoPE`, grouped-query attention with KV cache, and `SwiGLU` MLP to benchmark `F32` vs `Q8_K_REP` vs `Q4_K_REP` latency, size, cosine similarity, logits RMSE, and greedy top-1 agreement.
- Reusable multi-threaded `QuantPool` (using `Mutex` + `CondVar` + `AtomicI32`) supporting parallel quantization (`quantize_dispatch` / `pool.quantize`), parallel online weight repacking (`repack_dispatch` / `pool.repack`), 4-row register-tiled GEMV (`pool.gemv` / `gemv_dispatch`), and batched GEMM (`gemm_dispatch` / `pool.gemm`) with 4-token tiling and 8-token AVX-512 VNNI tiling for repacked weights.
- Streaming `MetricsAccum` (`metrics_accum_update` / `metrics_accum_finish`) for bounded-memory accuracy evaluation.
- `PlanePool` (`src/plane.hln`) for reusable multi-threaded `BF16`, `FP16`, and `FP32` byte-plane splitting (`bf16_split_forward_mt`, `fp16_split_forward_mt`, `fp32_split_forward_mt`, and inverse transforms) plus bit-exact multi-threaded chunked `HLT1` dense (`bf16_nib` / `bf16_tans`) and sparse (`bf16_zblk`) packing/unpacking (`bf16_pack_slice_mt` / `bf16_unpack_slice_mt`).
- Runtime `CPUID`/`XGETBV`-dispatched x86_64 AVX2 (`FMA` + `F16C`) and AVX-512 (`F`/`BW`/`VL`/`VNNI`) assembly dot, GEMV, 4-token GEMM, and repacked 8-token GEMM kernels (`src/simd_x86.hln`) covering `Q4_K`, `Q4_K_REP`, `Q8_K`, `Q8_K_REP`, `Q4_0`, and `Q8_0`, with automatic fallback to portable scalar H on non-x86_64 targets.
- `HLTS` archive round-trip `pack-st` (`pack_safetensors_file`) and `unpack-st` (`unpack_safetensors_file`) wired with reusable `PlanePool` (`-T` / `--threads`, default `16`), `CRC32` verification, and alignment-gap preservation, plus `QuantPool`-parallelized streaming `eval-st` (`eval_safetensors_file`) for `BF16`/`F16`/`F32` `.safetensors` checkpoints (`src/safetensors.hln`, `src/main.hln`).
- Public H library entry point (`src/lib.hln` + `h.toml` `[build] entry = "src/lib.hln"`), benchmark report in [BENCHMARKS.md](BENCHMARKS.md), and unit tests covering `mode_bf16_zblk`, `mode_bf16_tans`, `FP16`/`BF16` conversions, `fp16_split`, `PlanePool` multi-threaded parity, SIMD tier equivalence (`scalar` vs `AVX2` vs `AVX-512 VNNI`), `Q8_K`/`Q4_K`, `repack_q8_k`/`repack_q4_k` + 8-token GEMM parity, `QuantPool`, `MetricsAccum`, `unpack_safetensors_file`, `test_safetensors_mt_large_tensor_roundtrip`, and `eval_safetensors_file` (`tests/hltensor_test.hln`).

### Changed & Optimized
- Replaced busy-spin waits in `QuantPool` and `PlanePool` worker loops with per-worker condition variable wakeups (`CondVar` + generation counter) and adaptive thread caps based on work-item count (`2-4` super-blocks / tiles per thread) so cross-CCD idle worker wakeups do not burn CPU on small tensors.
- Eliminated the redundant `sm_buf` temporary allocation and extra copy pass in `pack_bf16_nib_or_raw_slice` (`src/plane.hln`), and replaced byte-by-byte verification loops with `memcmp`.
- Rewrote `eval_safetensors_file` to stream in fixed 262,144-element (~3.3 MiB) chunks instead of allocating full-tensor scratch buffers per tensor, and used 256 KiB chunked streaming for raw tensors in `pack-st`/`unpack-st`.
- Upgraded GEMV kernels to 4-row register-tiled integer-dot paths (`Q8_0`, `Q4_0`, `Q8_K`, `Q8_K_REP`, `Q4_K`, `Q4_K_REP`) with factored `Q4_0` bias correction (`8 * sx_sum`), compacted `Q4_K_REP` blocks (`160 B -> 144 B` with SIMD scale/min nibble unpacking in AVX-512), defaulted `x86_64` Makefile builds to `HLC_CPU=x86-64-v3`, wired `PlanePool`, `Q8_K_REP`, `Q4_K_REP`, `GEMM M=8`, and `bench-model` into `src/main.hln`, and released scratch buffers incrementally between benchmark phases.

### Verification & Summary Benchmark
- `make test` (`hlc 0.3.3 --cpu x86-64-v3`): `18 passed, 0 failed (39297 checks)`.
- `aarch64-linux-gnu` cross-compile + `qemu-aarch64` functional verification: `hltensor bench 262144 4` and `hltensor bench-model 1 256 512 2 2` pass (`Q8_K_REP` `h_cos=0.9999`, `Q4_K_REP` `h_cos=0.9970`, matching F32 `top1=2289`).
- `128.01 MiB` synthetic 2-shard `.safetensors` directory + `model.safetensors.index.json` (`4` BF16 tensors, `-T16`): `inspect` `0.001 s` wall, `pack-st` (`HLT1`) `57.43%` (`4,024.05 MB/s` pack, bit-exact `unpack-st` `12,095.85 MB/s`), `pack-st --quant q8_k_rep` `50.78%` (`1,357.04 MB/s`), `pack-st --quant q4_k_rep` `28.13%` (`1,445.64 MB/s`, streaming `unpack-st` dequant `1,062.65 MB/s`), and `eval-st` `0.351 s` wall; see [BENCHMARKS.md](BENCHMARKS.md) for full L3-cached, cold-DRAM, `8B`/`70B` MLP, and `bench-model` Transformer decode tables.
- `hltensor bench 16777216 32` (AMD Ryzen 9 7950X, `hlc 0.3.3 -O3 --cpu x86-64-v3`, `4096x4096` weights, `-T32`):
  - `BF16 lossless (HLT1)`: `22,095,396 B` (`65.85%` of BF16) | pack `5,066.94 MB/s` | unpack `12,723.56 MB/s` | exact OK
  - `Q8_0 packed`: `18,874,368 B` (`56.25%` of BF16) | quant `2,019 us` | `GEMV 32T 0.21 ms (84.87 GB/s)`
  - `Q8_K super-block`: `19,136,512 B` (`57.03%` of BF16) | quant `2,288 us` | `GEMV 32T 0.21 ms (84.95 GB/s)` | `GEMM M=8 0.25 ms (1,089.08 GF/s)`
  - `Q8_K_REP repacked`: `17,039,360 B` (`50.78%` of BF16) | repack `525 us` | `GEMV 32T 0.15 ms (103.28 GB/s)` | `GEMM M=8 0.24 ms (1,115.61 GF/s)`
  - `Q4_0 packed`: `10,485,760 B` (`31.25%` of BF16) | quant `1,742 us` | `GEMV 32T 0.11 ms (91.69 GB/s)`
  - `Q4_K super-block`: `9,437,184 B` (`28.13%` of BF16) | quant `1,505 us` | `GEMV 32T 0.07 ms (120.60 GB/s)` | `GEMM M=8 0.23 ms (1,183.85 GF/s)`
  - `Q4_K_REP repacked`: `9,437,184 B` (`28.13%` of BF16) | repack `272 us` | `GEMV 32T 0.09 ms (96.44 GB/s)` | `GEMM M=8 0.18 ms (1,472.99 GF/s; -T16 0.16 ms / 1,723.62 GF/s)`
- `hltensor bench-model 4 2048 5632 32 8` (`188.76M` params, `4` layers, `16/4` GQA, `prefill=4, decode=8`, `-T32`):
  - `F32`: `720.07 MiB`, `12.76 ms/tok` (`78.34 tok/s`)
  - `Q8_K_REP`: `182.88 MiB`, `3.25 ms/tok` (`307.47 tok/s`), `h_cos=0.9998`, `logits_cos=0.9998`, `logits_rmse=0.0135`, `top1=2699 (match=true)`
  - `Q4_K_REP`: `101.32 MiB`, `1.78 ms/tok` (`560.60 tok/s`), `h_cos=0.9853`, `logits_cos=0.9835`, `logits_rmse=0.1267`, `top1=2699 (match=true)`

## 0.1.0

- Initial `hltensor` prototype in H:
  - Lossless `BF16` exponent/mantissa byte-plane separation + top-15 4-bit exponent packing (`HLT1`) and `FP32` 4-byte lane transposition (`src/plane.hln`).
  - Symmetric 32-element `Q8_0` and `Q4_0` block quantization/dequantization, RMSE & cosine similarity metrics, and single/multi-threaded `gemv_dispatch` kernels (`src/quant.hln`).
  - Streaming `.safetensors` header parser and `pack-st` per-tensor `BF16` packing + round-trip verifier (`src/safetensors.hln`), library exports (`src/lib.hln`), CLI (`src/main.hln`), and unit tests (`tests/hltensor_test.hln`).
