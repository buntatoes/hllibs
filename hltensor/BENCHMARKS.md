# hltensor Benchmarks

All x86_64 measurements on this page were recorded after building with `hlc 0.3.3` (`-O3 --cpu x86-64-v3`, runtime `CPUID`/`XGETBV` dispatch using `AVX-512 VNNI`).

## Test Environment

- **CPU:** AMD Ryzen 9 7950X (16 cores / 32 threads, `64 MiB` L3 cache across 2 CCDs)
- **OS:** Linux (`x86_64`)
- **Compiler:** `hlc 0.3.3` (`-O3 --cpu x86-64-v3`)
- **External CLI comparison tools (`hl-zbench --vs`):** `zstd v1.6.0`, `lz4 v1.11.1`, `gzip 1.15`, `bzip2 1.0.8`, `xz` (`XZ Utils`)
- **Test suites:**
  - `hltensor`: `make test` -> `15 passed, 0 failed (39236 checks)`
  - `hl-zbench`: `make test` -> `2 passed, 0 failed (31 checks)`

Synthetic weight tensors use deterministic pseudo-random Gaussian-like `F32`/`BF16` weights (sum of uniforms). Lossless ratios on real checkpoints vary with exponent entropy and zero-block sparsity.

---

## 1. Standalone CLI (`hltensor bench`)

Commands: `./build/hltensor bench 16777216 32` and `./build/hltensor bench 16777216 16` (`4096x4096` matrix = `16,777,216` weights, `67,108,864 B` FP32 / `33,554,432 B` BF16). Single warmup plus single timed pass per phase (`-T32` row shown first, `-T16` highlights noted below):

| Format / Kernel | Output Size (B) | vs BF16 | Quant / Repack (`32T`) | Accuracy (`w_cos`, `w_rmse`, `y_cos`) | GEMV `1T` | GEMV `32T` (Eff. BW) | GEMM `M=8` `32T` |
| :--- | ---: | ---: | ---: | :--- | ---: | ---: | ---: |
| `BF16` lossless (`HLT1`) | 22,095,396 | 65.85% | `5,066.94 MB/s` pack | bit-exact (`12,723.56 MB/s` unpack) | - | - | - |
| `FP32` | 67,108,864 | 200.00% | - | reference | 2.41 ms | 0.93 ms (`67.16 GB/s`) | - |
| `Q8_0` | 18,874,368 | 56.25% | 2,019 us | `1.0000`, `0.0015`, `1.0000` | 0.93 ms | 0.21 ms (`84.87 GB/s`) | - |
| `Q8_K` | 19,136,512 | 57.03% | 2,288 us | `1.0000`, `0.0018`, `1.0000` | 0.49 ms | 0.21 ms (`84.95 GB/s`) | 0.25 ms (`1,089.08 GF/s`) |
| `Q8_K_REP` | 17,039,360 | 50.78% | 525 us (repack) | `1.0000`, `0.0018`, `1.0000` | 0.53 ms | 0.15 ms (`103.28 GB/s`) | 0.24 ms (`1,115.61 GF/s`) |
| `Q4_0` | 10,485,760 | 31.25% | 1,742 us | `0.9956`, `0.0265`, `0.9954` | 0.71 ms | 0.11 ms (`91.69 GB/s`) | - |
| `Q4_K` | 9,437,184 | 28.13% | 1,505 us | `0.9971`, `0.0217`, `0.9968` | 0.35 ms | 0.07 ms (`120.60 GB/s`) | 0.23 ms (`1,183.85 GF/s`) |
| `Q4_K_REP` | 9,437,184 | 28.13% | 272 us (repack) | `0.9971`, `0.0217`, `0.9968` | 0.37 ms | 0.09 ms (`96.44 GB/s`) | 0.18 ms (`1,472.99 GF/s`) |

At `-T16` (`16` threads), single-CCD locality yields `122 us` repack (`Q4_K_REP`), `0.08 ms` `GEMV` (`109.74 GB/s` for `Q4_K_REP`, `106.03 GB/s` for `Q4_K`), `0.16 ms` (`1,723.62 GF/s`) for `Q4_K_REP` `GEMM M=8`, and `0.18 ms` (`1,459.70 GF/s`) for `Q8_K_REP` `GEMM M=8`.

