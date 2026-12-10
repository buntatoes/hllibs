# hltensor

Tensor compression, quantization, packed matrix kernels, and streaming `.safetensors` I/O library for **H**.

## How to Install

Requires the [H toolchain](https://github.com/buntatoes/h-lang) (`hlc` and `hlpkg`, `v0.3.3+`) and a checkout of [`buntatoes/hllibs`](https://github.com/buntatoes/hllibs).

Add `hltensor` as a library dependency in `h.toml` or pin with `hlpkg`:

```toml
[dependencies]
hltensor = "../hllibs/hltensor"
```

```sh
hlpkg pin ../hllibs/hltensor
```

Install the standalone `hltensor` CLI binary into `~/.local/bin` (or build from a local checkout):

```sh
hlpkg install ../hllibs/hltensor --name hltensor
# Or from hllibs/hltensor:
make cli
```

Manual page: `man 3 hltensor` (`man/man3/hltensor.3`).

Import the unified entry point or individual modules in H:

```hln
import "hltensor" as hlt
import "hltensor/quant" as quant
```

- **Plane transforms & conversions (`src/plane.hln`):**
  - `BF16`, `FP16`, and `FP32` byte-plane splitting (`bf16_split_forward`/`inverse`, `fp16_split_forward`/`inverse`, `fp32_split_forward`/`inverse`).
  - `HLT1` lossless `BF16` packing (`bf16_pack_slice`, `bf16_unpack_slice`) with top-15 4-bit exponent packing (`mode_bf16_nib`), 64-byte sparse zero-block bitmap compression (`mode_bf16_zblk`), and raw fallback (`mode_raw`).
  - Scalar and bulk IEEE `BF16`/`FP16` <-> `F32` conversions (`f32_to_bf16`, `bf16_to_f32`, `f32_to_fp16`, `fp16_to_f32`, `bf16_buffer_to_f32`, `f32_buffer_to_bf16`, `fp16_buffer_to_f32`, `f32_buffer_to_fp16`).
- **Quantization, metrics, & `QuantPool` (`src/quant.hln`):**
  - `Q8_0` (`36 B` / 32 weights), `Q4_0` (`20 B` / 32 weights), `Q8_K` (`292 B` / 256 weights), and `Q4_K` (`144 B` / 256 weights) quantize, dequantize, and dot-product kernels.
  - Streaming and tensor-level RMSE, cosine similarity, and max-abs-error metrics (`MetricsAccum`, `compare_f32_tensors`).
  - Reusable multi-threaded `QuantPool` for parallel quantization (`pool.quantize` / `quantize_dispatch`), 4-row register-tiled GEMV (`pool.gemv` / `gemv_dispatch`), and 4-token-tiled batched GEMM (`pool.gemm` / `gemm_dispatch`).
- **Streaming `.safetensors` (`src/safetensors.hln`):**
  - `inspect_safetensors_file`, `pack_safetensors_file` (`HLTS` archive + `CRC32` + round-trip check), `unpack_safetensors_file` (restores byte-identical `.safetensors`), and bounded-memory chunked `eval_safetensors_file`.

Cross-codec and matrix benchmarks live in sibling package [`hl_zbench`](../hl_zbench) (`hl-zbench --tensor`).

## Building & Running

Requires `hlc` (`v0.3.3+`):

```sh
make build   # compile library check (build/hltensor.o)
make test    # run unit tests
make cli     # build standalone CLI (build/hltensor)

./build/hltensor inspect path/to/model.safetensors
./build/hltensor pack-st path/to/model.safetensors [out.hlt]
./build/hltensor unpack-st model.hlt restored.safetensors
./build/hltensor eval-st path/to/model.safetensors [max_tensors]
./build/hltensor bench
```

## License

Apache-2.0 (`Copyright (c) 2026 buntatoes`). See [LICENSE](LICENSE).
