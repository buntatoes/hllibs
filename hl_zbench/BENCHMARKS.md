# hl-zbench Benchmarks

All measurements on this page were recorded with `hl-zbench` (`0.2.0`) compiled with `hlc 0.3.3` (`-O3 --cpu x86-64-v3`).

## Test Environment

- **CPU:** AMD Ryzen 9 7950X (16 cores / 32 threads, `64 MiB` L3 cache across 2 CCDs)
- **OS:** Linux (`x86_64`)
- **Compiler:** `hlc 0.3.3` (`-O3 --cpu x86-64-v3`)
- **External CLI comparison tools (`--vs`):** `zstd v1.6.0`, `lz4 v1.11.1`, `gzip 1.15`, `bzip2 1.0.8`, `xz` (`XZ Utils`)
- **Test suite:** `make test` -> `2 passed, 0 failed (31 checks)`

---

## 1. General Compression Suite (`hl-zbench --zip`)

Command: `hl-zbench --zip --vs --scaling -L 1,5,9 -s 8 -T 32` (`8 MiB` synthetic `text`, `elf-x86`, and `telemetry` corpora; `4 MiB` `random` corpus):

### 1.1 Corpus Comparison (`-T32` for `hlz`, `--vs` for external CLI tools)

| Corpus | Codec | Size (B) | Ratio | Comp Speed | Dec Speed |
| :--- | :--- | ---: | ---: | ---: | ---: |
| `text` (`8 MiB`) | `hlz -1 -T32` | 475,068 | 5.7% | 2,607.6 MB/s | 2,522.3 MB/s |
| `text` (`8 MiB`) | `hlz -5 -T32` | 428,908 | 5.1% | 2,008.0 MB/s | 2,661.2 MB/s |
| `text` (`8 MiB`) | `hlz -9 -T32` | 404,000 | 4.8% | 269.9 MB/s | 2,537.7 MB/s |
| `text` (`8 MiB`) | `zstd -1` | 379,323 | 4.5% | 1,044.3 MB/s | 1,385.0 MB/s |
| `text` (`8 MiB`) | `zstd -3` | 419,692 | 5.0% | 655.3 MB/s | 1,484.1 MB/s |
| `text` (`8 MiB`) | `zstd -9` | 384,154 | 4.6% | 215.5 MB/s | 1,239.0 MB/s |
| `text` (`8 MiB`) | `lz4 -1` | 689,607 | 8.2% | 1,839.9 MB/s | 1,101.1 MB/s |
| `text` (`8 MiB`) | `gzip -1` | 505,599 | 6.0% | 678.7 MB/s | 1,173.4 MB/s |
| `text` (`8 MiB`) | `gzip -6` | 427,174 | 5.1% | 319.8 MB/s | 1,214.8 MB/s |
| `text` (`8 MiB`) | `bzip2 -9` | 287,059 | 3.4% | 11.4 MB/s | 74.7 MB/s |
| `text` (`8 MiB`) | `xz -6` | 352,448 | 4.2% | 16.8 MB/s | 518.7 MB/s |
| `elf-x86` (`8 MiB`) | `hlz -1 -T32` | 2,539,014 | 30.3% | 2,039.9 MB/s | 2,322.2 MB/s |
| `elf-x86` (`8 MiB`) | `hlz -5 -T32` | 1,738,398 | 20.7% | 1,317.6 MB/s | 2,368.0 MB/s |
| `elf-x86` (`8 MiB`) | `hlz -9 -T32` | 1,789,977 | 21.3% | 199.1 MB/s | 2,515.6 MB/s |
| `elf-x86` (`8 MiB`) | `zstd -1` | 3,676,648 | 43.8% | 731.7 MB/s | 896.1 MB/s |
| `elf-x86` (`8 MiB`) | `zstd -3` | 3,386,542 | 40.4% | 264.9 MB/s | 1,055.8 MB/s |
| `elf-x86` (`8 MiB`) | `lz4 -1` | 5,029,002 | 60.0% | 815.8 MB/s | 673.4 MB/s |
| `elf-x86` (`8 MiB`) | `xz -6` | 2,981,980 | 35.5% | 6.2 MB/s | 130.4 MB/s |
| `telemetry` (`8 MiB`) | `hlz -1 -T32` | 2,430,412 | 29.0% | 1,572.7 MB/s | 2,189.9 MB/s |
| `telemetry` (`8 MiB`) | `hlz -5 -T32` | 2,141,884 | 25.5% | 596.1 MB/s | 2,382.2 MB/s |
| `telemetry` (`8 MiB`) | `hlz -9 -T32` | 2,065,013 | 24.6% | 122.0 MB/s | 2,329.2 MB/s |
| `telemetry` (`8 MiB`) | `zstd -9` | 5,056,146 | 60.3% | 87.9 MB/s | 719.3 MB/s |
| `telemetry` (`8 MiB`) | `lz4 -1` | 7,345,339 | 87.6% | 700.9 MB/s | 627.6 MB/s |
| `telemetry` (`8 MiB`) | `xz -6` | 2,315,056 | 27.6% | 6.2 MB/s | 102.5 MB/s |
| `random` (`4 MiB`) | `hlz -1 -T32` | 4,194,536 | 100.0% | 1,015.9 MB/s | 2,460.6 MB/s |
| `random` (`4 MiB`) | `zstd -1` | 4,194,414 | 100.0% | 636.6 MB/s | 1,055.4 MB/s |
| `random` (`4 MiB`) | `lz4 -1` | 4,194,323 | 100.0% | 754.6 MB/s | 522.9 MB/s |

