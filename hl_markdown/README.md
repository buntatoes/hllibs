# hl_markdown

CommonMark + GFM Markdown parser, safe HTML renderer, and plain-text renderer for **H** (`hlc` `v0.3.3+`). Licensed under Apache-2.0.

## Supported Features

- **Block constructs** (`MdDoc`, `MdBlock`):
  - ATX headings (`#` through `######`, optional closing `#` sequence) and Setext headings (`===`, `---`), plus thematic breaks (`---`, `***`, `___`).
  - Fenced code blocks (` ``` ` and `~~~` with matching `>=` fence-length close and info strings) and 4-space indented code blocks.
  - Blockquotes (`>`) with arbitrary nested blocks including nested quotes, lists, and fenced code blocks.
  - Unordered (`-`, `*`, `+`) and ordered (`1.`, `1)`) lists (tight/loose tracking, custom start numbers, nested lists) and GFM task list checkboxes (`- [ ]`, `- [x]`, `- [X]`).
  - GFM pipe tables (`| h |` + separator `:---`, `:---:`, `---:` alignment, optional outer pipes, escaped `\|`).
  - Link reference definitions (`[label]: url "title"`) and raw HTML blocks.
- **Inline constructs** (`MdInline`):
  - `*em*`/`_em_`, `**strong**`/`__strong__` (CommonMark flanking and rule-of-3), and `~~strike~~`.
  - Single- and multi-backtick inline code spans (`` ``a ` b`` ``).
  - Inline links `[text](url "title")`, reference links, images `![alt](src "title")`, URI/email autolinks `<https://...>`, backslash ASCII punctuation escapes, and soft/hard line breaks (`  \n`, `\\\n`).
- **Renderers**:
  - `to_html(doc, opts)` with `MdHtmlOptions` (`escape_raw_html` default `true`, `safe_links_only` default `true` blocking `javascript:`/`data:`/`vbscript:` schemes, optional `heading_ids` slug generation with deduplication, and `hard_breaks`).
  - `to_plain_text(doc)` stripping markup to readable plain text.
- **Limits**: block and inline recursion depth is bounded to `128`; Setext headings do not support multi-paragraph content inside footnotes or YAML frontmatter parsing.

## Usage

```h
import "hl_markdown" as md

def example() -> Void
  doc = md.parse("# Hello\n\n- [x] **Ready** with `code`\n")
  opts = md.MdHtmlOptions.new(true, true, true, false)
  _ = md.to_html(doc, opts)
  _ = md.to_plain_text(doc)
end
```

## Testing

```sh
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
