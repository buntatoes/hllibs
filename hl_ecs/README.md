# hl_ecs

A generational sparse-set Entity Component System library for **H** (`hlc` `v0.3.3+`). Licensed under Apache-2.0.

## Features

- **Generational entities**: `Entity` (`id: U32`, `gen: U32`, `raw()`, `is_null()`, `entity_from_raw`) and `EntityAllocator` (`spawn`, `despawn`, `is_alive`, `alive_count`, `capacity`, `clear`) with O(1) slot recycling and generation bumps that reject stale handles.
- **Generic sparse-set storage**: `Store[T]` (`insert`, `get`, `set`, `remove`, `has`, `clear`, `len`, `is_empty`, `entities`, `values`, `entity_at`, `at`, `set_at`, `each`, `each_mut`) using O(1) swap-remove to keep dense arrays packed contiguously.
- **Tags and resources**: `TagSet` (payload-free sparse set) and `Resource[T]` typed singleton slot, plus named tag (`add_tag`, `has_tag`, `remove_tag`, `tagged`, `tag_count`) and scalar/string resource (`set_i64`/`get_i64`, `set_f64`/`get_f64`, `set_str`/`get_str`) helpers on `EcsWorld`.
- **Deferred structural commands**: `CommandBuffer` (`defer_spawn`, `defer_spawn_with`, `defer_despawn`, `defer_fn`, `flush`, `flush_allocator`, `pending_count`, `last_spawned`, `clear`) safe for queueing structural edits while iterating stores.
- **Multi-store queries**: `intersect2`, `intersect2_into`, `intersect3`, `intersect3_into`, `query2`, and `query3` always iterate the smallest sparse set first; `*_into` helpers target caller-owned slices such as `with_arena` scratch buffers.

## Limits and Behavior

- `Entity` reserves `gen == 0` for the null handle (`Entity.zero()` / `entity_null()`) and `id == 0xFFFFFFFF` as the internal sparse sentinel; live slots hold at most `2^32 - 1` simultaneous entities and wrap `gen` from `0xFFFFFFFF` to `1`.
- Standalone `Store[T]` instances track entity generations stored in their dense table; register stores with `register_store[T](world, store)` so `world.despawn(e)` automatically removes components for despawned entities.
- Component stores, `CommandBuffer`, and `EcsWorld` use GC-managed `Array[T]` storage; `intersect2_into` and `intersect3_into` allow zero-GC query output into `with_arena` slices.

## Usage

```h
import "hl_ecs" as ecs

struct Pos
  x: F32
  y: F32
end

struct Vel
  dx: F32
  dy: F32
end

def example() -> Void
  world = ecs.EcsWorld.new()
  pos = ecs.Store[Pos].new()
  vel = ecs.Store[Vel].new()
  ecs.register_store[Pos](world, pos)
  ecs.register_store[Vel](world, vel)

  e = world.spawn()
  _ = pos.insert(e, Pos.new(0.0.to_f32, 0.0.to_f32))
  _ = vel.insert(e, Vel.new(1.0.to_f32, 2.0.to_f32))

  ecs.query2[Pos, Vel](pos, vel, fn(ent: Entity, p: Pos, v: Vel) -> Void do
    _ = pos.set(ent, Pos.new(p.x + v.dx, p.y + v.dy))
  end)
end
```

## Building and Testing

```sh
make build
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