### 1.2 Thread Scaling (`hlz -1` and `hlz -5`)

| Threads | `text` `-1` (C / D) | `text` `-5` (C / D) | `elf-x86` `-1` (C / D) | `elf-x86` `-5` (C / D) | `telemetry` `-1` (C / D) | `telemetry` `-5` (C / D) |
| ---: | :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | 437.0 / 567.5 MB/s | 225.5 / 578.2 MB/s | 241.0 / 418.5 MB/s | 116.1 / 494.0 MB/s | 165.9 / 339.9 MB/s | 42.4 / 348.9 MB/s |
| 2 | 770.3 / 957.2 MB/s | 386.9 / 957.4 MB/s | 436.8 / 736.7 MB/s | 199.3 / 850.2 MB/s | 307.8 / 568.0 MB/s | 81.8 / 582.8 MB/s |
| 4 | 1,361.5 / 1,720.3 MB/s | 678.1 / 1,740.3 MB/s | 764.1 / 1,238.1 MB/s | 377.7 / 1,462.0 MB/s | 570.1 / 1,009.6 MB/s | 157.2 / 1,013.6 MB/s |
| 8 | 2,170.1 / 2,469.6 MB/s | 939.0 / 2,586.9 MB/s | 1,291.9 / 1,977.3 MB/s | 597.6 / 2,284.5 MB/s | 986.1 / 1,559.5 MB/s | 280.1 / 1,563.1 MB/s |
| 16 | 2,784.6 / 2,967.4 MB/s | 1,598.0 / 2,963.9 MB/s | 1,746.2 / 2,416.8 MB/s | 1,143.8 / 2,648.1 MB/s | 1,483.6 / 1,951.8 MB/s | 491.2 / 2,029.5 MB/s |
| 32 | 2,736.5 / 2,535.6 MB/s | 2,055.5 / 2,565.7 MB/s | 1,979.6 / 2,408.4 MB/s | 1,302.9 / 2,298.3 MB/s | 1,636.6 / 2,282.9 MB/s | 617.2 / 2,265.5 MB/s |

---

## 2. Tensor Suite (`hl-zbench --tensor`)

Command: `hl-zbench --tensor --vs --scaling -s 8 --shape 4096x4096 --batch 8 -T 32`