---

## 2. Multi-Iteration Suite (`hl-zbench --tensor`)

Command: `hl-zbench --tensor --vs --scaling -s 8 --shape 4096x4096 --batch 8 -T 32`

### 2.1 Lossless Tensor Compression (`8,388,608 B` Corpora)

`HLT1` applies multi-threaded chunked 4-way 11-bit tANS entropy coding over byte planes for `BF16` (`mode_bf16_tans`), `FP16` (`mode_fp16_tans`), and `FP32` (`mode_fp32_tans`), and 64-byte zero-block bitmap compression (`mode_bf16_zblk`) when sparse:

| Corpus | Codec | Size (B) | Ratio | Comp Speed | Dec Speed |
| :--- | :--- | ---: | ---: | ---: | ---: |
| `bf16-dense` | `hltensor HLT1 -T1` | 5,523,433 | 65.8% | 467.2 MB/s | 1,648.7 MB/s |
| `bf16-dense` | `hltensor HLT1 -T32` | 5,523,630 | 65.8% | 4,454.8 MB/s | 11,671.1 MB/s |
| `bf16-dense` | `split+hlz -1 -T32` | 6,084,807 | 72.5% | 1,457.0 MB/s | 2,131.6 MB/s |
| `bf16-dense` | `split+hlz -5 -T32` | 5,837,075 | 69.6% | 479.4 MB/s | 2,050.4 MB/s |
| `bf16-dense` | `hlz -1 -T32` | 6,523,618 | 77.8% | 1,519.8 MB/s | 2,353.6 MB/s |
| `bf16-dense` | `zstd -1` | 6,524,139 | 77.8% | 693.5 MB/s | 961.1 MB/s |
| `bf16-dense` | `zstd -9` | 6,464,319 | 77.1% | 95.3 MB/s | 729.1 MB/s |
| `bf16-dense` | `bzip2 -9` | 5,798,263 | 69.1% | 21.0 MB/s | 32.5 MB/s |
| `bf16-dense` | `xz -6` | 5,934,880 | 70.7% | 4.4 MB/s | 73.0 MB/s |
| `bf16-sparse` (`50%` zero blocks) | `hltensor HLT1 -T1` | 2,778,048 | 33.1% | 1,099.2 MB/s | 2,999.3 MB/s |
| `bf16-sparse` (`50%` zero blocks) | `hltensor HLT1 -T32` | 2,778,245 | 33.1% | 6,365.2 MB/s | 11,131.9 MB/s |
| `bf16-sparse` (`50%` zero blocks) | `split+hlz -5 -T32` | 3,164,540 | 37.7% | 711.5 MB/s | 2,149.5 MB/s |
| `bf16-sparse` (`50%` zero blocks) | `zstd -1` | 3,340,937 | 39.8% | 776.4 MB/s | 1,214.2 MB/s |
| `bf16-sparse` (`50%` zero blocks) | `bzip2 -9` | 2,977,355 | 35.5% | 37.8 MB/s | 61.0 MB/s |
| `fp16-dense` | `hltensor HLT1 -T1` | 7,063,506 | 84.2% | 359.9 MB/s | 1,269.5 MB/s |
| `fp16-dense` | `hltensor HLT1 -T32` | 7,063,706 | 84.2% | 2,316.4 MB/s | 4,629.2 MB/s |
| `fp16-dense` | `split+hlz -1 -T32` | 7,090,627 | 84.5% | 1,226.3 MB/s | 2,254.8 MB/s |
| `fp16-dense` | `hlz -1 -T32` | 7,687,046 | 91.6% | 1,565.9 MB/s | 2,354.8 MB/s |
| `fp16-dense` | `zstd -9` | 7,695,562 | 91.7% | 347.1 MB/s | 858.6 MB/s |
| `fp16-dense` | `xz -6` | 7,446,368 | 88.8% | 6.1 MB/s | 62.4 MB/s |
| `fp32-dense` | `hltensor HLT1 -T1` | 6,982,629 | 83.2% | 562.5 MB/s | 3,096.7 MB/s |
| `fp32-dense` | `hltensor HLT1 -T32` | 6,982,826 | 83.2% | 4,019.1 MB/s | 13,663.0 MB/s |
| `fp32-dense` | `split+hlz -5 -T32` | 7,232,822 | 86.2% | 463.4 MB/s | 2,106.6 MB/s |
| `fp32-dense` | `hlz -1 -T32` | 7,717,911 | 92.0% | 1,629.4 MB/s | 2,286.9 MB/s |
| `fp32-dense` | `zstd -9` | 7,754,900 | 92.4% | 332.8 MB/s | 782.9 MB/s |

