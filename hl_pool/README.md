# hl_pool

Thread pool, synchronization primitives, structured concurrency, typed parallel combinators, and delayed task scheduling for **H**. Licensed under Apache-2.0.

## Features

- `WaitGroup`: `add`, `done`, `count_value`, `wait`, `wait_timeout_ms`, and `destroy`.
- `Barrier`: generation-based cyclic barrier returning `true` for one leader thread per phase.
- `Once`: atomic fast-path (`0/1/2` state) with mutex-serialized initialization and `@[nogc]` `is_done` / `state_value`.
- `RwLock`: writer-fair readers-writer lock (`read_lock`, `try_read_lock`, `read_unlock`, `write_lock`, `try_write_lock`, `write_unlock`, `destroy`).
- `Semaphore`: counting semaphore with `acquire`, `acquire_many`, `try_acquire`, `try_acquire_many`, `try_acquire_timeout_ms`, `try_acquire_many_timeout_ms`, `release`, `release_many`, `close`, and `destroy`.
- `Latch`: single-use countdown latch with `count_down`, `count_down_n`, `try_wait`, `wait`, `wait_timeout_ms`, `arrive_and_wait`, and `destroy`.
- `Channel[T]`: bounded FIFO MPMC ring-buffer channel with `send`, `try_send`, `try_send_timeout_ms`, `recv`, `try_recv`, `try_recv_timeout_ms`, `close`, and `destroy`.
- `Future[T]`: one-shot typed future with `complete`, `cancel`, `is_done`, `try_get`, `await_opt`, `await_or`, `await_timeout_ms`, and `destroy`.
- `CancelToken` and `TaskScope`: lexical structured concurrency via `pool.scope do |s| ... end` and `scope_with(pool) do |s| ... end`, plus monotonic-deadline tokens (`cancel_token_with_timeout_ms`, `with_timeout_ms`, `cancel_after_ms`, `remaining_ms`) with `@[nogc]` `is_cancelled`.
- `ThreadPool` and `ThreadPoolConfig`: worker threads auto-sized from `cpu.logical_count()`, optional bounded-queue backpressure (`pool_with_config`, `max_queue`), `submit`, `try_submit`, `try_submit_timeout_ms`, `parallel_for`, `wait_idle`, `queued_count`, `worker_count`, and idempotent `shutdown`.
- Typed parallel combinators: `submit_future`, `submit_result`, `parallel_map`, `parallel_map_array`, `parallel_reduce`, `parallel_reduce_slice`, `parallel_reduce_array`, `parallel_filter`, `parallel_filter_array`, `future_all`, `future_all_timeout_ms`, and `future_any`.
- `ScheduledExecutor`: min-heap delayed and periodic task scheduler (`schedule_after_ms`, `schedule_periodic_ms`, `cancel_task`, `pending_count`, `shutdown`).
- `AtomicFlag`: `@[nogc]` lock-free boolean flag (`is_set`, `set`, `clear`, `test_and_set`, `atomic_flag_new`) for hybrid worker callbacks.

## Usage

```h
import "hl_pool" as pool

def example() -> Void
  tp = pool.pool_with_config(pool.ThreadPoolConfig.new(4, 64))
  defer tp.shutdown()

  fut = pool.submit_result[I64](tp, fn() -> I64 do
    6 * 7
  end)
  defer fut.destroy()
  _ = fut.await_timeout_ms(100)

  sched = pool.ScheduledExecutor.new()
  defer sched.shutdown()
  _ = sched.schedule_after_ms(25, fn() -> Void do
  end)
end
```

## Testing

```sh
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
