# hl_sqlite

A safe SQLite3 driver for H using dynamic library loading via `std/ffi`.

`hl_sqlite` loads `libsqlite3` at runtime (`libsqlite3.so.0` / `libsqlite3.so` on Linux, `libsqlite3.dylib` on macOS, `sqlite3.dll` on Windows) without requiring `-lsqlite3` at link time.

## API Overview

- Connection helpers: `open(path)`, `open_flags(path, flags)`, `open_memory()`, `open_readonly(path)`, `with_transaction[T](db, work)`
- `SqliteDb`:
  - Execution and queries: `exec`, `exec_params`, `prepare`, `query_i64`, `query_str`, `query_rows`, `table_exists`
  - Transactions and savepoints: `begin`, `commit`, `rollback`, `transaction`, `savepoint`, `release_savepoint`, `rollback_to`
  - Schema migrations: `user_version`, `set_user_version`, `migrate(migrations: Array[Migration])`
  - Custom SQL scalar functions: `register_scalar_fn`, `register_scalar_fn_raw`, `unregister_fn` (with `SqlContext`, `SqlArgs`, `SqlValue`)
  - Configuration and inspection: `enable_wal`, `journal_mode`, `enable_foreign_keys`, `busy_timeout`, `autocommit`, `is_readonly`, `backup_to`, `stmt_cache`, `last_insert_rowid`, `changes`, `errcode`, `extended_errcode`, `errmsg`, `is_open`, `close`
- `SqliteStmt`: positional and `*_named` bindings (`bind_i64`, `bind_f64`, `bind_bool`, `bind_text`, `bind_blob`, `bind_null`), `param_count`, `param_index`, `clear_bindings`, `step`, `reset`, `col_count`, `col_type`, `col_decltype`, `col_name`, `col_i64`, `col_f64`, `col_bool`, `col_text`, `col_blob`, `col_*_opt`, `col_is_null`, `is_valid`, `finalize`
- `StmtCache`: LRU prepared statement cache with `prepare_cached`, `len`, `capacity`, `contains`, `evict`, `clear`, `is_closed`, `close`
- Data types: `Migration` (`version`, `name`, `sql`) and `SqlVal` (`null_val`, `int_val`, `float_val`, `text_val`, `blob_val`)

Note that SQLite bind indices are 1-based while result column indices are 0-based. Custom scalar function callbacks registered with `register_scalar_fn` must be `@[nogc]` and should use `as_text_ptr` / `bytes_len` / `result_text_bytes` / `result_error_cstr` rather than GC-allocating `String` helpers.

## Testing

```sh
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