#### `HLT1` Thread Scaling (`8 MiB` Corpora)

| Threads | `bf16-dense` (C / D) | `bf16-sparse` (C / D) | `fp16-dense` (C / D) | `fp32-dense` (C / D) |
| ---: | :--- | :--- | :--- | :--- |
| 1 | 577.7 / 1,669.2 MB/s | 1,119.7 / 3,055.6 MB/s | 356.4 / 1,278.3 MB/s | 562.3 / 3,117.0 MB/s |
| 2 | 1,027.7 / 3,252.4 MB/s | 2,013.3 / 5,798.3 MB/s | 892.6 / 2,501.7 MB/s | 1,474.1 / 5,793.5 MB/s |
| 4 | 2,012.8 / 6,055.5 MB/s | 3,310.9 / 9,963.8 MB/s | 1,715.1 / 4,207.4 MB/s | 2,465.1 / 9,878.2 MB/s |
| 8 | 3,030.0 / 11,319.0 MB/s | 4,783.4 / 13,879.4 MB/s | 2,438.5 / 7,298.5 MB/s | 3,194.8 / 12,353.0 MB/s |
| 16 | 4,181.8 / 9,766.1 MB/s | 5,732.6 / 6,020.0 MB/s | 2,329.1 / 4,441.7 MB/s | 2,863.4 / 12,845.9 MB/s |
| 32 | 3,790.0 / 12,611.4 MB/s | 5,754.3 / 13,547.3 MB/s | 2,853.4 / 4,519.4 MB/s | 4,273.4 / 14,470.9 MB/s |

---

### 2.2 L3-Cached Quantization, GEMV (`M=1`), & Batched GEMM (`M=8`)

Matrix size: `4096x4096` (`16,777,216` weights; `9.0-64.0 MiB`, resident inside the Ryzen 9 7950X `64 MiB` L3 cache across iterations). `Q8_K_REP` (`260 B/block`) and compact `Q4_K_REP` (`144 B/block`) report online repack timings in `Quant/Repack`:

| Format | Size (B) | vs BF16 | Quant/Repack (`1T` / `32T`) | `w_cos` | `w_rmse` | `y_cos` | GEMV `1T` | GEMV `32T` (BW) | GEMM `M=8` `32T` |
| :--- | ---: | ---: | :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| `FP32` | 67,108,864 | 200.0% | - | 1.0000 | 0.0000 | 1.0000 | 2.34 ms | 0.57 ms (`109.29 GB/s`) | 2.22 ms (`121.1 GF/s`) |
| `Q8_0` | 18,874,368 | 56.3% | 9,495 us / 1,246 us | 1.0000 | 0.0015 | 1.0000 | 0.54 ms | 0.07 ms (`242.67 GB/s`) | 0.37 ms (`731.5 GF/s`) |
| `Q8_K` | 19,136,512 | 57.0% | 18,065 us / 1,472 us | 1.0000 | 0.0018 | 1.0000 | 0.26 ms | 0.04 ms (`411.80 GB/s`) | 0.19 ms (`1,412.6 GF/s`) |
| `Q8_K_REP` | 17,039,360 | 50.8% | 1,109 us / 402 us | 1.0000 | 0.0018 | 1.0000 | 0.22 ms | 0.04 ms (`386.23 GB/s`) | 0.19 ms (`1,427.0 GF/s`) |
| `Q4_0` | 10,485,760 | 31.3% | 4,616 us / 1,194 us | 0.9956 | 0.0265 | 0.9954 | 0.65 ms | 0.11 ms (`85.44 GB/s`) | 0.43 ms (`630.2 GF/s`) |
| `Q4_K` | 9,437,184 | 28.1% | 7,742 us / 1,097 us | 0.9971 | 0.0217 | 0.9968 | 0.29 ms | 0.05 ms (`164.75 GB/s`) | 0.18 ms (`1,505.4 GF/s`) |
| `Q4_K_REP` | 9,437,184 | 28.1% | 463 us / 91 us | 0.9971 | 0.0217 | 0.9968 | 0.30 ms | 0.05 ms (`164.80 GB/s`) | 0.16 ms (`1,681.9 GF/s`) |