### 2.1 Lossless Tensor Corpora (`8,388,608 B` per corpus)

| Corpus | Codec | Size (B) | Ratio | Comp Speed | Dec Speed |
| :--- | :--- | ---: | ---: | ---: | ---: |
| `bf16-dense` | `hltensor HLT1 -T1` | 5,523,433 | 65.8% | 467.2 MB/s | 1,648.7 MB/s |
| `bf16-dense` | `hltensor HLT1 -T32` | 5,523,630 | 65.8% | 4,454.8 MB/s | 11,671.1 MB/s |
| `bf16-dense` | `split+hlz -1 -T32` | 6,084,807 | 72.5% | 1,457.0 MB/s | 2,131.6 MB/s |
| `bf16-dense` | `split+hlz -5 -T32` | 5,837,075 | 69.6% | 479.4 MB/s | 2,050.4 MB/s |
| `bf16-dense` | `hlz -1 -T32` | 6,523,618 | 77.8% | 1,519.8 MB/s | 2,353.6 MB/s |
| `bf16-dense` | `zstd -1` | 6,524,139 | 77.8% | 693.5 MB/s | 961.1 MB/s |
| `bf16-dense` | `zstd -9` | 6,464,319 | 77.1% | 95.3 MB/s | 729.1 MB/s |
| `bf16-dense` | `lz4 -1` | 8,388,631 | 100.0% | 1,087.2 MB/s | 699.1 MB/s |
| `bf16-dense` | `gzip -6` | 6,642,321 | 79.2% | 16.2 MB/s | 249.6 MB/s |
| `bf16-dense` | `bzip2 -9` | 5,798,263 | 69.1% | 21.0 MB/s | 32.5 MB/s |
| `bf16-dense` | `xz -6` | 5,934,880 | 70.7% | 4.4 MB/s | 73.0 MB/s |
| `bf16-sparse` (`50%` zero blocks) | `hltensor HLT1 -T1` | 2,778,048 | 33.1% | 1,099.2 MB/s | 2,999.3 MB/s |
| `bf16-sparse` (`50%` zero blocks) | `hltensor HLT1 -T32` | 2,778,245 | 33.1% | 6,365.2 MB/s | 11,131.9 MB/s |
| `bf16-sparse` (`50%` zero blocks) | `split+hlz -1 -T32` | 3,364,938 | 40.1% | 1,641.1 MB/s | 2,156.0 MB/s |
| `bf16-sparse` (`50%` zero blocks) | `split+hlz -5 -T32` | 3,164,540 | 37.7% | 711.5 MB/s | 2,149.5 MB/s |
| `bf16-sparse` (`50%` zero blocks) | `zstd -1` | 3,340,937 | 39.8% | 776.4 MB/s | 1,214.2 MB/s |
| `bf16-sparse` (`50%` zero blocks) | `bzip2 -9` | 2,977,355 | 35.5% | 37.8 MB/s | 61.0 MB/s |
| `bf16-sparse` (`50%` zero blocks) | `xz -6` | 3,134,624 | 37.4% | 6.6 MB/s | 118.9 MB/s |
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

#### Tensor Lossless Thread Scaling

