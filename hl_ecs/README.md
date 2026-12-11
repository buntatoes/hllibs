# hl_ecs

A generational sparse-set Entity Component System library for **H** (`hlc` `v0.3.3+`). Licensed under Apache-2.0.

## Features

- **Generational entities**: `Entity` (`id: U32`, `gen: U32`, `raw()`, `is_null()`, `entity_from_raw`) and `EntityAllocator` (`spawn`, `despawn`, `is_alive`, `alive_count`, `capacity`, `clear`) with O(1) slot recycling and generation bumps that reject stale handles.
- **Generic sparse-set storage & change detection**: `Store[T]` (`insert`, `get`, `set`, `remove`, `has`, `clear`, `len`, `is_empty`, `entities`, `values`, `entity_at`, `at`, `set_at`, `each`, `each_mut`) using O(1) swap-remove to keep dense arrays packed contiguously, plus per-entity `added_tick` / `changed_tick` tracking (`set_tick`, `tick`, `insert_at_tick`, `set_at_tick`, `added_tick`, `changed_tick`, `added_since`, `changed_since`, `each_added`, `each_changed`) synchronized with `EcsWorld.tick()` / `EcsWorld.advance_tick()`.
- **Tags and resources**: `TagSet` (payload-free sparse set) and `Resource[T]` typed singleton slot, plus named tag (`add_tag`, `has_tag`, `remove_tag`, `tagged`, `tag_count`) and scalar/string resource (`set_i64`/`get_i64`, `set_f64`/`get_f64`, `set_str`/`get_str`) helpers on `EcsWorld`.
- **Deferred structural commands**: `CommandBuffer` (`defer_spawn`, `defer_spawn_with`, `defer_despawn`, `defer_fn`, `flush`, `flush_allocator`, `pending_count`, `last_spawned`, `clear`) safe for queueing structural edits while iterating stores.
- **Multi-store queries & exclusions**: `intersect2`, `intersect2_into`, `intersect3`, `intersect3_into`, `intersect4`, `intersect4_into`, `query2`, `query3`, and `query4` always iterate the smallest sparse set first; `intersect2_without`, `intersect2_without_into`, `intersect3_without`, `intersect3_without_into`, `query2_without`, and `query3_without` filter out entities present in any `EntityFilter` (`Store[E]` or `TagSet`). `*_into` helpers target caller-owned slices such as `with_arena` scratch buffers.
- **Staged system scheduler**: `SystemStage` (`startup`, `pre_update`, `update`, `post_update`, `render`) and `Scheduler` (`add_system`, `add_named_system`, `run_stage`, `run_named_stage`, `run_startup`, `run_frame`, `set_enabled`, `is_enabled`, `system_count`, `stage_system_count`, `has_run_startup`, `reset_startup`, `clear`). `run_startup` executes startup systems once; `run_frame` runs `pre_update -> update -> post_update -> render` and advances the world tick.
- **Entity hierarchy**: `Hierarchy` (`set_parent`, `remove_parent`, `parent_of`, `children_of`, `has_children`, `is_ancestor_of`, `walk_descendants`, `despawn_recursive`, `clear`) with cycle detection and `register_hierarchy(world, h)` integration so despawns detach links cleanly.

## Limits and Behavior

- `Entity` reserves `gen == 0` for the null handle (`Entity.zero()` / `entity_null()`) and `id == 0xFFFFFFFF` as the internal sparse sentinel; live slots hold at most `2^32 - 1` simultaneous entities and wrap `gen` from `0xFFFFFFFF` to `1`.
- Standalone `Store[T]` instances track entity generations and change-detection ticks in parallel dense arrays; register stores with `register_store[T](world, store)` so `world.despawn(e)` removes components and `world.advance_tick()` propagates the current tick automatically.
- Component stores, `CommandBuffer`, `Scheduler`, `Hierarchy`, and `EcsWorld` use GC-managed `Array[T]` storage; `intersect*_into` helpers allow zero-GC query output into `with_arena` slices.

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
