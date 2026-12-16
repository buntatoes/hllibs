# Changelog

All notable changes to `hlgpu` are documented in this file.

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- **Cross-platform Vulkan loader (`src/vk_compute.hln`)**: Added Windows dynamic loading (`vulkan-1.dll` via `LoadLibraryA`/`GetProcAddress`/`FreeLibrary`) alongside existing POSIX `dlopen`/`dlsym` support on Linux, FreeBSD, and macOS.
- **Runtime performance & device features (`src/vk_compute.hln`, `src/device.hln`)**:
  - Persistent host-visible buffer mapping (`vkMapMemory` once at creation, `vkUnmapMemory` on destroy) and reusable growable upload/download staging buffers for device-local transfers.
  - Multi-GPU enumeration (`gpu_enumerate_devices`) and extended `GpuDeviceInfo` reporting (`min_storage_buffer_offset_alignment`, `timestamp_period`, `timestamp_valid_bits`, `subgroup_size`, `subgroup_ops`, `supports_f64`, `supports_i64`, `supports_f16`).
  - Hardware GPU timestamp profiling via `VkQueryPool` (`ComputeEncoder.write_timestamp`, `GpuDevice.timestamp_ns`, `GpuDevice.timestamp_ms`).
  - Async compute submission (`GpuDevice.begin_compute_async`, `ComputeEncoder.submit_async`, `GpuFence.wait`, `GpuFence.is_signaled`).
  - Buffer sub-range descriptor binding (`BufferBinding`, `GpuBuffer.binding`, `ComputeEncoder.dispatch_ranges`, `GpuBuffer.upload_bytes_at`, `download_bytes_at`, `upload_f32_at`, `download_f32_at_into`).
  - Indirect compute dispatch (`ComputeEncoder.dispatch_indirect`, `compute_to_indirect_barrier`).
  - Pipeline specialization constants (`SpecConstants`, `create_pipeline_with_spec`, `create_pipeline_from_builder_with_spec`).
  - Slab and coalescing free-list `VkDeviceMemory` sub-allocator (64 MiB slabs, up to 32 blocks and 256 free spans, automatic dedicated fallback for allocations above 32 MiB, block-level persistent mapping) with `GpuDevice.memory_stats()` / `GpuMemoryStats`.
  - `VkPipelineCache` persistence (`GpuDevice.save_pipeline_cache`, `GpuDevice.load_pipeline_cache`) and named in-memory pipeline caching (`get_cached_pipeline`, `cache_pipeline`, `get_or_create_pipeline`).
  - External Vulkan context attachment and zero-copy buffer interop (`gpu_create_device_from_vulkan`, `GpuDevice.wrap_external_buffer`, `raw_vk_instance`, `raw_vk_phys_device`, `raw_vk_device`, `raw_vk_queue`, `raw_vk_queue_family`) for sharing a `VkDevice` and GPU buffers with graphics runtimes such as `hlgraphics`.
  - Binary `.spv` module load/save helpers (`gpu_load_spirv_file`, `gpu_save_spirv_file`) and `F64`/`U64`/`U16` buffer and 8-byte aligned `PushPacker` helpers.
- **Expanded SPIR-V 1.3 `KernelBuilder` & disassembler (`src/kernel.hln`)**:
  - Extended scalar types (`F64`, `I64`, `U64`, `F16` with lazy `Float64`, `Int64`, `Float16`, `StorageBuffer16BitAccess` capabilities and `SPV_KHR_16bit_storage` extension emission) plus width conversions (`cast_f32_to_f64`, `cast_f64_to_f32`, `cast_f16_to_f32`, `cast_f32_to_f16`, `cast_u32_to_u64`, `cast_u64_to_u32`, `cast_i32_to_i64`, `cast_i64_to_i32`, `cast_u64_to_f64`, `cast_f64_to_u64`).
  - Vector types (`VecVal`, `vec2_f32`, `vec3_f32`, `vec4_f32`, `vec_splat_f32`, `vec_extract`, `vec_add`/`sub`/`mul`/`div`/`fma`/`dot`, and `Vec4[F32]` storage buffers).
  - Subgroup / wavefront built-ins and operations (`subgroup_size`, `num_subgroups`, `subgroup_id`, `subgroup_local_id`, `subgroup_elect`, `subgroup_all`, `subgroup_any`, `subgroup_broadcast_first`, `subgroup_shuffle`, `subgroup_shuffle_xor`, `subgroup_shuffle_down`, `subgroup_add`, `subgroup_mul`, `subgroup_min`, `subgroup_max`, `subgroup_inclusive_add`, `subgroup_exclusive_add`).
  - Specialization constants (`spec_const_u32`, `spec_const_i32`, `spec_const_f32`, `spec_const_bool`), additional math intrinsics (`fract`, `sabs`, `asin`, `acos`, `atan`, `sinh`, `cosh`, `umin`, `umax`, `smin`, `smax`, `uclamp`, `sclamp`), and expanded atomics (`atomic_cas_*`, `atomic_exchange_*`, `atomic_sub_*`, `atomic_and_*`, `atomic_or_*`, `atomic_xor_*`, and portable CAS-loop `atomic_add_f32_buffer`).
  - Pure-H SPIR-V disassembler (`disassemble_spirv`, `spv_opcode_name`) for inspecting generated SPIR-V word streams without external tools.
