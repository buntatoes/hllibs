# hl_zbench (`hl-zbench`)

Benchmark library and CLI tool in **H** for [`hl_zip`](../hl_zip) (`hlz`) and [`hltensor`](../hltensor), part of [`buntatoes/hllibs`](https://github.com/buntatoes/hllibs).

`hl-zbench` provides deterministic compression and tensor corpus generators, adaptive multi-iteration timing with `memcmp` round-trip verification, quantization and matmul benchmarks (`FP32`, `Q8_0`, `Q8_K`, `Q8_K_REP`, `Q4_0`, `Q4_K`, `Q4_K_REP`), L3-cached and cold-DRAM sweeps, worker-thread scaling sweeps (`--scaling`), `.safetensors` checkpoint checks, and side-by-side external CLI comparisons (`--vs` against installed `zstd`, `lz4`, `gzip`, `bzip2`, and `xz`).

## How to Install

Requires the [H toolchain](https://github.com/buntatoes/h-lang) (`hlc` and `hlpkg`, `v0.3.3+`) and a checkout of [`buntatoes/hllibs`](https://github.com/buntatoes/hllibs). Depends on sibling packages `hl_zip` and `hltensor`.

Add `hl_zbench` as a library dependency in `h.toml` or pin with `hlpkg`:

```toml
[dependencies]
hl_zbench = "../hllibs/hl_zbench"
```

```sh
hlpkg pin ../hllibs/hl_zbench --name hl_zbench
```

Install the standalone `hl-zbench` CLI binary into `~/.local/bin`:

```sh
hlpkg install ../hllibs/hl_zbench --name hl-zbench
```

Manual page: `man 3 hl-zbench` (`man/man3/hl-zbench.3`).

[src/lib.hln](src/lib.hln) exports:

- General corpora & `hlz` runner: `make_text_corpus`, `make_elf_corpus`, `make_telemetry_corpus`, `make_random_corpus`, `read_corpus_file`, `run_bench`
- Tensor corpora & `hltensor` runners: `make_bf16_dense_corpus`, `make_bf16_sparse_corpus`, `make_fp16_corpus`, `make_fp32_corpus`, `run_hlt1_bench`, `run_plane_hlz_bench`, `run_quant_matrix_suite`, `run_dram_gemv_suite`
- Utilities: `detect_cpus`, `parse_levels_arg`, `fmt_fixed1`, `fmt_fixed2`, `fmt_fixed4`, `fmt_pct`, `fmt_mbs`, `fmt_gbs`

## Building & Running

Requires `hlc` (`v0.3.3+`), `../hl_zip`, and `../hltensor`:

```sh
make build
make test
make install   # installs hl-zbench into ~/.local/bin/hl-zbench
```

```sh
hl-zbench                                            # run zip + tensor suites (4 MiB corpora)
hl-zbench --zip -L all -s 8 --scaling                # hl_zip levels 1..9 with thread scaling
hl-zbench --tensor --vs --scaling -s 8 --shape 4096x4096 -T 32
hl-zbench --vs large_file.bin                        # benchmark a file against system tools
hl-zbench path/to/model.safetensors                  # inspect, pack/unpack HLT1, and eval-st
```

## Benchmarks & Release History

- Recorded compression, tensor, matmul, thread-scaling, and cold-DRAM results live in [BENCHMARKS.md](BENCHMARKS.md).
- Version history and release notes live in [CHANGELOG.md](CHANGELOG.md).

## License

Apache-2.0 (`Copyright (c) 2026 buntatoes`). See [LICENSE](LICENSE).
