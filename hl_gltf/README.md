# hl_gltf

A pure-H glTF 2.0 and GLB binary asset loader for **H** (`hlc` `v0.4.0+`), built on `std/json`, `std/base64`, [`hl_linalg`](../hl_linalg), and [`hl_image`](../hl_image). Licensed under Apache-2.0.

## Features

- **GLB binary container**: `parse_glb` parses the 12-byte GLB v2 header and JSON/BIN chunks with strict length and bounds checks; `glb_pack` packs a JSON string and binary payload into a 4-byte-aligned GLB container.
- **glTF 2.0 loading**: `load_gltf_json`, `load_gltf_file`, `parse_gltf`, `load_glb`, and `load_glb_file` parse `asset`, `buffers`, `bufferViews`, `accessors`, `meshes`, `materials`, `textures`, `samplers`, `images`, `nodes`, `scenes`, and `animations`.
- **Buffer resolution**: supports GLB BIN chunks, embedded `data:*;base64,...` URIs via `std/base64`, and external file URIs via `std/fs`.
- **Typed accessor readers**: `read_positions`, `read_normals`, `read_uvs`, `read_vec4s`, `read_scalars_f32`, and `read_indices` (U8, U16, U32) with `byteStride` interleaved buffer support, normalized integer conversion, and overflow-safe bounds checks.
- **Image decoding**: `decode_image` decodes embedded `bufferView`, `data:` URI, or external file images (PNG, JPEG, BMP, QOI) into an `hl_image` `Image`.
- **Scene graph transforms**: `compute_world_transforms` computes hierarchical world `Mat4` transforms from node TRS (`T * R * S`) or explicit 4x4 matrices with cycle protection.

## Limits and Behavior

- Sparse accessors (`accessor.sparse`), Draco mesh compression, KTX2/Basis textures, morph targets, and skinning inverse-bind matrix evaluation are not implemented.
- External URI paths are resolved directly against `base_dir` without URL percent-decoding or HTTP fetching.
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
    if prim.position >= 0
      _ = gltf.read_positions(doc, prim.position.to_usize)?
    end
    if prim.indices >= 0
      _ = gltf.read_indices(doc, prim.indices.to_usize)?
    end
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
