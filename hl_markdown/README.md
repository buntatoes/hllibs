# hl_markdown

CommonMark + GFM Markdown parser, safe HTML renderer, canonical Markdown serializer, and plain-text renderer for **H** (`hlc` `v0.3.3+`). Licensed under Apache-2.0.

## Supported Features

- **Frontmatter** (`parse_with_frontmatter`, `MdParsedDoc`, `MdFrontmatter`, `FrontmatterKind`):
  - Extracts leading YAML (`---` ... `---` or `...`) and TOML (`+++` ... `+++`) frontmatter blocks with optional UTF-8 BOM and CRLF normalization, returning raw metadata and 0-based `body_start_line`. Unclosed frontmatter fences fall back to normal Markdown parsing.
- **Block constructs** (`MdDoc`, `MdBlock`):
  - ATX headings (`#` through `######`, optional closing `#` sequence) and Setext headings (`===`, `---`), plus thematic breaks (`---`, `***`, `___`).
  - Fenced code blocks (` ``` ` and `~~~` with matching `>=` fence-length close and info strings) and 4-space indented code blocks.
  - Blockquotes (`>`) with arbitrary nested blocks including nested quotes, lists, and fenced code blocks.
  - Unordered (`-`, `*`, `+`) and ordered (`1.`, `1)`) lists (tight/loose tracking, custom start numbers, nested lists) and GFM task list checkboxes (`- [ ]`, `- [x]`, `- [X]`).
  - GFM pipe tables (`| h |` + separator `:---`, `:---:`, `---:` alignment, optional outer pipes, escaped `\|`).
  - GFM footnotes (`[^label]: content` with multi-line 4-space indented continuations, referenced via `[^label]` with 1-based appearance numbering, `<sup class="footnote-ref">`, `<section class="footnotes">`, and `↩` back-links; unreferenced definitions are omitted from HTML output).
  - Link reference definitions (`[label]: url "title"`) and raw HTML blocks.
- **Inline constructs** (`MdInline`):
  - `*em*`/`_em_`, `**strong**`/`__strong__` (CommonMark flanking and rule-of-3), and `~~strike~~`.
  - Single- and multi-backtick inline code spans (`` ``a ` b`` ``).
  - Inline links `[text](url "title")`, reference links, images `![alt](src "title")`, URI/email autolinks `<https://...>`, footnote references `[^label]`, backslash ASCII punctuation escapes, and soft/hard line breaks (`  \n`, `\\\n`).
- **Renderers & AST Tools**:
  - `to_html(doc, opts)` and `to_html_with_code_hook(doc, opts, code_renderer)` with `MdHtmlOptions`: `escape_raw_html` (default `true`), `safe_links_only` (default `true`, blocking `javascript:`/`vbscript:`/`data:` schemes including whitespace and entity obfuscations), `heading_ids` (default `false`), `hard_breaks` (default `false`), `autolink_literals` (default `true`, GFM §6.9 bare `http://`/`https://`/`www.`/email autolinking with trailing punctuation and unmatched `)` trimming), and optional `smart_punctuation` (default `false`, converting `---`, `--`, `...`, and straight quotes outside code spans/blocks). Use `.with_autolink_literals(on)` and `.with_smart_punctuation(on)` to toggle.
  - `extract_toc(doc)` returning `Array[TocEntry]` using the same deduplicated slug algorithm as `to_html` heading IDs.
  - `walk_blocks(doc, visitor)` for pre-order recursive AST traversal across nested blockquotes, list items, and footnote blocks.
  - `to_markdown(doc)` canonical Markdown serializer round-tripping blocks, inline formatting, tables, footnotes, and code fences (selecting fence lengths longer than inner backtick runs).
  - `to_plain_text(doc)` stripping markup to readable plain text.
- **Limits**: block and inline recursion depth is bounded to `128`; frontmatter extracts raw YAML/TOML text without parsing YAML or TOML values directly.

## Usage

```h
import "hl_markdown" as md

def example() -> Void
  parsed = md.parse_with_frontmatter("---\ntitle: Hello\n---\n# Hello\n\n- [x] **Ready** with `code`[^1]\n\n[^1]: Note.\n")
  opts = md.MdHtmlOptions.new(true, true, true, false).with_smart_punctuation(true)
  _ = md.to_html(parsed.doc, opts)
  _ = md.extract_toc(parsed.doc)
  _ = md.to_markdown(parsed.doc)
  _ = md.to_plain_text(parsed.doc)
end
```

## Testing

```sh
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
