# Changelog

## 0.2.0

- Split low-level rendering/typography/GPU detection into `hlgraphics` and Wayland/X11 windowing into `hlwin`, linked in `h.toml` via `hlpkg`.
- Upgraded visual styling with anti-aliased FreeType typography (with 8x8 fallback), linear gradients, feathered SDF shadows, crisp top highlights, anti-aliased checkmarks, cursor shapes, and modern dark/light themes.
- Added new immediate-mode widgets: `header_bar`, `badge`, `tabs`, `toggle`, `columns`, `panel_w`, `kv_row`, `compact_button`, and `gradient_preview`.
- Added XWayland / X11 support (`--backend=auto|wayland|xwayland|x11` and `HLGUI_BACKEND`) alongside double-buffered Wayland SHM.
- Added interactive GPU & WSI Inspector tab displaying live Vulkan hardware detection and NVIDIA (proprietary & NVK), Intel (ANV), and AMD (RADV) WSI quirk policies.
- Added live **Shaders & Physics** tab linking `hlshaders` via `hlpkg` onto `hlgraphics/vk`: 64-step 3D SDF raymarched Liquid Mercury metaballs, 4-octave Gerstner 3D Ocean waves, `@[nogc]` Verlet 3D Cloth physics with Cook-Torrance GGX PBR, and switchable PBR materials.

## 0.1.0

- Initial `hlgui` prototype written in H (`src/color.hln`, `src/font8x8.hln`, `src/canvas.hln`, `src/wayland.hln`, `src/ui.hln`, `examples/demo.hln`).
- Added `@[nogc]` 2D SDF framebuffer renderer, native Linux Wayland AF_UNIX client (`wl_shm` + `xdg-shell` + `wl_seat`), immediate-mode widget toolkit, headless PPM export, and unit tests.
