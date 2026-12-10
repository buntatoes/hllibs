# hl_zip (`hlz`)

A lossless compression library and CLI written in **H**, supporting `HLZ1`, `LZ4`, and `Zstandard` (RFC 8878).

`hlz` provides the multi-threaded `HLZ1` container alongside single-threaded pure-H `LZ4` and `Zstandard` frame codecs with `xxh32` / `xxh64` integrity verification.

## Features

- **`HLZ1` container:** Multi-threaded block compression (`1 MiB` default blocks at `-1`..`-6`, `2 MiB` at `-7`..`-9`), reversible x86 BCJ / `delta1` / `delta4` pre-filters, LZ77 with repeat offsets (`-1`..`-9`), 4-way interleaved 11-bit tANS, and per-block CRC-32 checks.
- **`LZ4` (`src/lz4.hln`):** Pure-H `xxh32`, bounds-checked raw `compress_block` / `decompress_block` with overlap-safe match copy, and full LZ4 frame support (header/block/content `xxh32` checksums, independent and dependent blocks, uncompressed block fallback, skippable and concatenated frames).
- **`Zstandard` RFC 8878 (`src/zstd.hln`):** Pure-H `xxh64` (low-32 content checksum), RFC 8878 decoder (skippable and concatenated frames, Raw/RLE/Compressed blocks, Raw/RLE/1-stream/4-stream/Treeless Huffman literals with direct 4-bit or FSE-compressed weights, Predefined/RLE/FSE/Repeat sequence tables, repeat offsets including the `ll == 0` case), and RFC 8878 encoder interoperable with reference `zstd`.
- **Unified `hlz` CLI:** Supports `--format <hlz|lz4|zstd>` for compression/benchmarking and auto-detects `HLZ1`, `LZ4` (`0x184D2204`), and `Zstd` (`0xFD2FB528`) magic headers (including leading skippable frames) on `-d`, `-t`, and `-l`.

## Limits

- `HLZ1` parallelizes across worker threads (`-T`); `LZ4` and `Zstandard` encode and decode single-threaded per frame in memory.
- External pre-shared dictionaries (`DictID`) are not supported for `LZ4` or `Zstandard` frames.
- `Zstandard` decompression enforces a `128 MiB` maximum window size; `Zstandard` encoding uses up to a `2 MiB` sliding window (`Single_Segment` for inputs up to `8 MiB`, `Window_Descriptor` above `8 MiB`).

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

- `hl_zip` (`src/lib.hln`) — `default_config`, `compress_bytes`, `decompress_bytes`, `parse_header`, `compress_lz4`, `decompress_lz4`, `parse_lz4_header`, `compress_zstd`, `decompress_zstd`, `parse_zstd_header`
- `hl_zip/codec` — `HLZ1` frame and block worker-pool codec
- `hl_zip/lz` — `@[nogc]` split-stream LZ77 + optimal parser
- `hl_zip/tans` — `@[nogc]` 4-way interleaved 11-bit tANS coder
- `hl_zip/filter` — `@[nogc]` reversible `bcj_x86`, `delta1`, and `delta4` transforms
- `hl_zip/lz4` — `@[nogc]` `xxh32`, raw block codec, and LZ4 frame codec
- `hl_zip/zstd` — `@[nogc]` `xxh64`, FSE/Huffman entropy primitives, and RFC 8878 Zstandard frame codec

## Building & Testing

Requires an installed `hlc` compiler (`v0.3.3+`).

```sh
make build
make test
make install   # installs hlz into ~/.local/bin/hlz
```

## CLI Usage

```sh
hlz -5 input.bin                    # compress to input.bin.hlz
hlz --format lz4 -5 input.bin       # compress to input.bin.lz4
hlz --format zstd -5 input.bin      # compress to input.bin.zst
hlz -9 -T16 archive.tar             # maximum HLZ1 compression using 16 threads
hlz -d archive.zst                  # decompress (auto-detects HLZ1 / LZ4 / Zstd)
hlz -t archive.lz4                  # verify frame integrity and checksums
hlz -l archive.zst                  # inspect frame metadata
hlz --bench --format zstd file.bin  # time compress + decompress in memory
```

## Benchmarks

See [bench/README.md](bench/README.md) for how `hlz` benchmarks are structured and how CPU, cache, and NVMe bandwidth affect throughput.

For the standalone H benchmark library, corpus generators, scaling sweeps, and side-by-side results against `zstd`, `lz4`, `gzip`, `brotli`, `bzip2`, and `xz`, see sibling package [`hl_zbench`](../hl_zbench).

## License

Apache-2.0 (`Copyright (c) 2026 buntatoes`). See [LICENSE](LICENSE).
