# hl_wire

Unified binary serialization library for **H** (`hlc` `v0.3.3+`) covering MessagePack, CBOR (RFC 8949), and the Protobuf binary wire format. Licensed under Apache-2.0.

## Modules (`src/`)

- `val` (`src/val.hln`): Dynamic `WireVal` value tree (`wnil`, `wundefined`, `wsimple`, `wbool`, `wi64`, `wu64`, `wnint`, `wf32`, `wf64`, `wstr`, `wbytes`, `wext`, `wtag`, `warr`, `wmap`), `WireMap`, `WireExt`, `WireTag`, `WireMapEntry`, constructors and typed accessors, pure-H IEEE 754 `f16` / `f32` / `f64` conversions, and bounds-checked BE/LE `WireReader` / `WireWriter` with a configurable recursion depth guard (default `256`).
- `msgpack` (`src/msgpack.hln`): MessagePack encoder and decoder supporting `fixint`, `nil`, `bool`, `bin 8/16/32`, `ext 8/16/32`, `fixext 1/2/4/8/16`, `float 32/64`, `uint 8/16/32/64`, `int 8/16/32/64`, `fixstr` / `str 8/16/32`, `fixarray` / `array 16/32`, and `fixmap` / `map 16/32`. Strict `decode` rejects trailing bytes while `decode_cursor` advances through streams. Rejects `0xC1`, invalid UTF-8 strings, truncated buffers, and excessive nesting. Cannot encode CBOR-only variants (`wtag`, `wundefined`, `wsimple`) or integers below `I64` minimum; payload lengths follow MessagePack 32-bit bounds.
- `cbor` (`src/cbor.hln`): RFC 8949 CBOR encoder and decoder covering major types `0..7`, semantic tags (`WireTag`), negative integers down to `-2^64`, simple values (`false`, `true`, `null`, `undefined`, and valid `simple(U8)` bytes), IEEE 754 `f16`/`f32`/`f64`, and indefinite-length byte strings, text strings, arrays, and maps with `0xFF` break validation. `encode_canonical` applies RFC 8949 Section 4.2.1 deterministic encoding (shortest integer and float forms, canonical NaN `0xf97e00`, bytewise lexicographic map key sorting, and duplicate key rejection). Cannot encode MessagePack `WireExt` values.
- `protobuf` (`src/protobuf.hln`): Protobuf binary wire codec with LEB128 varints (10-byte limit and 10th-byte overflow check), `zigzag32` / `zigzag64`, wire types `0` (varint), `1` (64-bit), `2` (length-delimited), and `5` (32-bit), plus dynamic `PbMessage` builder and reader (`add_*`, `get_*`, packed repeated fields, submessage merging, and lossless round-trip of unknown fields). Rejects deprecated group wire types (`3`, `4`), invalid wire types (`6`, `7`), field numbers outside `1..536870911`, and nesting beyond `max_depth`. Schema-less wire library only (does not parse `.proto` files or emit JSON/TextFormat).
- `lib` (`src/lib.hln`): Unified top-level package exports for `val`, `msgpack`, `cbor`, and `protobuf`.

## Usage

```h
import "hl_wire" as wire
import "hl_wire/cbor" as cbor

def example() -> Void
  m = wire.w_map_new()
  m.put_str("ok", wire.w_bool(true))
  m.put_str("count", wire.w_i64(42))

  mp = wire.msgpack_encode(wire.w_map_from(m))
  cb = cbor.encode_canonical(wire.w_map_from(m))

  msg = wire.pb_new()
  msg.add_i32(1, 150)
  msg.add_string(2, "testing")
  pb_bytes = msg.encode()
  _ = mp
  _ = cb
  _ = pb_bytes
end
```

## Testing

```sh
make test
```

## License

Apache-2.0 - see [LICENSE](LICENSE).
