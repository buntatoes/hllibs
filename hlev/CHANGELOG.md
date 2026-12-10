# Changelog

## v0.1.0

- Initial release of `hlev` (`Apache-2.0`).
- Added `@[nogc]` event loop core (`src/core.hln`), `epoll` + `eventfd` Linux backend (`src/backend_linux.hln`), and IOCP + `WSAPoll` Windows backend (`src/backend_win.hln`).
- Added one-shot/repeating timers, cross-thread atomic `AsyncHandle` wakeups, `PollHandle` readiness watchers, `Idle` / `Prepare` / `Check` hooks, deferred handle closing, and `ref` / `unref` tracking.
- Added non-blocking IPv4 TCP and UDP helpers (`src/os.hln`, `src/h_api.hln`).
- Added zero-GC C11 ABI exports (`src/capi.hln`, `include/hlev.h`) for `libhlev.so`, `libhlev.a`, and `hlev.dll`.
- Added H integration suite (`tests/hlev_test.hln`) and C11 consumer smoke suite (`tests/capi_smoke.c`).
