# hlev

Cross-platform event loop and asynchronous I/O library for **H**, with C11 ABI exports (`libhlev.so`, `libhlev.a`, `hlev.dll`).

Part of [`buntatoes/hllibs`](https://github.com/buntatoes/hllibs). Licensed under the Apache License, Version 2.0 (`Apache-2.0`).

## Features

- **Backends:**
  - **Linux:** `epoll` reactor with `eventfd` cross-thread wakeups and `clock_gettime(CLOCK_MONOTONIC)` timers.
  - **Windows:** I/O Completion Port (`CreateIoCompletionPort` / `PostQueuedCompletionStatus` / `GetQueuedCompletionStatus`) wakeups combined with `WSAPoll` socket readiness and `QueryPerformanceCounter` timers.
- **Loop & Handles:** `EventLoop` (`default`, `once`, `nowait` run modes, `stop`, `ref`/`unref`, deferred close queue), one-shot and repeating `Timer`s, thread-safe `AsyncHandle` wakeups, `PollHandle` watchers, and `Idle` / `Prepare` / `Check` phase hooks.
- **Networking Helpers:** Non-blocking IPv4 `TcpListener`, `TcpStream`, and `UdpSocket` primitives backed directly by POSIX sockets on Linux and Winsock2 (`ws2_32`) on Windows.
- **Dual Interface:**
  - Native **H** package (`import "hlev"`) with closure-based handles and a zero-GC `@[nogc]` core.
  - Standalone C ABI (`include/hlev.h`, zero GC runtime required) for C, C++, or FFI callers.

## Modules (`src/`)

- `types` (`src/types.hln`) — ABI constants, status codes, enums, and `@[repr(C)]` handle structures
- `os` (`src/os.hln`) — `@[nogc]` clock, allocator, and non-blocking TCP/UDP socket bindings
- `backend_linux` (`src/backend_linux.hln`) — Linux `epoll` and `eventfd` reactor
- `backend_win` (`src/backend_win.hln`) — Windows IOCP and `WSAPoll` reactor
- `core` (`src/core.hln`) — `@[nogc]` timer scheduler, close queue, hooks, and loop engine
- `h_api` (`src/h_api.hln`) — idiomatic H wrapper classes (`EventLoop`, `Timer`, `AsyncHandle`, `PollHandle`, `HookHandle`, `TcpListener`, `TcpStream`, `UdpSocket`)
- `capi` (`src/capi.hln`) — zero-GC `@[export("hlev_*")]` C ABI entry points

## How to Install

Requires the [H toolchain](https://github.com/buntatoes/h-lang) (`hlc` and `hlpkg`, `v0.3.3+`) and a checkout of [`buntatoes/hllibs`](https://github.com/buntatoes/hllibs).

Add `hlev` to an H project (`h.toml`):

```toml
[dependencies]
hlev = "../hllibs/hlev"
```

Or pin the local package directory with `hlpkg`:

```sh
hlpkg pin ../hllibs/hlev
```

To build C/C++ shared (`build/libhlev.so`) or static (`build/libhlev.a`) libraries against `include/hlev.h`, see [Building & Testing](#building--testing) below. Manual page: `man 3 hlev` (`man/man3/hlev.3`).

## Building & Testing

Requires an installed `hlc` compiler (`v0.3.3+`).

```sh
make test      # run H unit and integration tests
make shared    # build build/libhlev.so
make static    # build build/libhlev.a
make test-c    # build and run tests/capi_smoke.c against shared + static libs
make win-dll   # cross-compile build/hlev.dll (requires x86_64-w64-mingw32-gcc)
```

## License

Apache-2.0 (`Copyright (c) 2026 buntatoes`) — see [LICENSE](LICENSE).