#### GEMV / GEMM Thread Scaling (`4096x4096`, `M=8`)

| Threads | `Q8_0` GEMV | `Q4_K` GEMV | `Q4_K` GEMM `M=8` | `Q4_K_REP` GEMV | `Q4_K_REP` GEMM `M=8` |
| ---: | :--- | :--- | ---: | :--- | ---: |
| 1 | 0.51 ms (`34.26 GB/s`) | 0.26 ms (`33.60 GB/s`) | 1.59 ms | 0.25 ms (`34.70 GB/s`) | 1.31 ms |
| 2 | 0.27 ms (`66.08 GB/s`) | 0.14 ms (`63.59 GB/s`) | 0.81 ms | 0.14 ms (`64.39 GB/s`) | 0.67 ms |
| 4 | 0.14 ms (`125.66 GB/s`) | 0.08 ms (`115.98 GB/s`) | 0.42 ms | 0.07 ms (`118.03 GB/s`) | 0.35 ms |
| 8 | 0.08 ms (`225.34 GB/s`) | 0.05 ms (`194.15 GB/s`) | 0.22 ms | 0.04 ms (`198.52 GB/s`) | 0.19 ms |
| 16 | 0.08 ms (`220.79 GB/s`) | 0.05 ms (`165.49 GB/s`) | 0.20 ms | 0.05 ms (`172.35 GB/s`) | 0.17 ms |
| 32 | 0.06 ms (`276.43 GB/s`) | 0.05 ms (`195.00 GB/s`) | 0.21 ms | 0.05 ms (`192.49 GB/s`) | 0.19 ms |

---

### 2.3 Cold-DRAM Streaming GEMV Sweep (`22 x 4096x4096`, `198-401.5 MiB`)

Sweeping across `22` independent `4096x4096` weight layers exceeds the `64 MiB` L3 cache (`>3x` L3 capacity), forcing every layer to stream from system DDR5 DRAM (`-T32`):

| Format | Layer Size (B) | Total Working Set | Pass Time (`22` layers) | Per-Layer (`4096x4096`) | Sustained DRAM BW |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `Q8_K` | 19,136,512 | 401.50 MiB | 6.32 ms | 0.29 ms | 62.01 GB/s |
| `Q8_K_REP` | 17,039,360 | 357.50 MiB | 5.62 ms | 0.26 ms | 62.09 GB/s |
| `Q4_K` | 9,437,184 | 198.00 MiB | 3.04 ms | 0.14 ms | 63.54 GB/s |
| `Q4_K_REP` | 9,437,184 | 198.00 MiB | 3.40 ms | 0.15 ms | 56.82 GB/s |

Compacting `Q4_K_REP` from `160 B` to `144 B` per 256-weight super-block reduces the 22-layer cold-DRAM working set from `220.00 MiB` to `198.00 MiB` (`10.0%` smaller, matching `Q4_K` footprint) while reaching `91 us` parallel repack (`463 us` single-threaded) and `1,681.9 GF/s` batched `M=8` prefill.

---

## 3. Multi-Shard Checkpoints, LLM MLP Scaling, & Transformer Decode

### 3.1 Multi-Shard `.safetensors` Directory & `.index.json` (`128.01 MiB`, `2` Shards)

Synthetic 2-shard HF-style `BF16` checkpoint directory (`model.safetensors.index.json`, `model-00001-of-00002.safetensors`, `model-00002-of-00002.safetensors`; `134,226,344 B` raw total across `4` tensors: `8192x4096` `gate_proj`, `4096x4096` `50%`-sparse `up_proj`, `4096x4096` `o_proj`, and `[4096]` norm, staged in `/tmp` RAM tmpfs):

