# hl_tui

Terminal UI library for **H** (`hlc` `v0.4.0+`). Licensed under Apache-2.0.

## Features

- Colors (`default`, ANSI 16, 256-color indexed, 24-bit RGB), `Style` attributes (`bold`, `dim`, `italic`, `underline`, `reverse`), `Cell` grid storage, and East Asian Wide / Emoji display width helpers (`char_display_width`, `str_display_width`).
- 2D `Buffer` with wide-character continuation cells, automatic orphan cleanup on partial overwrites, right-edge clipping, rectangle fills, resizing, and a minimal ANSI diff renderer (`render_diff`) that skips continuation cells and emits cursor moves and SGR updates only for changed cells.
- `Rect` layout primitives with `inner`, `intersect`, `centered`, `split_grid`, and horizontal/vertical constraint splitting (`fixed`, `percent`, `fill`, `min`, `max`, `ratio`).
- Core and dashboard widgets: bordered boxes (`single`, `double`, `rounded`, `ascii`, `none`), word-wrapped paragraphs, scrollable lists, tables, progress bars, braille/ASCII spinners, editable `TextInputState`, tab bars (`draw_tabs`), scrollbars (`draw_scrollbar`), centered modal overlays (`draw_modal`), hierarchical tree views (`draw_tree`), and scrollable log viewports with wrapping and search highlighting (`ViewportState`).
- Data visualization and plotting: block-element sparklines (`draw_sparkline`), vertical bar charts (`draw_bar_chart`), smooth eighth-block horizontal gauges (`draw_gauge`), and a sub-pixel `BrailleCanvas` (`U+2800..U+28FF`) with line, rectangle, and circle drawing.
- Terminal event parser (`parse_term_event`, `parse_all_events`, `parse_key_sequence`, `parse_all_keys`) decoding SGR 1006 and legacy X10 mouse events (clicks, releases, drags, wheel, modifiers), bracketed paste (`\x1b[200~`..`\x1b[201~`), focus gain/loss (`\x1b[I`/`\x1b[O`), and full ANSI/UTF-8 keyboard input.
- POSIX raw-mode `Terminal` control (`tcgetattr`/`tcsetattr`, `ioctl TIOCGWINSZ`, alternate screen, cursor visibility, mouse tracking, bracketed paste, focus reporting, and `read_event`) across Linux, FreeBSD, and macOS with safe non-TTY fallbacks, plus a headless double-buffered `VirtualTerminal` for deterministic testing.

## Usage

```h
import "hl_tui" as tui

def render_frame() -> String
  vt = tui.VirtualTerminal.new(40, 10)
  root = tui.rect_new(0, 0, 40, 10)
  rows = root.split_v([tui.constraint_fixed(3), tui.constraint_fill(1)])
  inner = tui.draw_box(vt.buffer(), rows[0], "Status", tui.BorderStyle.rounded)
  _ = vt.buffer().put_str(inner.x, inner.y, "Ready", tui.style_default().with_fg(tui.color_green()))
  vt.flush()
end
```

## Testing

```sh
make build test
```
