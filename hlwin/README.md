# hlwin

A lightweight windowing and input library written in H.

`hlwin` provides a native `@[nogc]` Wayland client (speaking the Wayland binary wire protocol directly over AF_UNIX with double-buffered `wl_shm`, `xdg-shell`, `wp_cursor_shape_v1`, `wp_fractional_scale_v1`, `wp_linux_drm_syncobj_v1` detection, `zwp_relative_pointer_manager_v1` / `zwp_pointer_constraints_v1` pointer lock, and `wl_data_device_manager` clipboard), a dynamic `libX11.so.6` X11 / XWayland backend, and a dynamic `user32.dll` / `gdi32.dll` Win32 backend loaded via `std/ffi`.

## Modules

- `hlwin/events` — shared input state (`WinInput` with UTF-8 text input, modifiers, editing keys, and Ctrl shortcut helpers), cursor shapes, backend enum, keymap translation helpers, and framebuffer handle
- `hlwin/wayland` — pure-H AF_UNIX Wayland client with double-buffered SHM, frame pacing, relative pointer lock, and clipboard selection
- `hlwin/x11` — dynamic `libX11.so.6` X11 / XWayland backend with pointer grab/warp lock and `CLIPBOARD` selection support
- `hlwin/win32` — dynamic `user32.dll` / `gdi32.dll` Win32 backend via `std/ffi` (compiles on Linux and probes unavailable when Win32 DLLs are absent)
- `hlwin/window` — unified `Window` abstraction with runtime backend selection, pointer lock, and clipboard APIs

## How to Install

Requires the [H toolchain](https://github.com/buntatoes/h-lang) (`hlc` and `hlpkg`, `v0.4.0+`) and a checkout of [`buntatoes/hllibs`](https://github.com/buntatoes/hllibs).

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

At runtime on Linux, the Wayland backend speaks the Wayland socket protocol directly and the X11/XWayland backend loads `libX11.so.6` dynamically. On Windows, the Win32 backend loads `user32.dll`, `gdi32.dll`, and `kernel32.dll` dynamically via `std/ffi`. Manual page: `man 3 hlwin` (`man/man3/hlwin.3`).

## License

Apache-2.0 (`Copyright (c) 2026 buntatoes`) — see [LICENSE](LICENSE).
