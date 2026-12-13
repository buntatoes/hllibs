# hllibs

Official library collection for the [H programming language](https://github.com/buntatoes/h-lang).

> [!NOTE]
> **Developer's Note:** AI was used throughout this project for coding/development.

Each directory below is an H package with its own `h.toml`, `Makefile`, `README.md`, man page (`man/man3/`), and tests. You can pin the whole repository (`hlpkg pin hllibs`, then `import "hllibs/<pkg>"`), pin an individual package subdirectory from `buntatoes/hllibs` (using `hlpkg pin <pkg>` for registered aliases or `subdir = "<pkg>"` in `h.toml`), or depend on a local checkout path (`hlpkg pin ../hllibs/<pkg>`).

## Packages

| Package | Purpose |
| :--- | :--- |
| [`hlev`](hlev) | Cross-platform `epoll` / IOCP event loop with H and C11 APIs |
| [`hlwin`](hlwin) | Wayland wire client, dynamic X11 / XWayland, and dynamic Win32 windowing with pointer lock and clipboard |
| [`hlgraphics`](hlgraphics) | 2D SDF canvas, FreeType text rasterizer, CPU/Vulkan 3D renderer, and GPU probe |
| [`hlgui`](hlgui) | Immediate-mode GUI toolkit (`scroll_area`, `tabs`, `combo_box`, `modal`, `context_menu`, `text_input`) on `hlwin` and `hlgraphics` |
| [`hlshaders`](hlshaders) | SPIR-V 1.0 shader packs, pure-H assembler, PBR materials, ocean mesh, and Verlet cloth |
| [`hltensor`](hltensor) | Tensor compression, quantized GEMV/GEMM kernels, `.safetensors` I/O, BPE tokenizer, and LLM inference |
| [`hl_zip`](hl_zip) | Parallel `HLZ1`, `LZ4`, and `Zstandard` (RFC 8878) lossless compression (`hlz` CLI and library) |
| [`hl_zbench`](hl_zbench) | Compression and tensor benchmark library and `hl-zbench` CLI |
| [`hl_crypto`](hl_crypto) | SHA-384/512, SHA-3, HMAC, HKDF, PBKDF2, Argon2id, BLAKE3, ChaCha20/XChaCha20-Poly1305, AES-128/256-GCM, X25519, and Ed25519 |
| [`hl_cli`](hl_cli) | Declarative CLI flags, options, subcommands, `--help` generator, and shell completions |
| [`hl_datetime`](hl_datetime) | Gregorian calendar dates, durations, UTC/offset arithmetic, RFC 3339, and HTTP dates |
| [`hl_yaml`](hl_yaml) | YAML subset parser, anchors and merges, multi-document streams, writer, and typed accessors |
| [`hl_image`](hl_image) | Pure-H RGBA8 image buffer with PNG (8/16-bit, Adam7), JPEG, QOI, TGA, BMP, PPM, bicubic resize, and 3x3 filters |
| [`hl_sqlite`](hl_sqlite) | Dynamic SQLite3 driver (`libsqlite3` / `sqlite3.dll`) via `std/ffi` with WAL, migrations, statement cache, and custom scalar functions |
| [`hl_ws`](hl_ws) | RFC 6455 WebSocket framing, `permessage-deflate`, streaming fragments, heartbeat tracking, `ws://`/`wss://` client, and TCP server |
| [`hl_linalg`](hl_linalg) | `@[nogc]` 2D/3D/4D vectors, `Mat3`/`Mat4`, quaternions, rays/planes/frustums/AABBs, and `F64` variants |
| [`hl_pool`](hl_pool) | Thread pool, `WaitGroup`, `Barrier`, `Once`, `RwLock`, `Semaphore`, `Latch`, `Channel[T]`, `Future[T]`, and `TaskScope` |
| [`hl_audio`](hl_audio) | `@[nogc]` sample DSP, WAV/QOA/FLAC codecs, biquad/delay/reverb, 3D spatial audio, ring buffer, mixer, and dynamic OS audio sinks |
| [`hl_ecs`](hl_ecs) | Generational entity allocator, sparse-set stores, change-detection ticks, staged `Scheduler`, `Hierarchy`, `CommandBuffer`, and queries |
| [`hl_gamepad`](hl_gamepad) | Normalized gamepad input, stick deadzones, Linux `evdev`, Windows XInput probe, and `GamepadManager` |
| [`hl_markdown`](hl_markdown) | CommonMark and GFM Markdown parser with safe HTML and plain-text renderers |
| [`hl_physics`](hl_physics) | `@[nogc]` 2D/3D collision shapes, `Obb2D`, sweeps, flat BVH, layers/sensors, sleeping, 3D joints, and rigid-body simulation |
| [`hl_wire`](hl_wire) | MessagePack, CBOR (RFC 8949), and Protobuf binary wire codecs with dynamic `WireVal` tree |
| [`hl_xml`](hl_xml) | Streaming XML 1.0 tokenizer, DOM tree, entity codec, and serializer |
| [`hl_gltf`](hl_gltf) | Pure-H glTF 2.0 and GLB v2 asset loader with interleaved accessors, PBR materials, animations, and world transforms |
| [`hl_tui`](hl_tui) | Terminal UI library with 2D cell buffer, minimal ANSI diff renderer, layout splits, widgets, key parser, and `VirtualTerminal` |
| [`hl_web`](hl_web) | HTTP/1.1 web framework with `:param`/`*wildcard` router, middleware, query/form/multipart parsers, static files, SSE, and keep-alive server |
| [`hl_redis`](hl_redis) | Pure-H Redis RESP2/RESP3 wire codec and TCP/TLS client with pipelining, transactions, and pub/sub |

## Documentation

Full package guides, usage examples, and architecture notes live in the [wiki](wiki/Home.md). Version history is tracked in [CHANGELOG.md](CHANGELOG.md) and [GitHub Releases](https://github.com/buntatoes/hllibs/releases). Each package also ships its own `README.md` and `man/man3/<pkg>.3` manual page.

## Running Tests

```sh
make test
make test-c
make clean
```

`make test` runs each package's test suite, `make test-c` builds `libhlev.so` and `libhlev.a` and runs the `hlev` C11 smoke tests against `hlev/include/hlev.h`, and `make clean` removes `build/` directories across all packages.

## CLI Tools and C ABI Targets

Individual packages provide targets for standalone binaries and libraries:

```sh
make -C hl_zip install     # builds and installs hlz and hl-zip(3) into PREFIX (default ~/.local)
make -C hl_zbench install  # builds and installs hl-zbench and hl-zbench(3) into PREFIX
make -C hltensor cli       # builds hltensor/build/hltensor
make -C hlgui demo         # builds hlgui/build/hlgui-demo
make -C hlev shared static # builds hlev/build/libhlev.so and hlev/build/libhlev.a
```

See each package's `README.md`, `Makefile`, and man page for API usage, dependencies, and install options.

## License

Apache License, Version 2.0 (`Copyright (c) 2026 buntatoes`). See [LICENSE](LICENSE).
