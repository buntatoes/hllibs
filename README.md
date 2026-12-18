# hllibs

[![License: Apache-2.0](https://img.shields.io/badge/License-Apache_2.0-blue.svg)](LICENSE)

Official library collection for the [H programming language](https://github.com/buntatoes/h-lang). It provides packages for desktop graphics, GPU compute, game simulation, networking, cryptography, compression, data formats, concurrency, and tensor inference.

> [!NOTE]
> **Developer's Note:** AI was used throughout development of this project.

## Quick Start

Pin an individual package with `hlpkg`:

```sh
hlpkg pin hl_image
hlpkg sync --locked
```

Then import it in H:

```hln
import "hl_image" as img
```

You can also pin the entire collection (`hlpkg pin hllibs`) and import packages as `"hllibs/<pkg>"`, or point `h.toml` at a local checkout. See [Getting Started](wiki/Getting-Started.md) for setup details and submodule imports.

## Packages

Browse package guides and API summaries in the [wiki](wiki/Home.md):

- [Desktop and Graphics](wiki/Desktop-and-Graphics.md): `hlwin`, `hlgpu`, `hlgraphics`, `hlgui`, `hlshaders`, `hlflock`, `hl_image`, `hl_gltf`, `hl_tui`
- [Game and Simulation](wiki/Game-and-Simulation.md): `hl_linalg`, `hl_physics`, `hl_ecs`, `hl_audio`, `hl_gamepad`
- [Networking and Web](wiki/Networking-and-Web.md): `hlev`, `hl_web`, `hl_ws`, `hl_redis`, `hl_sqlite`, `hl_nogc_io`
- [Data, Crypto, and Compression](wiki/Data-Crypto-and-Compression.md): `hl_crypto`, `hl_zip`, `hl_zbench`, `hl_wire`, `hl_yaml`, `hl_xml`, `hl_markdown`
- [Concurrency, CLI, and AI](wiki/Concurrency-CLI-and-AI.md): `hl_pool`, `hl_cli`, `hl_datetime`, `hltensor`

## Testing and Building

From the repository root:

```sh
make test     # run every package test suite
make test-c   # build libhlev and run hlev C11 smoke tests
make clean    # remove build directories
```

Several packages also ship CLI binaries and C ABI targets. See [Getting Started](wiki/Getting-Started.md) or each package's `README.md` and `man/man3/<pkg>.3` manual page for build and install targets.

## Documentation

- [Wiki](wiki/Home.md): package guides and usage examples
- [CHANGELOG.md](CHANGELOG.md): version history
- [CONTRIBUTING.md](CONTRIBUTING.md): build, test, and contribution guidelines
- [GitHub Releases](https://github.com/buntatoes/hllibs/releases): release archives

## License

Apache License, Version 2.0 (`Copyright (c) 2026 buntatoes`). See [LICENSE](LICENSE). `hlgpu` is licensed under the [BSD 3-Clause License](hlgpu/LICENSE).
