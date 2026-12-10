# hlshaders

Real-time GPU shaders, PBR materials, procedural ocean waves, raymarched fluids, and `@[nogc]` Verlet cloth physics written in H.

`hlshaders` provides validated SPIR-V 1.0 shader packs, a pure-H SPIR-V assembler, typed geometry/push-constant ABI contracts, and physics/geometry generators designed to plug into `hlgraphics/vk`.

## Modules

- `hlshaders` (`src/lib.hln`) — package root re-exporting all submodules
- `hlshaders/spv_pack` — `spirv-val`-verified SPIR-V 1.0 shaders stored in `.rodata` (`*_ptr()`, `*_slice()`, and `hlsh_fill_*`) for Cook-Torrance GGX PBR + Studio IBL, 3D SDF raymarched liquid metaballs, fullscreen quad pass, and 4-octave Gerstner ocean waves
- `hlshaders/spv_builder` — pure-H zero-dependency SPIR-V 1.0 assembler (`SpvBuilder`)
- `hlshaders/custom_shaders` — pure-H authored SPIR-V 1.0 passes built with `SpvBuilder` (unlit vertex/fragment, shadow depth vertex/fragment, fullscreen procedural sky, and ACES filmic tone mapping)
- `hlshaders/types` — C-ABI vertex/push-constant contracts (`Vertex3D`, `TexStyle`, `PushFrame`, `PushTonemap`) and `@[nogc]` SPIR-V framing validation (`spv_inspect`, `spv_validate_structure`)
- `hlshaders/materials` — physically based material presets (Titanium, Chrome, Gold, Obsidian, Velvet Crimson, Terracotta) and fluid presets
- `hlshaders/ocean` — parameterized and indexed 3D ocean grid generators for GPU Gerstner wave displacement
- `hlshaders/cloth` — `@[nogc]` 3D Verlet spring-mass cloth physics simulator with turbulent wind, gravity, pin/unpin controls, sphere/plane collisions, smooth normals, and unindexed/indexed mesh builders

## How to Install

Requires the [H toolchain](https://github.com/buntatoes/h-lang) (`hlc` and `hlpkg`, `v0.3.3+`) and a checkout of [`buntatoes/hllibs`](https://github.com/buntatoes/hllibs). No external C libraries are required at compile or link time.

Add `hlshaders` under `[dependencies]` in `h.toml`:

```toml
[dependencies]
hlshaders = "../hllibs/hlshaders"
```

Or pin the local package directory with `hlpkg`:

```sh
hlpkg pin ../hllibs/hlshaders
```

Then import modules in your H source:

```hln
import "hlshaders/spv_pack"
```

Manual page: `man 3 hlshaders` (`man/man3/hlshaders.3`).

## License

Apache-2.0 (`Copyright (c) 2026 buntatoes`) — see [LICENSE](LICENSE).