| Command | Threads | Output Size / Result | Speed | Notes |
| :--- | ---: | :--- | :--- | :--- |
| `hltensor inspect <dir>` | 1 | `2` shards, `4` tensors, `134,226,344 B` | `0.001 s` wall | Resolves shards from directory or `.index.json` without loading weights |
| `hltensor pack-st <dir> <out> -T16` | 16 | `77,091,035 B` payload (`57.43%`) | `4,024.05 MB/s` pack / `11,127.48 MB/s` verify (`0.335 s`) | Lossless `HLT1` (`bf16_tans` + `bf16_zblk`), verified |
| `hltensor inspect <shard.hlt>` | 1 | `44,012,639 B` `.hlt` (`64.0 MiB` raw tensor data) | `0.001 s` wall | Header-only `.hlt` inspection |
| `hltensor pack-st --quant q8_k_rep -T16` | 16 | `68,161,600 B` payload (`50.78%`) | `1,357.04 MB/s` pack / `1,829.62 MB/s` verify (`0.547 s`) | Pre-repacked `Q8_K_REP` shard output, verified |
| `hltensor pack-st --quant q4_k_rep -T16` | 16 | `37,751,040 B` payload (`28.13%`) | `1,445.64 MB/s` pack / `1,825.44 MB/s` verify (`0.518 s`) | Compact `144 B` `Q4_K_REP` shard output, verified |
| `hltensor unpack-st <hlt1_shard> -T16` | 16 | Restored `67,117,264 B` shard 1 | `12,095.85 MB/s` decode (`0.140 s`) | Byte-exact match (`raw == restored`) |
| `hltensor unpack-st <q4_shard> -T16` | 16 | Streaming dequant `67,117,056 B` BF16 | `1,062.65 MB/s` dequant (`0.191 s`) | Streaming `Q4_K_REP` to `BF16` reconstruction |
| `hltensor eval-st <dir> 99 -T16` | 16 | Dense `Q8_K cos=1.0000`, `Q4_K cos=0.9971` | `0.351 s` wall | Bounded chunked evaluation across both shards |

### 3.2 Real Transformer MLP Shapes & Prefill / Cold-DRAM Sweeps (`hl-zbench -T32`)

Commands:
- `hl-zbench --tensor -s 4 --shape 14336x4096 --batch 32 -T 32` (`8B` MLP, `58.72M` weights, `16`-layer DRAM sweep `504-1,022 MiB`)
- `hl-zbench --tensor -s 4 --shape 28672x8192 --batch 16 -T 32` (`70B` MLP, `234.88M` weights, `16`-layer DRAM sweep `2,016-4,088 MiB`)

| Shape | Format | Size (B) | GEMV `32T` | GEMM Prefill (`32T`) | Cold-DRAM Sweep (`16` layers, `-T32`) |
| :--- | :--- | ---: | :--- | :--- | :--- |
| `14336x4096` (`batch=32`) | `FP32` | 234,881,024 | 3.00 ms (`73.01 GB/s`) | 18.33 ms (`205.0 GF/s`) | - |
| `14336x4096` (`batch=32`) | `Q8_K` | 66,977,792 | 0.58 ms (`106.78 GB/s`) | 1.57 ms (`2,393.1 GF/s`) | `1,022.00 MiB`: `16.40 ms` (`1.03 ms/layer`, `60.85 GB/s`) |
| `14336x4096` (`batch=32`) | `Q8_K_REP` | 59,637,760 | 0.48 ms (`114.94 GB/s`) | 1.53 ms (`2,462.6 GF/s`) | `910.00 MiB`: `14.56 ms` (`0.91 ms/layer`, `61.05 GB/s`) |
| `14336x4096` (`batch=32`) | `Q4_K` | 33,030,144 | 0.12 ms (`248.71 GB/s`) | 1.74 ms (`2,159.0 GF/s`) | `504.00 MiB`: `8.60 ms` (`0.54 ms/layer`, `57.23 GB/s`) |
| `14336x4096` (`batch=32`) | `Q4_K_REP` | 33,030,144 | 0.11 ms (`287.59 GB/s`) | 1.46 ms (`2,567.6 GF/s`) | `504.00 MiB`: `9.58 ms` (`0.60 ms/layer`, `51.39 GB/s`) |
| `28672x8192` (`batch=16`) | `FP32` | 939,524,096 | 13.50 ms (`64.83 GB/s`) | 38.25 ms (`196.5 GF/s`) | - |
| `28672x8192` (`batch=16`) | `Q8_K` | 267,911,168 | 3.68 ms (`67.81 GB/s`) | 4.64 ms (`1,619.7 GF/s`) | `4,088.00 MiB`: `64.36 ms` (`4.02 ms/layer`, `62.03 GB/s`) |
| `28672x8192` (`batch=16`) | `Q8_K_REP` | 238,551,040 | 3.30 ms (`67.27 GB/s`) | 4.07 ms (`1,845.2 GF/s`) | `3,640.00 MiB`: `58.17 ms` (`3.64 ms/layer`, `61.10 GB/s`) |
| `28672x8192` (`batch=16`) | `Q4_K` | 132,120,576 | 1.61 ms (`76.64 GB/s`) | 3.50 ms (`2,147.9 GF/s`) | `2,016.00 MiB`: `32.63 ms` (`2.04 ms/layer`, `60.34 GB/s`) |
| `28672x8192` (`batch=16`) | `Q4_K_REP` | 132,120,576 | 1.57 ms (`78.20 GB/s`) | 2.88 ms (`2,608.9 GF/s`) | `2,016.00 MiB`: `33.04 ms` (`2.06 ms/layer`, `59.59 GB/s`) |

