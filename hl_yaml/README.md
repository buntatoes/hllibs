# hl_yaml

YAML subset parser and emitter for **H** (`hlc` `v0.3.3+`). Licensed under Apache-2.0.

## Supported Features

- `YamlValue` (`ynull`, `ybool`, `yint`, `yfloat`, `ystr`, `yseq`, `ymap`) and `YamlEntry`.
- Block mappings and `-` sequences (including same-indent sequences under map keys and compact `- key: val` lists of maps).
- Flow collections (`[...]` and `{...}`), single-line or multiline.
- Plain scalars (`null`/`~`, `true`/`false`, decimal/hex/octal `I64`, `F64`, `.inf`, `-.inf`, `.nan`), single-quoted strings (`''` escape), and double-quoted strings (`\n`, `\t`, `\\`, `\"`, `\xHH`, `\uHHHH`, `\UHHHHHHHH`, multiline folding).
- Literal (`|`, `|-`, `|+`, `|N`) and folded (`>`, `>-`, `>+`, `>N`) block scalars.
- `#` comments, `---` / `...` document markers, strict indentation and tab-indentation error checks.
- `parse(src) -> Result[YamlValue, String]`, `stringify(val) -> String`, constructors (`y_null`, `y_bool`, `y_int`, `y_float`, `y_str`, `y_seq`, `y_map`), and typed accessors (`as_*`, `map_get_*`, `seq_get`, `seq_len`).

## Usage

```h
import "hl_yaml" as yaml
import "std/result" as result

def example() -> Void
  doc = "service: api\nports:\n  - 8080\n  - 8443\n"
  match yaml.parse(doc)
  when .ok(v)
    _ = yaml.map_get_str(v, "service")
    _ = yaml.stringify(v)
  when .err(msg)
    puts(msg)
  end
end
```

## Testing

```sh
make test
```
