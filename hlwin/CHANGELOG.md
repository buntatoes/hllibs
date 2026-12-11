# Changelog

## 0.2.0

- Added left, right (`0x111` / X11 button 3), and middle (`0x112` / X11 button 2) mouse button state and per-frame pressed/released edges (`MouseButton`, `win_input_set_button`, `win_input_button_down/pressed/released`), `mouse_dx`/`mouse_dy` motion deltas, horizontal `scroll_x`, `mouse_inside` enter/leave tracking, `ctrl_down`/`alt_down` modifier states, `f11_pressed` (`KEY_F11` / `XK_F11`), `wl_display.error` decoding, strict sequential `new_id` allocation for `wp_fractional_scale_manager_v1`, and cross-compositor fullscreen window APIs (`window_open_mode`, `window_set_fullscreen`, `window_is_fullscreen`, Wayland pre-map + post-map `xdg_toplevel.set_fullscreen` + `wl_surface.commit` for Hyprland/KDE/GNOME, and X11 pre-map/post-map `_NET_WM_STATE_FULLSCREEN`) (`src/events.hln`, `src/wayland.hln`, `src/x11.hln`, `src/window.hln`, `tests/hlwin_test.hln`).

## 0.1.0

- Initial release of `hlwin` (`Apache-2.0`).
- Added native pure-H AF_UNIX Wayland client with double-buffered `wl_shm`, `wl_buffer.release` tracking, `wl_surface.frame` pacing, `wp_cursor_shape_v1`, `wp_fractional_scale_v1`, `wp_linux_drm_syncobj_v1` detection, pointer scroll, and keyboard input (`src/wayland.hln`).
- Added dynamic `libX11.so.6` X11 / XWayland backend with 32-bit `XPutImage`, resize handling, cursor shapes, mouse/scroll, and `XLookupString` keyboard input (`src/x11.hln`).
- Added unified `Window` API with `auto` / `wayland` / `x11` / `xwayland` backend selection (`src/window.hln`).
