# hl_tui

Terminal UI library for **H** (`hlc` `v0.4.0+`). Licensed under Apache-2.0.

## Features

- Colors (`default`, ANSI 16, 256-color indexed, 24-bit RGB), `Style` attributes (`bold`, `dim`, `italic`, `underline`, `reverse`), and `Cell` grid storage.
- 2D `Buffer` with Unicode UTF-8 text writing, clipping, rectangle fills, resizing, and a minimal ANSI diff renderer (`render_diff`) that emits cursor moves and SGR updates only for changed cells.
- `Rect` layout primitives with `inner`, `intersect`, and horizontal/vertical constraint splitting (`fixed`, `percent`, `fill`).
- Core widgets: bordered boxes (`single`, `double`, `rounded`, `ascii`, `none`), word-wrapped paragraphs, scrollable lists, tables, progress bars, braille/ASCII spinners, and editable `TextInputState`.
- ANSI escape sequence input parser (`parse_key_sequence`, `parse_all_keys`) supporting ASCII, UTF-8, arrows, Home/End, PageUp/PageDown, Insert/Delete, Ctrl/Alt/Shift modifiers, and F1-F12.
- POSIX raw-mode `Terminal` control (`tcgetattr`/`tcsetattr`, `ioctl TIOCGWINSZ`, alternate screen, cursor visibility) with safe non-TTY fallbacks, plus a headless double-buffered `VirtualTerminal` for deterministic testing.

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