| Threads | `bf16-dense` `HLT1` | `bf16-sparse` `HLT1` | `fp16-dense` `HLT1` | `fp16-dense` `split+hlz -1` | `fp32-dense` `HLT1` |
| ---: | :--- | :--- | :--- | :--- | :--- |
| 1 | 577.7 / 1,669.2 MB/s | 1,119.7 / 3,055.6 MB/s | 356.4 / 1,278.3 MB/s | 146.6 / 416.6 MB/s | 562.3 / 3,117.0 MB/s |
| 2 | 1,027.7 / 3,252.4 MB/s | 2,013.3 / 5,798.3 MB/s | 892.6 / 2,501.7 MB/s | 266.5 / 761.4 MB/s | 1,474.1 / 5,793.5 MB/s |
| 4 | 2,012.8 / 6,055.5 MB/s | 3,310.9 / 9,963.8 MB/s | 1,715.1 / 4,207.4 MB/s | 473.7 / 1,283.2 MB/s | 2,465.1 / 9,878.2 MB/s |
| 8 | 3,030.0 / 11,319.0 MB/s | 4,783.4 / 13,879.4 MB/s | 2,438.5 / 7,298.5 MB/s | 776.1 / 1,763.9 MB/s | 3,194.8 / 12,353.0 MB/s |
| 16 | 4,181.8 / 9,766.1 MB/s | 5,732.6 / 6,020.0 MB/s | 2,329.1 / 4,441.7 MB/s | 1,115.1 / 2,535.9 MB/s | 2,863.4 / 12,845.9 MB/s |
| 32 | 3,790.0 / 12,611.4 MB/s | 5,754.3 / 13,547.3 MB/s | 2,853.4 / 4,519.4 MB/s | 1,254.3 / 2,270.3 MB/s | 4,273.4 / 14,470.9 MB/s |

---

### 2.2 L3-Cached Quantization, GEMV (`M=1`), & Batched GEMM (`M=8`)

Matrix shape: `4096x4096` (`16,777,216` weights; `9.0-64.0 MiB`, resident inside `64 MiB` L3 cache across iterations). `Q8_K_REP` (`260 B/block`) and `Q4_K_REP` (`144 B/block`) report online repack timings in `Quant/Repack`:

| Format | Size (B) | vs BF16 | Quant/Repack (`1T` / `32T`) | `w_cos` | `w_rmse` | `y_cos` | GEMV `1T` | GEMV `32T` (BW) | GEMM `M=8` `32T` |
| :--- | ---: | ---: | :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| `FP32` | 67,108,864 | 200.0% | - | 1.0000 | 0.0000 | 1.0000 | 2.34 ms | 0.57 ms (`109.29 GB/s`) | 2.22 ms (`121.1 GF/s`) |
| `Q8_0` | 18,874,368 | 56.3% | 9,495 us / 1,246 us | 1.0000 | 0.0015 | 1.0000 | 0.54 ms | 0.07 ms (`242.67 GB/s`) | 0.37 ms (`731.5 GF/s`) |
| `Q8_K` | 19,136,512 | 57.0% | 18,065 us / 1,472 us | 1.0000 | 0.0018 | 1.0000 | 0.26 ms | 0.04 ms (`411.80 GB/s`) | 0.19 ms (`1,412.6 GF/s`) |
| `Q8_K_REP` | 17,039,360 | 50.8% | 1,109 us / 402 us | 1.0000 | 0.0018 | 1.0000 | 0.22 ms | 0.04 ms (`386.23 GB/s`) | 0.19 ms (`1,427.0 GF/s`) |
| `Q4_0` | 10,485,760 | 31.3% | 4,616 us / 1,194 us | 0.9956 | 0.0265 | 0.9954 | 0.65 ms | 0.11 ms (`85.44 GB/s`) | 0.43 ms (`630.2 GF/s`) |
| `Q4_K` | 9,437,184 | 28.1% | 7,742 us / 1,097 us | 0.9971 | 0.0217 | 0.9968 | 0.29 ms | 0.05 ms (`164.75 GB/s`) | 0.18 ms (`1,505.4 GF/s`) |
| `Q4_K_REP` | 9,437,184 | 28.1% | 463 us / 91 us | 0.9971 | 0.0217 | 0.9968 | 0.30 ms | 0.05 ms (`164.80 GB/s`) | 0.16 ms (`1,681.9 GF/s`) |

#### GEMV / GEMM Thread Scaling (`4096x4096`, `batch=8`)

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

Streaming `22` separate `4096x4096` layers overflows the `64 MiB` L3 cache (`>3x` L3 capacity) so every layer streams from dual-channel DDR5 DRAM (`-T32`):