### 3.3 Multi-Layer LLaMA-Style Transformer Decode (`hltensor bench-model`)

Full layer decode loop (`RMSNorm` + `RoPE` + grouped-query attention KV-cache + `SwiGLU` MLP + `lm_head`, synthetic pseudo-Gaussian weights) comparing `F32` reference against `Q8_K_REP` and compact `Q4_K_REP`:

| Model Shape | Mode | Weights | Decode Latency | Throughput | Hidden Cos | Logits Cos | Logits RMSE | Top-1 Token (`match`) |
| :--- | :--- | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `4x 2048x5632` (`188.76M` params, `16/4` GQA, `prefill=4, decode=8`, `-T32`) | `F32` | 720.07 MiB | 12.76 ms/tok | 78.34 tok/s | 1.0000 | 1.0000 | 0.0000 | `2699` (`true`) |
| `4x 2048x5632` (`188.76M` params) | `Q8_K_REP` | 182.88 MiB | 3.25 ms/tok | 307.47 tok/s | 0.9998 | 0.9998 | 0.0135 | `2699` (`true`) |
| `4x 2048x5632` (`188.76M` params) | `Q4_K_REP` | 101.32 MiB | 1.78 ms/tok | 560.60 tok/s | 0.9853 | 0.9835 | 0.1267 | `2699` (`true`) |
| `4x 4096x14336` (`872.45M` params, `32/4` GQA, `prefill=4, decode=4`, `-T32`) | `F32` | 3,328.14 MiB | 56.49 ms/tok | 17.70 tok/s | 1.0000 | 1.0000 | 0.0000 | `2668` (`true`) |
| `4x 4096x14336` (`872.45M` params) | `Q8_K_REP` | 845.14 MiB | 14.20 ms/tok | 70.43 tok/s | 0.9998 | 0.9998 | 0.0138 | `2668` (`true`) |
| `4x 4096x14336` (`872.45M` params) | `Q4_K_REP` | 468.14 MiB | 8.55 ms/tok | 117.01 tok/s | 0.9866 | 0.9835 | 0.1239 | `2668` (`true`) |

### 3.4 Cross-Compiled ARM64 `NEON` Verification (`qemu-aarch64`)

Cross-compiling `src/main.hln` with `hlc -O3 --target aarch64-linux-gnu` exercises the baseline ARMv8-A `NEON` assembly kernels in `src/simd_arm64.hln` (`Q8_0`, `Q4_0`, `Q8_K`, `Q8_K_REP`, `Q4_K_REP`) under `qemu-aarch64` emulation for functional parity (emulated timings are not representative of native ARM64 hardware):
- `bench 262144 4`: `Q8_0 y_cos=1.0000`, `Q8_K y_cos=1.0000`, `Q4_0 y_cos=0.9952`, `Q4_K y_cos=0.9970`, `Q4_K_REP y_cos=0.9970`.
- `bench-model 1 256 512 2 2`: `F32 top1=2289`, `Q8_K_REP h_cos=0.9999 logits_cos=0.9999 top1=2289 (match=true)`, `Q4_K_REP h_cos=0.9970 logits_cos=0.9944 top1=2289 (match=true)`.
