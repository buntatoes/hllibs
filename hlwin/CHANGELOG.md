# Changelog

## 0.1.0

- Initial release of `hlwin` (`Apache-2.0`).
- Added native pure-H AF_UNIX Wayland client with double-buffered `wl_shm`, `wl_buffer.release` tracking, `wl_surface.frame` pacing, `wp_cursor_shape_v1`, `wp_fractional_scale_v1`, `wp_linux_drm_syncobj_v1` detection, pointer scroll, and keyboard input (`src/wayland.hln`).
- Added dynamic `libX11.so.6` X11 / XWayland backend with 32-bit `XPutImage`, resize handling, cursor shapes, mouse/scroll, and `XLookupString` keyboard input (`src/x11.hln`).
- Added unified `Window` API with `auto` / `wayland` / `x11` / `xwayland` backend selection (`src/window.hln`).
