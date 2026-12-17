# hlgui

An immediate-mode GUI toolkit written in [H](https://github.com/buntatoes/h-lang), part of [`buntatoes/hllibs`](https://github.com/buntatoes/hllibs) and licensed under the Apache License, Version 2.0 (`Apache-2.0`).

`hlgui` builds on `hlwin`, `hlgraphics`, and `hlshaders` to provide a structured immediate-mode widget API over software 2D rendering and native desktop windows:

- **Themes, HiDPI & Shortcuts:** Theme presets (`theme_dark`, `theme_light`, `theme_high_contrast`, and `theme_with_accent`), HiDPI layout scaling (`set_scale`, `scale`, `scaled_i32`), and modifier-aware keyboard shortcuts (`shortcut`).
- **Input & Clipboard:** Full `hlwin` `WinInput` integration covering left/right/middle mouse buttons, pointer deltas, horizontal and vertical scroll wheels, modifier keys (`Shift`, `Ctrl`, `Alt`, `Super`), UTF-8 text input, navigation/editing keys, `Tab` / `Shift+Tab` keyboard focus cycling, and clipboard hooks (`set_clipboard_hooks`) with an in-memory fallback for headless rendering.
- **Containers & Clipping:** `vstack`, `hstack`, `columns`, `panel`, `panel_w`, `scroll_area` (with clip stack `push_clip`/`pop_clip`, wheel scrolling, clamping, and scrollbars), draggable `split_h` / `split_v` splitters, and `modal` (dimmed backdrop, centered dialog, close button, and `Escape` dismissal).
- **Widgets, Tooling & Overlays:** `header_bar`, `menu_bar` / `menu` / `menu_group` / `menu_item`, `tabs`, `combo_box` (deferred overlay dropdown), `context_menu` / `context_menu_for` (right-click deferred popup menu), `tooltip` / `tooltip_for_last`, `toast` (`ToastKind`: `info`, `success`, `warning`, `error`), `table` (`TableColumn`, `TableResult`, click-to-sort headers, striped/selectable rows), `tree_node` (collapsible indented hierarchy), `color_picker` (RGBA sliders, live swatch, `#RRGGBB` readout), `number_drag_i64` / `number_drag_f32` numeric scrubbers, `multiline_text_input` (optional line numbers, scrolling, multiline editing, selection clipping), `sparkline`, `plot_lines`, `button`, `compact_button`, `accent_button`, `toggle`, `checkbox`, `slider`, `progress_bar`, `label`, `muted_label`, `heading`, `subheading`, `kv_row`, `badge`, `separator`, `gradient_preview`, `viewport_box`, and `text_input` (UTF-8 cursor navigation, `Shift` selection, `Backspace`/`Delete`, `Home`/`End`, and `Ctrl+A`/`Ctrl+C`/`Ctrl+X`/`Ctrl+V`).

## How to Install

Requires the [H toolchain](https://github.com/buntatoes/h-lang) (`hlc` and `hlpkg`, `v0.4.0+`) and a checkout of [`buntatoes/hllibs`](https://github.com/buntatoes/hllibs). `hlgui` depends on sibling packages `hlwin`, `hlgraphics`, and `hlshaders`.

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

Requires `hlc` (`v0.4.0+`).

```bash
# Run headless unit and pixel-readback tests
make test

# Build and run the interactive demo
make demo
./build/hlgui-demo

# Or render a single headless frame to a PPM image
./build/hlgui-demo --headless /tmp/hlgui_demo.ppm
```

## License

Apache-2.0 (`Copyright (c) 2026 buntatoes`) — see [LICENSE](LICENSE). Version history lives in [CHANGELOG.md](CHANGELOG.md).
