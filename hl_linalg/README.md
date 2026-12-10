# hl_linalg

A `@[nogc]` 3D linear algebra library written in H.

`hl_linalg` provides C-ABI value structs (`Vec2`, `Vec3`, `Vec4`, `Mat4`, `Quat`, `Aabb`) backed by `F32` (with column-major `StaticArray[F32, 16]` matrices matching `hlgraphics` and `hlshaders`), alongside `F64` variants (`Vec2d`, `Vec3d`, `Vec4d`, `Mat4d`, `Quatd`, `Aabbd`) in `hl_linalg/f64`.

## Features

- `Vec2`: `+`, `-`, `*`, `/`, `==`, `neg`, `mul`, `dot`, `perp_dot`, `length`, `length_sq`, `distance`, `normalize`, `lerp`, `min_comp`, `max_comp`, `approx_eq`, `to_f64`
- `Vec3`: `+`, `-`, `*`, `/`, `==`, `neg`, `mul`, `dot`, `cross`, `length`, `length_sq`, `distance`, `normalize`, `lerp`, `min_comp`, `max_comp`, `clamp`, `reflect`, `approx_eq`, `to_vec4`, `to_f64`
- `Vec4`: `+`, `-`, `*`, `/`, `==`, `neg`, `mul`, `dot`, `length`, `length_sq`, `distance`, `normalize`, `lerp`, `xyz`, `approx_eq`, `to_f64`
- `Mat4`: column-major 4x4 matrices with `mat4_identity`, `mat4_translate`, `mat4_translate_xyz`, `mat4_scale`, `mat4_scale_xyz`, `mat4_rotate_x`, `mat4_rotate_y`, `mat4_rotate_z`, `mat4_perspective`, `mat4_perspective_vk`, `mat4_ortho`, `mat4_look_at`, `at`, `set_at`, `col_vec4`, `mul` / `*`, `mul_vec4`, `transform_point`, `transform_dir`, `transpose`, `determinant`, `inverse`, `approx_eq`, `to_f64`
- `Quat`: `quat_identity`, `quat_from_axis_angle`, `quat_slerp`, `==`, `mul` / `*`, `dot`, `length`, `length_sq`, `normalize`, `conjugate`, `rotate_vec3`, `slerp`, `to_mat4`, `approx_eq`, `to_f64`
- `Aabb`: `aabb_new`, `aabb_from_center_half_extents`, `==`, `center`, `size`, `half_extents`, `contains`, `contains_aabb`, `intersects`, `expand`, `merge`, `transform`
- `hl_linalg/f64`: `Vec2d`, `Vec3d`, `Vec4d`, `Mat4d` (including `determinant`, `inverse`), `Quatd`, `Aabbd`

## Testing

```sh
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
