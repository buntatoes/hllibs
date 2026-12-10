# hlgui

An immediate-mode GUI prototype written from scratch in [H](https://github.com/buntatoes/h-lang), part of [`buntatoes/hllibs`](https://github.com/buntatoes/hllibs) and licensed under the Apache License, Version 2.0 (`Apache-2.0`).

`hlgui` is meant to show what H can do at both the low level and the high level in the same codebase:

- **Low level (`@[nogc]`):** Direct Linux Wayland wire protocol over Unix sockets (`xdg-shell`, `wl_shm` shared-memory buffers, `wl_seat` pointer and keyboard input), a zero-GC 2D software framebuffer with SDF rounded rectangles and alpha blending, and an embedded bitmap font.
- **High level:** An ergonomic immediate-mode widget API using closures, classes, string interpolation, and structured layout containers (`panel`, `vstack`, `hstack`, `label`, `button`, `checkbox`, `slider`, `progress_bar`, `text_input`).

## How to Install

Requires the [H toolchain](https://github.com/buntatoes/h-lang) (`hlc` and `hlpkg`, `v0.3.3+`) and a checkout of [`buntatoes/hllibs`](https://github.com/buntatoes/hllibs). `hlgui` depends on sibling packages `hlwin`, `hlgraphics`, and `hlshaders`.

Declare `hlgui` in `h.toml`:

```toml
[dependencies]
hlgui = "../hllibs/hlgui"
```

Or pin the local package directory with `hlpkg`:

```sh
hlpkg pin ../hllibs/hlgui
```

Import the UI toolkit module in your H source:

```hln
import "hlgui/ui"
```

Manual page: `man 3 hlgui` (`man/man3/hlgui.3`).

## Building & Running

Requires `hlc` (`v0.3.3+`).

```bash
# Run unit and pixel-readback tests
make test

# Build and run the interactive Wayland demo
make demo
./build/hlgui-demo

# Or render a single headless frame to a PPM image
./build/hlgui-demo --headless /tmp/hlgui_demo.ppm
```

## License

Apache-2.0 (`Copyright (c) 2026 buntatoes`) — see [LICENSE](LICENSE). Version history lives in [CHANGELOG.md](CHANGELOG.md).
