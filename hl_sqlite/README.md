# hl_sqlite

A safe SQLite3 driver for H using dynamic library loading via `std/ffi`.

`hl_sqlite` loads `libsqlite3` at runtime (`libsqlite3.so.0` / `libsqlite3.so` on Linux and FreeBSD, `libsqlite3.dylib` on macOS, `sqlite3.dll` / `winsqlite3.dll` on Windows) without requiring `-lsqlite3` at link time.

## API Overview

- Connection helpers: `open(path)`, `open_flags(path, flags)`, `open_memory()`, `open_readonly(path)`, `with_transaction[T](db, work)`, `query_map[T](db, sql, params, mapper)`
- `SqliteDb`:
  - Execution and queries: `exec`, `exec_params`, `batch_insert`, `prepare`, `query_i64`, `query_str`, `query_one_row`, `query_rows`, `table_exists`, `explain_query_plan`
  - Transactions and savepoints: `begin`, `commit`, `rollback`, `transaction`, `savepoint`, `release_savepoint`, `rollback_to`
  - Schema migrations: `user_version`, `set_user_version`, `migrate(migrations: Array[Migration])`
  - Incremental BLOB I/O: `open_blob(db_name, table, column, rowid, read_write = false)` returning `SqliteBlob` (`bytes`, `read_at`, `read_into`, `write_at`, `reopen`, `is_open`, `close`)
  - Custom SQL functions: `register_scalar_fn`, `register_scalar_fn_raw`, `register_aggregate_fn`, `unregister_fn`, and `@[nogc]` `aggregate_context(ctx, n_bytes)` (with `SqlContext`, `SqlArgs`, `SqlValue`)
  - PRAGMA, maintenance, and inspection: `pragma_i64`, `pragma_str`, `fts5_available`, `integrity_check`, `vacuum`, `enable_wal`, `journal_mode`, `enable_foreign_keys`, `busy_timeout`, `autocommit`, `is_readonly`, `backup_to`, `stmt_cache`, `last_insert_rowid`, `changes`, `errcode`, `extended_errcode`, `errmsg`, `is_open`, `close`
- `SqliteStmt`: positional and `*_named` bindings (`bind_i64`, `bind_f64`, `bind_bool`, `bind_text`, `bind_blob`, `bind_null`), `param_count`, `param_index`, `clear_bindings`, `step`, `reset`, `col_count`, `col_type`, `col_decltype`, `col_name`, `col_i64`, `col_f64`, `col_bool`, `col_text`, `col_blob`, `col_*_opt`, `col_is_null`, `is_valid`, `finalize`
- `StmtCache`: LRU prepared statement cache with `prepare_cached`, `len`, `capacity`, `contains`, `evict`, `clear`, `is_closed`, `close`
- `SqlitePool`: thread-safe WAL connection pool (`SqlitePoolConfig`, `pool_config_default(path)`, `open_pool(cfg)`) with bounded concurrent read-only connections (`acquire_reader`, `release_reader`, `idle_readers`, `open_readers`, `max_readers`, `is_closed`, `close`), serialized write access, and generic helpers `pool_with_read[T]`, `pool_with_write[T]`, and `pool_with_write_tx[T]`
- Data types: `Migration` (`version`, `name`, `sql`), `QueryPlanRow` (`id`, `parent`, `detail`), and `SqlVal` (`null_val`, `int_val`, `float_val`, `text_val`, `blob_val`)

SQLite bind indices are 1-based while result column indices are 0-based. Custom scalar and aggregate callbacks registered with `register_scalar_fn` or `register_aggregate_fn` must be `@[nogc]` and should use `as_text_ptr` / `bytes_len` / `result_text_bytes` / `result_error_cstr` / `aggregate_context` rather than GC-allocating `String` helpers.

## Building & Testing

```sh
make build
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
