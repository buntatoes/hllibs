# Changelog

## [Unreleased]

- Licensed under the Apache License, Version 2.0 (`Apache-2.0`, [LICENSE](LICENSE)).
- Exported `types`, `spv_builder`, and `custom_shaders` alongside `spv_pack`, `materials`, `ocean`, and `cloth` from the package root (`src/lib.hln`).
- Stored precompiled SPIR-V 1.0 shader packs in `.rodata` `StaticArray[U32, N]` tables with `@[nogc]` `*_len()`, `*_ptr()`, `*_slice()`, `hlsh_fill_*`, and `hlsh_copy_u32()` helpers (`src/spv_pack.hln`).
- Added typed C-ABI contracts (`Vertex3D`, `TexStyle`, `PushFrame`, `PushTonemap` with compile-time `static_assert` size/alignment checks), `spv_magic`, `SpvHeaderInfo`, and a pure-H `@[nogc]` SPIR-V framing validator (`spv_inspect`, `spv_validate_structure`) in `src/types.hln`.
- Added a pure-H SPIR-V 1.0 assembler (`class SpvBuilder` in `src/spv_builder.hln`) and zero-dependency authored shaders (`hlsh_build_flat_unlit_vert`, `hlsh_build_flat_unlit_frag`, `hlsh_build_shadow_depth_vert`, `hlsh_build_shadow_depth_frag`, `hlsh_build_sky_frag`, `hlsh_build_tonemap_frag`) in `src/custom_shaders.hln`.
- Added `pbr_terracotta()`, `pbr_to_push_frame()`, and `tonemap_default()`, and updated `pbr_preset_by_index()` for 6 presets (`0`–`5`) in `src/materials.hln`.
- Parameterized `ocean_build_grid_ex()` (with `segs == 0` guard and vertex capacity clamping) and added `ocean_put_vertex3d()` and shared-vertex indexed mesh generation in `ocean_build_indexed_grid()` (`src/ocean.hln`).
- Switched `src/cloth.hln` to builtin `.sqrt()` and `std/math` (`sin_f32`, `pi`, `tau`), removing `cloth_sqrt`, `cloth_sin`, `cloth_pi`, `cloth_two_pi`, and `cloth_half_pi`, and added `cloth_pin()`, `cloth_unpin()`, `cloth_collide_sphere()`, `cloth_collide_plane()`, and `cloth_write_indexed_mesh()`.
- Expanded `tests/hlshaders_test.hln` to cover `.rodata` shader accessors and fill parity, `spv_inspect` negative checks, all 6 `SpvBuilder` shaders, ABI struct sizes, all 6 PBR and 3 fluid presets, `pbr_to_push_frame`/`tonemap_default`, indexed ocean/cloth grids, and cloth pin/collision APIs.

## 0.1.0

- Initial release of `hlshaders` (`Apache-2.0`).
- Added `spirv-val`-verified SPIR-V 1.0 shaders: Cook-Torrance GGX PBR with studio IBL & ACES Filmic tone mapping, 64-step 3D SDF raymarched liquid mercury metaballs with soft shadows & AO, and 4-octave Gerstner ocean waves with subsurface scattering & Fresnel reflections (`src/spv_pack.hln`).
- Added PBR material and fluid preset catalog (`src/materials.hln`).
- Added 3D ocean mesh generator (`src/ocean.hln`).
- Added `@[nogc]` 3D Verlet spring-mass cloth physics simulator with structural/shear constraints, turbulent wind, and smooth vertex normal recalculation (`src/cloth.hln`).
