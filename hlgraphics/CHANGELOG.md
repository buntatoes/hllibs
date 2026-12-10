# Changelog

## 0.1.0

- Initial release of `hlgraphics` (`Apache-2.0`).
- Added `@[nogc]` ARGB8888 color math, blending, and modern dark/light themes (`src/color.hln`).
- Added dynamic FreeType2 anti-aliased typography with glyph caching and pure-H 8x8 bitmap fallback (`src/font.hln`, `src/font8x8.hln`).
- Added `@[nogc]` 2D canvas with clip stack, linear gradients, SDF rounded rectangles, soft drop shadows, anti-aliased circles/checkmarks, and PPM export (`src/canvas.hln`).
- Added Vulkan hardware probing and WSI quirk classification for NVIDIA (proprietary & NVK), Intel (ANV Gen9.5/Gen12/Arc/Xe2/Xe3), AMD (RADV/AMDVLK), and software fallback (`src/gpu.hln`).
- Added `@[nogc]` 3D math, procedural meshes (Torus, Crystal Icosahedron, Cube, Sphere), interactive particle bursts, and CPU Z-buffer Blinn-Phong fallback renderer (`src/render3d.hln`).
- Added hardware-accelerated Vulkan 3D GPU offscreen pipeline (`B8G8R8A8_UNORM` + `D32_SFLOAT`, `spirv-val` verified Blinn-Phong + rim-light solid and wireframe SPIR-V shaders) in `src/vk.hln` and `src/vk_shaders.hln`.
