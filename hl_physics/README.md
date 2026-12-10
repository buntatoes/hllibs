# hl_physics

A 2D/3D collision, BVH, and rigid-body physics library for **H** (`hlc` `v0.3.3+`), built on [`hl_linalg`](../hl_linalg). Licensed under Apache-2.0.

## Features

- **`@[nogc]` shapes and query result types (`@[repr(C)]`)**: `Circle2D`, `Rect2D`, `Sphere`, `Capsule3D`, `Plane`, `Ray`, `Triangle`, `Obb3D`, `RayHit`, `ContactManifold`.
- **`@[nogc]` overlap and contact queries** (normals point from shape A toward shape B):
  - `circle_circle`, `circle_rect`, `rect_rect`
  - `aabb_aabb`, `sphere_sphere`, `sphere_aabb`, `sphere_obb`, `capsule_sphere`, `capsule_obb`
  - `obb_obb` (15-axis SAT with face polygon clipping and edge-edge closest points)
- **`@[nogc]` ray intersections**: `ray_aabb`, `ray_obb`, `ray_sphere`, `ray_plane`, `ray_triangle` (Moller-Trumbore).
- **Flat index-based `Bvh`**: `bvh_new`, `build`, `query_aabb`, `query_aabb_into`, `raycast`, `raycast_with`, `raycast_all_into`, and idempotent `destroy`.
- **Sequential-impulse rigid-body worlds**: `PhysicsWorld2D` (`RigidBody2D`) and `PhysicsWorld3D` (`RigidBody3D`) with static and dynamic bodies, gravity, semi-implicit Euler integration, restitution with velocity threshold, Coulomb friction, and positional Baumgarte stabilization.

## Limits and Behavior

- `Bvh` allocates internal node, index, and AABB buffers via `Heap.alloc_slice`; call `bvh.destroy()` (or `defer bvh.destroy()`) when done, and `build()` frees prior buffers before rebuilding. BVH traversal uses a fixed 64-entry stack.
- `PhysicsWorld2D` resolves linear translation, restitution, and friction for circles and axis-aligned rectangles without 2D angular rotation.
- `PhysicsWorld3D` uses BVH broadphase pair detection, supports spheres, capsules, and oriented boxes (`Quat` orientation, 4-point clipped box-box manifolds), and uses discrete fixed-step integration without continuous collision detection (CCD). `PhysicsWorld3D.raycast` tests exact `Sphere`/`Obb3D` shapes and capsule world AABBs.

## Usage

```h
import "hl_linalg" as la
import "hl_physics" as phys

def example() -> Void
  world = phys.PhysicsWorld3D.new(la.vec3(0.0.to_f32, -9.81.to_f32, 0.0.to_f32))
  _ = world.add_body(phys.rigid_body_3d_box(
    la.vec3(0.0.to_f32, -1.0.to_f32, 0.0.to_f32),
    la.vec3(10.0.to_f32, 1.0.to_f32, 10.0.to_f32),
    0.0.to_f32,
    true
  ))
  ball = world.add_body(phys.rigid_body_3d_sphere(
    la.vec3(0.0.to_f32, 4.0.to_f32, 0.0.to_f32),
    0.5.to_f32,
    1.0.to_f32
  ))
  i: Usize = 0
  while i < 60
    world.step((1.0 / 60.0).to_f32)
    i += 1
  end
  _ = world.get_body(ball)
end
```

## Building and Testing

```sh
make build
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
