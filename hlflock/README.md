# hlflock

100,000-bird neon murmuration demo written in [H](https://github.com/buntatoes/h-lang), part of [`buntatoes/hllibs`](https://github.com/buntatoes/hllibs) and licensed under the Apache License, Version 2.0 (`Apache-2.0`).

`hlflock` combines a `@[nogc]` spatial-hash boids simulation across worker threads with dynamic RGB spectrum cycling and `hlwin` + `hlgraphics` Vulkan swapchain instanced triangle rendering.

## Controls

- Move mouse: scatter the flock like a hawk
- Hold left mouse button: intensify hawk scatter radius
- Hold right mouse button: draw the flock toward the cursor
- `F11`: toggle fullscreen
- `Esc`: exit

## Building & Running

Requires `hlc` (`v0.4.0+`) and sibling packages `hlwin` and `hlgraphics`:

```sh
make build
./build/hlflock
```

Or run tests and install into `~/.local/bin/hlflock`:

```sh
make test
make install
```

Optional flags:

- `--count <n>` — number of boids (default `100000`)
- `--width <px>` / `--height <px>` — initial window size (default `1600x900`)
- `--fullscreen` — start fullscreen
- `--vsync` — use FIFO vsync instead of uncapped Mailbox/Immediate presentation
- `--seconds <sec>` — exit cleanly after `sec` seconds and print average FPS

Manual page: `man 3 hlflock` (`man/man3/hlflock.3`).

## License

Apache-2.0 (`Copyright (c) 2026 buntatoes`) — see [LICENSE](LICENSE).
