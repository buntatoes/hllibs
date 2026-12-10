# hl_zip (`hlz`)

A lossless parallel compression library and CLI written in **H**.

`hlz` combines reversible block pre-filters, multi-level LZ77 with repeat offsets, and a 4-way interleaved tANS entropy coder in a CRC-32-verified container (`HLZ1`).

## Features

- **Parallel independent blocks:** Splits inputs across worker threads (`1 MiB` default blocks at `-1`..`-6`, `2 MiB` at `-7`..`-9`).
- **Reversible pre-filters:** Automatic or manual selection across x86 `E8`/`E9` 25-bit bijective BCJ (`bcj`), byte-wise delta (`delta1`), and 4-byte stride delta (`delta4`).
- **Multi-level LZ77 (`-1` to `-9`):** Greedy direct-hash (`-1`..`-2`), lazy hash-chain (`-3`..`-5`), and backward DP optimal parser (`-6`..`-9` / `--ultra`) with bit-packed offset slots.
- **4-way interleaved tANS:** 11-bit (`L = 2048`) entropy coding across literals, sequence tags, and offset slots, with automatic `store` fallback on incompressible blocks.
- **Integrity checks:** Per-block CRC-32 verification and strict header/payload bounds checking.

## How to Install

Requires the [H toolchain](https://github.com/buntatoes/h-lang) (`hlc` and `hlpkg`, `v0.3.3+`) and a checkout of [`buntatoes/hllibs`](https://github.com/buntatoes/hllibs).

Add `hl_zip` as a library dependency in `h.toml` or pin with `hlpkg`:

```toml
[dependencies]
hl_zip = "../hllibs/hl_zip"
```

```sh
hlpkg pin ../hllibs/hl_zip --name hl_zip
```

Install the standalone `hlz` CLI binary into `~/.local/bin`:

```sh
hlpkg install ../hllibs/hl_zip --name hlz
```

Manual page: `man 3 hl-zip` (`man/man3/hl-zip.3`).

Available modules:

- `hl_zip` (`src/lib.hln`) — `default_config`, `compress_bytes`, `decompress_bytes`, `parse_header`
- `hl_zip/codec` — `HLZ1` frame and block worker-pool codec
- `hl_zip/lz` — `@[nogc]` split-stream LZ77 + optimal parser
- `hl_zip/tans` — `@[nogc]` 4-way interleaved 11-bit tANS coder
- `hl_zip/filter` — `@[nogc]` reversible `bcj_x86`, `delta1`, and `delta4` transforms

## Building & Testing

Requires an installed `hlc` compiler (`v0.3.3+`).

```sh
make build
make test
make install   # installs hlz into ~/.local/bin/hlz
```

## CLI Usage

```sh
hlz -5 input.bin              # compress to input.bin.hlz
hlz -9 -T16 archive.tar       # maximum compression using 16 threads
hlz -d input.bin.hlz          # decompress to input.bin
hlz -t input.bin.hlz          # verify CRC-32 integrity
hlz -l input.bin.hlz          # inspect frame and block metadata
hlz --bench large_file.bin    # time compress + decompress in memory
```

## Benchmarks

See [bench/README.md](bench/README.md) for how `hlz` benchmarks are structured and how CPU, cache, and NVMe bandwidth affect throughput.

For the standalone H benchmark library, corpus generators, scaling sweeps, and side-by-side results against `zstd`, `lz4`, `gzip`, `brotli`, `bzip2`, and `xz`, see sibling package [`hl_zbench`](../hl_zbench).

## License

Apache-2.0 (`Copyright (c) 2026 buntatoes`). See [LICENSE](LICENSE).
