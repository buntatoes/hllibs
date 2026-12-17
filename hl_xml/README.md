# hl_xml

Streaming XML 1.0 tokenizer, W3C Namespaces parser, DOM tree with mutation helpers, entity codec, serializer, forward-only `XmlWriter`, and XPath-lite selector for **H**. Licensed under Apache-2.0.

## Supported Features

- **Streaming pull tokenizer** (`XmlLexer`, `XmlToken`, `XmlTokenKind`): parses `<?xml ...?>` declarations, processing instructions (`<?target ...?>`), start elements (with `self_closing` flag and attributes), end elements, text, `<![CDATA[...]]>`, `<!--...-->` comments, and `<!DOCTYPE ...>` declarations (including `[...]` internal subsets) with 1-based line and column tracking.
- **W3C Namespaces in XML 1.0** (`parse_ns`, `XmlNsDecl`): resolves `xmlns` default bindings (for unprefixed elements only, leaving unprefixed attributes un-namespaced per W3C Namespaces §6.2), prefixed `xmlns:pfx` bindings, pre-bound `xml`, shadowing, and unbinding via `xmlns=""` / `xmlns:pfx=""`. Strict `parse_ns` rejects unbound prefixes, malformed QNames, reserved `xml`/`xmlns` misuse, and duplicate expanded `{uri}local` attributes; `parse` populates valid namespace metadata while tolerating non-namespace XML. Query helpers include `child_ns()`, `children_ns()`, `find_all_ns()`, `attr_ns()`, and `resolve_prefix()`.
- **DOM tree & mutations** (`XmlDoc`, `XmlNode`, `XmlNodeKind`, `XmlAttr`): supports elements, text, CDATA, comments, processing instructions, mixed content, navigation (`attr()`, `has_attr()`, `set_attr()`, `child()`, `children_named()`, `find_all()`, `text_content()`), in-place edits (`remove_attr()`, `remove_child()`, `insert_child()`, `replace_child()`, `set_text()`), and deep cloning (`clone_node()`).
- **Serializer & streaming writer** (`to_xml`, `to_pretty_xml`, `node_to_xml`, `node_to_pretty_xml`, `XmlWriter`, `writer_compact`, `writer_pretty`): serializes DOM trees or writes forward-only compact/pretty XML with `write_decl()`, `start_elem()`, `start_elem_ns()`, `attr()`, `text()`, `cdata()` (with safe `]]>` splitting), `comment()`, `pi()`, `empty_elem()`, `empty_elem_attrs()`, `end_elem()`, `end_all()`, and `finish()`.
- **XPath-lite query selector** (`select`, `select_first`, `select_text`, `select_attr`, `query_eval`, `XmlQueryResult`, plus `XmlDoc` and `XmlNode` methods): supports absolute (`/root/a/b`), relative (`a/b`), recursive descendant (`//item`, `a//b`), wildcard (`*`), current node (`.`), chained predicates (`[@attr]`, `[@attr="val"]`, `[@attr='val']`, 1-based `[N]`), and terminal `/@attr` and `/text()` projections with `Result` syntax diagnostics.
- **Entity codec**: `decode_entities(s)` and `encode_entities(s)` / `encode_text(s)` / `encode_attr(s)` supporting `&amp;`, `&lt;`, `&gt;`, `&quot;`, `&apos;`, decimal `&#N;`, and hexadecimal `&#xH;` character references encoded to UTF-8.
- **Strict well-formedness diagnostics**: returns `Result[..., String]` with 1-based line and column details on mismatched/unclosed tags, duplicate or unquoted attributes, `<` in attribute values, `--` in comments, `]]>` in text content, unterminated constructs, invalid XML names, and disallowed character references.
- **Limits**: maximum element nesting depth is bounded to `512`; external DTD entity expansion is not performed.

## Usage

```h
import "hl_xml" as xml
import "std/result" as result

def example() -> Void
  src = "<catalog xmlns=\"urn:books\"><book id=\"1\"><title>H Guide</title></book></catalog>"
  match xml.parse_ns(src)
  when .ok(doc)
    _ = doc.child_ns("urn:books", "book")&.attr("id")
    _ = doc.select_text("//book[@id=\"1\"]/title/text()")
    _ = xml.to_pretty_xml(doc, 2)
  when .err(msg)
    puts(msg)
  end

  w = xml.writer_pretty(2)
  _ = w.write_decl()
  _ = w.start_elem("note")
  _ = w.attr("lang", "en")
  _ = w.text("Ready")
  _ = w.end_elem()
  _ = w.finish()
end
```

## Testing

```sh
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