- **Built-in compute kernels (`src/kernels.hln`)**: Added `silu_f32`, `sigmoid_f32`, fused `swiglu_f32`, in-place `rope_f32`, numerically stable row-wise `softmax_f32`, `rmsnorm_f32`, `layernorm_f32`, bank-conflict-free tiled `transpose_f32`, 2D 4x4 register-tiled `matmul_reg_f32`, 3D `batched_matmul_f32`, `gemv_f32`, direct quantized `gemv_q8_0_f32` (36-byte block ABI) and `gemv_q4_0_f32` (20-byte block ABI), `dot_f32`, `reduce_max_f32`, `reduce_sum_subgroup_f32`, Blelloch exclusive `prefix_sum_u32`, and 256-bin privatized `histogram_u32`.
- **Tests & benchmarks (`tests/hlgpu_test.hln`, `examples/bench.hln`, `Makefile`)**: Expanded test suite to 9 suites (12,370 checks) covering all new kernels, SPIR-V features, disassembler, sub-allocator, pipeline cache, and external Vulkan interop (all 29 generated SPIR-V modules verified with `spirv-val --target-env vulkan1.1`), and added `make bench` live GPU throughput benchmark.

## [0.1.0] - 2026-12-15

### Added

- **SPIR-V 1.3 compute kernel builder (`src/kernel.hln`)**: `KernelBuilder` for emitting `GLCompute` SPIR-V 1.3 modules directly in H, supporting storage buffers, push constants, workgroup shared memory, structured `if`/`else` and loop control flow, control barriers, buffer atomics, and `GLSL.std.450` math intrinsics.
- **SPIR-V structural verifier (`src/kernel.hln`)**: `verify_spirv` and `spirv_to_bytes` for validating SPIR-V headers, instruction bounds, entry points, execution modes, storage buffer bindings, push constants, workgroup memory, and barriers.
- **Dynamic Vulkan 1.1 compute runtime (`src/vk_compute.hln`)**: `@[nogc]` FFI layer loading `libvulkan` or MoltenVK at runtime via `dlopen`/`dlsym` on FreeBSD, Linux, and macOS with no link-time Vulkan dependency.
- **High-level compute API (`src/device.hln`)**: `GpuDevice`, `GpuDeviceInfo`, `GpuBuffer`, `ComputePipeline`, `ComputeEncoder`, `PushPacker`, and `div_ceil_u32` supporting host-visible and device-local buffers with automatic staging transfers, multi-pass command recording with explicit compute memory barriers, and fence synchronization.
- **Built-in compute kernels (`src/kernels.hln`)**: `vec_add_f32`, `saxpy_f32`, `relu_f32`, `gelu_f32`, tiled shared-memory `matmul_f32`, and workgroup tree `reduce_sum_f32`.
- **Test suite (`tests/hlgpu_test.hln`)**: 4 test suites (2,621 assertions) covering offline SPIR-V verification, malformed stream rejection, custom shared-memory and atomic kernel generation, and live Vulkan GPU compute execution across all built-in kernels and multi-pass reductions.
- **Standalone package configuration**: `h.toml` package manifest and `Makefile` (`build`, `test`, `clean`) with zero external dependencies.
