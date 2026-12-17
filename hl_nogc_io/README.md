# hl_nogc_io

Zero-GC (`@[nogc]` and `--no-gc`) file I/O, cross-platform IPv4 networking, and arena/zero-copy parsers for **H**. Licensed under Apache-2.0.

## Modules (`src/`)

- `io_nogc` (`src/io_nogc.hln`): `NogcFile`, `read_file_arena`, `read_file_heap`, `read_file_into`, `write_file_slice`, `SliceLineReader`, and cross-platform IPv4 `NogcTcpListener`, `NogcTcpStream`, and `NogcUdpSocket` (Linux, macOS, FreeBSD, and Windows Winsock2).
- `parse_nogc` (`src/parse_nogc.hln`): `ByteScanner` and byte-slice helpers (freestanding-safe), overflow-checked `parse_u64`/`parse_i64`/`parse_hex_u64`/`parse_f64`, zero-copy `parse_kv_line`/`parse_http_request_head`/`next_http_header`/`parse_csv_row_into`, and arena-backed `parse_csv_row_arena` and `parse_json_arena` (`ArenaJson`).

## Testing

```sh
make build
make test
```
