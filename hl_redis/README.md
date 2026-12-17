# hl_redis

A Redis RESP2 and RESP3 wire codec and TCP/TLS client library written in H.

`hl_redis` provides a RESP2/RESP3 encoder and incremental decoder with strict CRLF, length, and recursion-depth (`max_depth = 64`) validation, URL parsing (`redis://` and `rediss://`), `RedisClient` over `std/net` `TcpStream` or client-side `std/tls` `TlsStream` (TLS 1.2/1.3 client only, matching `std/tls`), typed command helpers across core Redis data structures, `RedisPipeline` request batching, transactions (`MULTI`/`EXEC`/`DISCARD`), structured pub/sub events, and a thread-safe `RedisPool`.

## API Overview

- RESP2/RESP3 Codec (`src/resp.hln`, re-exported from `src/lib.hln`):
  - `RespValue`: `simple_str(String)`, `simple_err(String)`, `integer(I64)`, `bulk_str(Array[U8])`, `null_val`, `array(Array[RespValue])`, `boolean(Bool)`, `double_val(F64)`, `big_num(String)`, `verbatim_str(String, String)`, `map_val(Array[RespPair])`, `set_val(Array[RespValue])`, `push_val(Array[RespValue])`
  - `RespPair`, `RespDecodeResult` (`complete(RespValue, Usize)` / `incomplete`)
  - `encode_command`, `encode_command_bytes`, `encode_value`, `decode_value`
  - Inspection & numeric helpers: `as_string`, `as_bytes`, `as_i64`, `as_f64`, `as_bool`, `format_double`, `parse_double`, `is_null`, `is_err`, `err_message`, `bytes_to_string`, `string_to_bytes`
- URL Parsing & Connections (`src/client.hln`, re-exported from `src/lib.hln`):
  - `RedisUrl`, `parse_redis_url` (`redis://` and `rediss://` with percent-decoded credentials, IPv6 brackets, and strict port/db/CRLF validation)
  - `connect`, `connect_timeout`, `connect_tls`, `connect_tls_timeout`, `connect_tls_insecure`, `connect_url`, `connect_url_insecure`, `from_tcp`, `from_tls`
- Client (`RedisClient`):
  - Lifecycle & low-level I/O: `is_open`, `has_buffered_unread`, `set_max_read_buf`, `set_timeout_ms`, `close`, `command`, `command_bytes`, `read_value`, `write_all`
  - Session: `ping`, `auth`, `auth_user`, `hello`, `select_db`
  - Strings & keys: `SetOpts`, `set_opts_default`, `RedisKv`, `get`, `get_bytes`, `set`, `set_ex`, `set_opts`, `set_opts_get`, `set_nx`, `mget`, `mset`, `del`, `unlink`, `exists`, `expire`, `pexpire`, `ttl`, `pttl`, `persist`, `rename_key`, `key_type`, `dbsize`, `incr`, `decr`, `incrby`, `decrby`
  - Hashes: `hset`, `hget`, `hdel`, `hgetall` (RESP2 array & RESP3 map), `hmget`, `hincrby`, `hlen`, `hexists`, `hkeys`
  - Lists: `lpush`, `rpush`, `lpop`, `rpop`, `llen`, `lrange`, `blpop`, `brpop`
  - Sets: `sadd`, `srem`, `smembers` (RESP2 array & RESP3 set), `sismember`, `scard`, `sinter`, `sunion`, `sdiff`
  - Sorted sets: `ZScoreEntry`, `zadd`, `zadd_many`, `zrem`, `zscore` (RESP2 bulk string & RESP3 double), `zcard`, `zrank`, `zrange`, `zrange_with_scores` (RESP2 flat & RESP3 nested), `zrangebyscore`, `zincrby`
  - Streams: `StreamEntry`, `StreamReadBatch`, `xadd`, `xlen`, `xrange`, `xread` (RESP2 array & RESP3 map), `xgroup_create`, `xack`
  - Cursor scanning & Lua scripting: `ScanPage`, `scan`, `hscan`, `sscan`, `zscan`, `eval_script`, `evalsha`, `script_load`
  - Pub/Sub: `PubSubEventKind`, `PubSubEvent`, `parse_pubsub_event`, `publish`, `subscribe`, `unsubscribe`, `psubscribe`, `punsubscribe`, `read_message`, `read_pubsub_event` (RESP2 array & RESP3 push)
  - Transactions: `multi`, `exec_tx`, `discard`
- Pipelining (`RedisPipeline`):
  - `queue`, `queue_bytes`, `get`, `set`, `set_ex`, `del`, `incr`, `decr`, `hset`, `hget`, `sadd`, `zadd`, `mget`, `lpush`, `rpush`, `len`, `clear`, `exec`
- Connection Pool (`src/pool.hln`, re-exported from `src/lib.hln`):
  - `RedisPoolConfig`, `pool_config_default`, `pool_config_from_url`
  - `RedisPool` (`acquire`, `release`, `discard`, `idle_count`, `open_count`, `close_all`, `is_closed`)
  - `with_client[T](pool, work)` scoped checkout helper

## Testing

```sh
make build test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
