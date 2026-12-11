# hl_redis

A Redis RESP2 and RESP3 wire codec and TCP/TLS client library written in H.

`hl_redis` provides a RESP2/RESP3 encoder and incremental decoder with strict CRLF, length, and recursion-depth (`max_depth = 64`) validation, plus `RedisClient` over `std/net` `TcpStream` or client-side `std/tls` `TlsStream` (TLS 1.2/1.3 client only, matching `std/tls`), typed command helpers, `RedisPipeline` request batching, transactions (`MULTI`/`EXEC`/`DISCARD`), and pub/sub.

## API Overview

- RESP2/RESP3 Codec (`src/resp.hln`, re-exported from `src/lib.hln`):
  - `RespValue`: `simple_str(String)`, `simple_err(String)`, `integer(I64)`, `bulk_str(Array[U8])`, `null_val`, `array(Array[RespValue])`, `boolean(Bool)`, `double_val(F64)`, `big_num(String)`, `verbatim_str(String, String)`, `map_val(Array[RespPair])`, `set_val(Array[RespValue])`, `push_val(Array[RespValue])`
  - `RespPair`, `RespDecodeResult` (`complete(RespValue, Usize)` / `incomplete`)
  - `encode_command`, `encode_command_bytes`, `encode_value`, `decode_value`
  - Inspection helpers: `as_string`, `as_bytes`, `as_i64`, `is_null`, `is_err`, `err_message`, `bytes_to_string`, `string_to_bytes`
- Client (`RedisClient`):
  - Connections: `connect`, `connect_timeout`, `connect_tls`, `connect_tls_timeout`, `connect_tls_insecure`, `from_tcp`, `from_tls`, `set_timeout_ms`, `close`
  - Generic commands & streaming: `command`, `command_bytes`, `read_value`, `write_all`
  - Session: `ping`, `auth`, `auth_user`, `hello`, `select_db`
  - Keys & strings: `get`, `get_bytes`, `set`, `set_ex`, `del`, `exists`, `expire`, `ttl`, `incr`, `decr`
  - Hashes: `hset`, `hget`, `hdel`
  - Lists: `lpush`, `rpush`, `lpop`, `rpop`, `lrange`
  - Pub/Sub: `publish`, `subscribe`, `read_message`
  - Transactions: `multi`, `exec_tx`, `discard`
- Pipelining (`RedisPipeline`):
  - `queue`, `queue_bytes`, `get`, `set`, `set_ex`, `del`, `incr`, `decr`, `len`, `clear`, `exec`

## Testing

```sh
make build test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
