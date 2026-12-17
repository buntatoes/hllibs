# hl_gltf

A pure-H glTF 2.0 and GLB binary asset loader, animation/skinning evaluator, and exporter for **H** (`hlc` `v0.4.0+`), built on `std/json`, `std/base64`, [`hl_linalg`](../hl_linalg), and [`hl_image`](../hl_image). Licensed under Apache-2.0.

## Features

- **GLB binary container (`src/glb.hln`)**: `parse_glb` parses the 12-byte GLB v2 header and JSON/BIN chunks with strict 4-byte alignment and bounds checks; `glb_pack` packs a JSON string and binary payload into a 4-byte-aligned GLB container.
- **glTF 2.0 loading (`src/lib.hln`)**: `load_gltf_json`, `load_gltf_file`, `parse_gltf`, `load_glb`, and `load_glb_file` parse `asset`, `buffers`, `bufferViews`, `accessors` (including `accessor.sparse` and omitted `bufferView` zero-filled bases), `meshes` (including `mesh.weights` and `primitive.targets` morph targets), `materials`, `textures`, `samplers`, `images`, `nodes` (`skin`, `camera`, `weights`, matrix/TRS), `scenes`, `cameras`, `skins`, and `animations`.
- **Safe URI resolution**: supports GLB BIN chunks, embedded `data:*;base64,...` URIs via `std/base64`, and external file URIs via `std/fs` with `percent_decode_uri` (`%XX` decoding) and strict traversal protection (`resolve_safe_uri` rejects malformed `%`, `%00`, `..`, absolute paths, drive letters, backslashes, schemes, and symlinks escaping `base_dir`).
- **Typed accessor readers with sparse overlays**: `read_positions`, `read_normals`, `read_tangents`, `read_uvs`, `read_vec4s`, `read_scalars_f32`, `read_indices` (`U8`/`U16`/`U32`), `read_joints` (`U8`/`U16`), `read_weights` (`F32`, normalized `U8`/`U16`), and `read_inverse_bind_matrices` (`MAT4` `F32`, column-major) with `byteStride` interleaving, normalized integer conversion, sparse overlay application, and overflow-safe bounds checks.
- **Cameras and geometry helpers**: `camera_projection_matrix` (OpenGL clip space) and `camera_projection_matrix_vk` (Vulkan Y-down `[0, 1]` Z clip space) for finite/infinite perspective and orthographic cameras; `compute_primitive_aabb`, `compute_scene_aabb`, `generate_flat_normals`, and `generate_smooth_normals`.
- **Animation sampling and skinning (`src/skin_anim.hln`)**: `NodePose`, `sample_animation` (`STEP`, `LINEAR` with shortest-path quaternion `slerp`, and `CUBICSPLINE` Hermite splines across `translation`, `rotation`, `scale`, and `weights` with binary-search keyframe lookup and optional looping), `compute_pose_world_transforms`, and `compute_joint_matrices`.
- **glTF 2.0 / GLB exporter (`src/export.hln`)**: `GltfBuilder` builds 4-byte-aligned binary buffers, `bufferViews`, `accessors` (with `POSITION` `min`/`max`), PBR materials, meshes, perspective/orthographic cameras, nodes, and scenes, exporting via `build_gltf_json_embedded()` (base64 data URI) or `build_glb()`.
- **Image decoding**: `decode_image` decodes embedded `bufferView`, `data:` URI, or external file images (PNG, JPEG, BMP, QOI) into an `hl_image` `Image`.

## Limits and Behavior

- Draco mesh compression, KTX2/Basis Universal textures, and HTTP/HTTPS URI fetching are not implemented.
- `GltfBuilder` currently exports triangle primitives with `POSITION`, `NORMAL`, `TEXCOORD_0`, and `U32` indices; animation and skin serialization are not yet exposed on `GltfBuilder`.
- All parsed document structures use GC-managed `class` and `Array` types.

## Usage

```h
import "hl_gltf" as gltf
import "std/result"

def load_example(path: String) -> Result[Void, String]
  doc = gltf.load_glb_file(path)?
  worlds = gltf.compute_world_transforms(doc)
  if doc.meshes.len > 0 and doc.meshes[0].primitives.len > 0
    prim = doc.meshes[0].primitives[0]
    _ = gltf.compute_primitive_aabb(doc, prim)?
    if prim.indices >= 0
      _ = gltf.read_indices(doc, prim.indices.to_usize)?
    end
  end
  if doc.animations.len > 0
    poses = gltf.sample_animation(doc, 0, 0.5.to_f32, true)?
    _ = gltf.compute_pose_world_transforms(doc, poses)?
  end
  _ = worlds
  Result[Void, String].ok(nil)
end
```

## Building and Testing

```sh
make build
make test
```

## License

Apache-2.0 — see [LICENSE](LICENSE).
