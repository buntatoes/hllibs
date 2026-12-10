# hlgraphics

A 2D rendering, typography, and GPU capability library written in H.

`hlgraphics` provides a low-level `@[nogc]` ARGB8888 canvas with SDF shapes, gradients, shadows, anti-aliased FreeType text (with a built-in 8x8 fallback font), and Vulkan hardware/driver detection with WSI quirk profiles for AMD, NVIDIA, and Intel GPUs.

## Modules

- `hlgraphics/color` — ARGB8888 color math, alpha blending, interpolation, and dark/light themes
- `hlgraphics/font8x8` — embedded 8x8 ASCII fallback bitmap font
- `hlgraphics/font` — dynamic `libfreetype.so.6` glyph rasterizer and alpha bitmap cache
- `hlgraphics/canvas` — `@[nogc]` 2D framebuffer renderer, clip stack, gradients, shadows, and PPM export
- `hlgraphics/gpu` — dynamic `libvulkan.so.1` device probe and AMD / NVIDIA / Intel WSI quirk classification

## How to Install

Requires the [H toolchain](https://github.com/buntatoes/h-lang) (`hlc` and `hlpkg`, `v0.3.3+`) and a checkout of [`buntatoes/hllibs`](https://github.com/buntatoes/hllibs).

Add `hlgraphics` under `[dependencies]` in `h.toml`:

```toml
[dependencies]
hlgraphics = "../hllibs/hlgraphics"
```

Or pin the local package directory with `hlpkg`:

```sh
hlpkg pin ../hllibs/hlgraphics
```

Then import modules in your H source:

```hln
import "hlgraphics/canvas"
```

Software canvas rendering works standalone with the embedded 8x8 bitmap font. Optional runtime backends dynamically load `libfreetype.so.6` (`hlgraphics/font`) and `libvulkan.so.1` (`hlgraphics/gpu`, `hlgraphics/vk`). Manual page: `man 3 hlgraphics` (`man/man3/hlgraphics.3`).

## License

Apache-2.0 (`Copyright (c) 2026 buntatoes`) — see [LICENSE](LICENSE).
