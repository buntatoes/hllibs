# hlwin

A lightweight Linux windowing and input library written in H.

`hlwin` provides a native `@[nogc]` Wayland client (speaking the Wayland binary wire protocol directly over AF_UNIX with double-buffered `wl_shm`, `xdg-shell`, `wp_cursor_shape_v1`, `wp_fractional_scale_v1`, and `wp_linux_drm_syncobj_v1` detection) alongside an X11 / XWayland backend loaded dynamically via `libX11.so.6`.

## Modules

- `hlwin/events` — shared input events, cursor shapes, backend enum, and framebuffer handle
- `hlwin/wayland` — pure-H AF_UNIX Wayland client with double-buffered SHM and frame pacing
- `hlwin/x11` — dynamic `libX11.so.6` X11 / XWayland backend
- `hlwin/window` — unified `Window` abstraction with automatic Wayland / XWayland selection

## How to Install

Requires the [H toolchain](https://github.com/buntatoes/h-lang) (`hlc` and `hlpkg`, `v0.3.3+`) and a checkout of [`buntatoes/hllibs`](https://github.com/buntatoes/hllibs).

Add `hlwin` under `[dependencies]` in `h.toml`:

```toml
[dependencies]
hlwin = "../hllibs/hlwin"
```

Or pin the local package directory with `hlpkg`:

```sh
hlpkg pin ../hllibs/hlwin
```

Then import it in your H source:

```hln
import "hlwin/window"
```

At runtime on Linux, the Wayland backend speaks the Wayland socket protocol directly and the X11/XWayland backend loads `libX11.so.6` dynamically. Manual page: `man 3 hlwin` (`man/man3/hlwin.3`).

## License

Apache-2.0 (`Copyright (c) 2026 buntatoes`) — see [LICENSE](LICENSE).
