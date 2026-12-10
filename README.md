# hllibs

Official library collection for the [H programming language](https://github.com/buntatoes/h-lang).

Each directory below is an H package with its own `h.toml`, `Makefile`, documentation, and tests. You can pin the whole repository (`hlpkg pin hllibs`, then `import "hllibs/<pkg>"`) or pin any individual package (`hlpkg pin <pkg>`, which resolves its `subdir` inside `buntatoes/hllibs`).

## Packages

| Package | Purpose |
| :--- | :--- |
| [`hlev`](hlev) | Cross-platform `epoll` / IOCP event loop with H and C11 APIs |
| [`hlwin`](hlwin) | Wayland wire client and dynamic X11 / XWayland windowing |
| [`hlgraphics`](hlgraphics) | 2D SDF canvas, FreeType text rasterizer, and Vulkan 3D helpers |
| [`hlgui`](hlgui) | Immediate-mode GUI widgets built on `hlwin`, `hlgraphics`, and `hlshaders` |
| [`hlshaders`](hlshaders) | SPIR-V 1.0 shader packs, PBR materials, ocean mesh, and Verlet cloth |
| [`hltensor`](hltensor) | Quantized tensor ops, GEMV/GEMM kernels, `.safetensors` I/O, and tokenizer |
| [`hl_zip`](hl_zip) | Parallel `HLZ1` lossless block compressor (`hlz` CLI and `hl_zip` library) |
| [`hl_zbench`](hl_zbench) | Compression and tensor benchmark library and CLI |
| [`hl_crypto`](hl_crypto) | SHA-512, HMAC-SHA256/512, HKDF-SHA256, BLAKE3, and ChaCha20-Poly1305 |
| [`hl_cli`](hl_cli) | Declarative CLI flags, options, subcommands, and `--help` generator |
| [`hl_datetime`](hl_datetime) | Gregorian calendar dates, UTC/offset arithmetic, RFC 3339, and HTTP dates |
| [`hl_yaml`](hl_yaml) | YAML subset parser, writer, and typed accessors |
| [`hl_image`](hl_image) | Pure-H RGBA image buffer with PNG, QOI, PPM P6, and resize helpers |
| [`hl_sqlite`](hl_sqlite) | Dynamic SQLite3 driver (`libsqlite3` / `sqlite3.dll`) via `std/ffi` |
| [`hl_ws`](hl_ws) | RFC 6455 WebSocket frame codec and TCP client/server connection |
| [`hl_linalg`](hl_linalg) | `@[nogc]` 2D/3D/4D vectors, matrices, quaternions, and AABB geometry |
| [`hl_pool`](hl_pool) | Thread pool, `WaitGroup`, `Barrier`, `Once`, `RwLock`, and `TaskScope` |

## Running Tests

```sh
make test
make test-c
```

## License

Apache License, Version 2.0 (`Copyright (c) 2026 buntatoes`). See [LICENSE](LICENSE).
