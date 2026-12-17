# hl_yaml

YAML 1.2 Core Schema parser, typed value model, JSON bridge, and emitter for **H**. Licensed under Apache-2.0.

## Supported Features

- **Typed value model**: `YamlValue` (`ynull`, `ybool`, `yint`, `yfloat`, `ystr`, `ybinary`, `yseq`, `ymap`, `ytagged`), `YamlEntry`, and `YamlTagged`, with constructors (`y_null`, `y_bool`, `y_int`, `y_float`, `y_str`, `y_binary`, `y_seq`, `y_map`, `y_tagged`) and accessors (`as_*`, `map_get_*`, `seq_get`, `seq_len`, `map_has`, `map_keys`, `map_set`, `tag_of`, `unwrap_tag`).
- **Block & flow YAML syntax**: block mappings and `-` sequences (including same-indent sequences under map keys and compact `- key: val` lists of maps), single-line and multiline flow collections (`[...]` and `{...}`), literal (`|`, `|-`, `|+`, `|N`) and folded (`>`, `>-`, `>+`, `>N`) block scalars, plain scalars, single- and double-quoted strings (`\n`, `\t`, `\\`, `\"`, `\xHH`, `\uHHHH`, `\UHHHHHHHH`, multiline folding), `#` comments, and `---` / `...` multi-document streams (`parse_all`, `stringify_all`).
- **YAML 1.2 Core Schema tags & custom tags**: supports `!!str`, `!!int`, `!!float`, `!!bool`, `!!null`, `!!seq`, `!!map`, and `!!binary` (Base64 decode/encode via `std/base64`, including canonical `!<tag:yaml.org,2002:...>` URIs and non-specific `!`), plus custom local (`!custom`) and verbatim (`!<tag:...>`) tags preserved in `ytagged` and combinable with `&anchor` in either order (`&a !!str ...` or `!!str &a ...`).
- **Anchors, merge keys & DoS limits**: document-scoped `&anchor` / `*alias` references and `<<:` merge keys with configurable `YamlParseOptions` (`max_depth` default `64`, `max_alias_expansions` default `10000`) enforced in `parse`, `parse_all`, `parse_with_options`, and `parse_all_with_options` to reject exponential alias expansion bombs and excessive nesting.
- **Queries, mutations & merging**: dot and bracket path lookup (`get_path`, `get_path_str`, `get_path_i64`, `get_path_f64`, `get_path_bool`), path mutation (`set_path` creating intermediate maps as needed, in-place `delete_path`), and non-mutating recursive `deep_merge`.
- **JSON interop & pretty emission**: RFC 8259 conversion via `to_json` (rejecting NaN/Inf cleanly and Base64-encoding binary values) and `from_json` (via `std/json`), plus `stringify`, `stringify_all`, `stringify_pretty`, and `stringify_all_pretty` with `YamlEmitOptions` (`indent`, `sort_keys`, `flow_threshold`, `quote_all_strings`) and full `!!binary` / custom tag emission.
- **Limits**: `%TAG` / `%YAML` directives, complex non-string mapping keys (`?`), and YAML 1.1 legacy boolean/sexagesimal scalars are not implemented.

## Usage

```h
import "hl_yaml" as yaml
import "std/result" as result

def example() -> Void
  doc = "service: api\nports: [8080, 8443]\npayload: !!binary SGVsbG8=\n"
  match yaml.parse(doc)
  when .ok(v)
    _ = yaml.get_path_str(v, "service")
    _ = yaml.map_get_binary(v, "payload")
    _ = yaml.to_json(v)
    opts = YamlEmitOptions.new(2, true, 4, false)
    _ = yaml.stringify_pretty(v, opts)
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
