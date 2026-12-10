# hl_sqlite

A safe SQLite3 driver for H using dynamic library loading via `std/ffi`.

`hl_sqlite` loads `libsqlite3` at runtime (`libsqlite3.so.0` / `libsqlite3.so` on Linux, `libsqlite3.dylib` on macOS, `sqlite3.dll` on Windows) without requiring `-lsqlite3` at link time.

## API Overview

- `open(path: String) -> Result[SqliteDb, String]` and `open_flags(path: String, flags: I32) -> Result[SqliteDb, String]`
- `SqliteDb`: `exec`, `prepare`, `close`, `begin`, `commit`, `rollback`, `last_insert_rowid`, `changes`, `errmsg`, `is_open`
- `SqliteStmt`: `bind_i64`, `bind_f64`, `bind_text`, `bind_blob`, `bind_null`, `clear_bindings`, `step`, `reset`, `col_count`, `col_type`, `col_name`, `col_i64`, `col_f64`, `col_text`, `col_blob`, `col_is_null`, `finalize`

Note that SQLite bind indices are 1-based while result column indices are 0-based.

## Testing

```sh
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