| Format | Layer Size (B) | Total Working Set | Pass Time (`22` layers) | Per-Layer | Sustained DRAM BW |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `Q8_K` | 19,136,512 | 401.50 MiB | 6.32 ms | 0.29 ms | 62.01 GB/s |
| `Q8_K_REP` | 17,039,360 | 357.50 MiB | 5.62 ms | 0.26 ms | 62.09 GB/s |
| `Q4_K` | 9,437,184 | 198.00 MiB | 3.04 ms | 0.14 ms | 63.54 GB/s |
| `Q4_K_REP` | 9,437,184 | 198.00 MiB | 3.40 ms | 0.15 ms | 56.82 GB/s |

---

### 2.4 Model-Scale Shapes & Multi-Shard `.safetensors` Directory

Commands:
- `hl-zbench --tensor -s 4 --shape 14336x4096 --batch 32 -T 32` (`8B` MLP gate/up projection)
- `hl-zbench --tensor -s 4 --shape 28672x8192 --batch 16 -T 32` (`70B` MLP gate/up projection)
- `hltensor pack-st` / `unpack-st` / `eval-st -T 16` (`128.01 MiB` 2-shard `.safetensors` directory with `model.safetensors.index.json`, `4` BF16 tensors)

| Shape / Test | Format | Size (B) | Prefill GEMM (`32T`) | Cold-DRAM Sweep (`16` layers, `-T32`) |
| :--- | :--- | ---: | :--- | :--- |
| `14336x4096` (`batch=32`) | `Q8_K` | 66,977,792 | 1.57 ms (`2,393.1 GF/s`) | `1,022.00 MiB`: `16.40 ms` (`1.03 ms/layer`, `60.85 GB/s`) |
| `14336x4096` (`batch=32`) | `Q8_K_REP` | 59,637,760 | 1.53 ms (`2,462.6 GF/s`) | `910.00 MiB`: `14.56 ms` (`0.91 ms/layer`, `61.05 GB/s`) |
| `14336x4096` (`batch=32`) | `Q4_K` | 33,030,144 | 1.74 ms (`2,159.0 GF/s`) | `504.00 MiB`: `8.60 ms` (`0.54 ms/layer`, `57.23 GB/s`) |
| `14336x4096` (`batch=32`) | `Q4_K_REP` | 33,030,144 | 1.46 ms (`2,567.6 GF/s`) | `504.00 MiB`: `9.58 ms` (`0.60 ms/layer`, `51.39 GB/s`) |
| `28672x8192` (`batch=16`) | `Q8_K` | 267,911,168 | 4.64 ms (`1,619.7 GF/s`) | `4,088.00 MiB`: `64.36 ms` (`4.02 ms/layer`, `62.03 GB/s`) |
| `28672x8192` (`batch=16`) | `Q8_K_REP` | 238,551,040 | 4.07 ms (`1,845.2 GF/s`) | `3,640.00 MiB`: `58.17 ms` (`3.64 ms/layer`, `61.10 GB/s`) |
| `28672x8192` (`batch=16`) | `Q4_K` | 132,120,576 | 3.50 ms (`2,147.9 GF/s`) | `2,016.00 MiB`: `32.63 ms` (`2.04 ms/layer`, `60.34 GB/s`) |
| `28672x8192` (`batch=16`) | `Q4_K_REP` | 132,120,576 | 2.88 ms (`2,608.9 GF/s`) | `2,016.00 MiB`: `33.04 ms` (`2.06 ms/layer`, `59.59 GB/s`) |
| `128.01 MiB` 2-shard dir (`-T16`) | `HLT1` / `q8_k_rep` / `q4_k_rep` | `77,091,035` / `68,161,600` / `37,751,040` | `4,024.05 MB/s` `HLT1` (`0.335 s`) | `12,095.85 MB/s` byte-exact `unpack-st`; `1,445.64 MB/s` `q4_k_rep` |
