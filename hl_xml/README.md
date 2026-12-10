# hl_xml

Streaming XML 1.0 tokenizer, DOM tree, entity codec, and serializer for **H** (`hlc` `v0.3.3+`). Licensed under Apache-2.0.

## Supported Features

- **Streaming pull tokenizer** (`XmlLexer`, `XmlToken`, `XmlTokenKind`): parses `<?xml ...?>` declarations, processing instructions (`<?target ...?>`), start elements (with `self_closing` flag and attributes), end elements, text, `<![CDATA[...]]>`, `<!--...-->` comments, and `<!DOCTYPE ...>` declarations (including `[...]` internal subsets) with 1-based line and column tracking.
- **DOM tree** (`XmlDoc`, `XmlNode`, `XmlNodeKind`, `XmlAttr`): supports elements, text, CDATA, comments, processing instructions, mixed content, `attr()`, `has_attr()`, `set_attr()`, `child()`, `children_named()`, `find_all()`, and `text_content()`.
- **Serializer**: `to_xml(doc)`, `to_pretty_xml(doc, indent_size)`, `node_to_xml(node)`, and `node_to_pretty_xml(node, indent_size)` with inline preservation for mixed-content elements and safe `]]>` splitting in CDATA.
- **Entity codec**: `decode_entities(s)` and `encode_entities(s)` / `encode_text(s)` / `encode_attr(s)` supporting `&amp;`, `&lt;`, `&gt;`, `&quot;`, `&apos;`, decimal `&#N;`, and hexadecimal `&#xH;` character references encoded to UTF-8.
- **Strict well-formedness diagnostics**: returns `Result[..., String]` with 1-based line and column details on mismatched/unclosed tags, duplicate or unquoted attributes, `<` in attribute values, `--` in comments, `]]>` in text content, unterminated constructs, invalid XML names, and disallowed character references.
- **Limits**: maximum element nesting depth is bounded to `512`; external DTD entity expansion and namespace URI resolution are not performed.

## Usage

```h
import "hl_xml" as xml
import "std/result" as result

def example() -> Void
  src = "<catalog><book id=\"1\"><title>H Guide</title></book></catalog>"
  match xml.parse(src)
  when .ok(doc)
    _ = doc.child("book")&.attr("id")
    _ = xml.to_pretty_xml(doc, 2)
  when .err(msg)
    puts(msg)
  end
end
```

## Testing

```sh
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
