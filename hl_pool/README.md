# hl_pool

Thread pool, synchronization primitives, and structured concurrency for **H** (`hlc` `v0.3.3+`). Licensed under Apache-2.0.

## Features

- `WaitGroup`: `add`, `done`, `count_value`, `wait`, and `destroy` over `Mutex` and `CondVar`.
- `Barrier`: generation-based cyclic barrier returning `true` for one leader thread per phase.
- `Once`: atomic fast-path (`0/1/2` state) with mutex-serialized single initialization.
- `RwLock`: writer-fair readers-writer lock (`read_lock`, `try_read_lock`, `read_unlock`, `write_lock`, `try_write_lock`, `write_unlock`, `destroy`).
- `CancelToken` and `TaskScope`: lexical structured concurrency via `pool.scope do |s| ... end` and `scope_with(pool) do |s| ... end`, with automatic child join on scope exit and shared error cancellation.
- `ThreadPool`: worker threads auto-sized from `cpu.logical_count()`, `submit`, `parallel_for`, `wait_idle`, `worker_count`, and idempotent `shutdown`.

## Usage

```h
import "hl_pool" as pool

def example() -> Void
  tp = pool.ThreadPool.new(4)
  defer tp.shutdown()

  tp.parallel_for(1000, 100, fn(s: Usize, e: Usize) -> Void do
    _ = s
    _ = e
  end)

  _ = tp.scope do |sc|
    _ = sc.spawn(fn(tok: CancelToken) -> Void do
      if !tok.is_cancelled()
        sc.cancel()
      end
    end)
  end
end
```

## Testing

```sh
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
