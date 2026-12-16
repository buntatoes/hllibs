<p align="center"><img src="logo.png" alt="hlgpu logo" width="160"></p>

# hlgpu

GPU compute runtime and SPIR-V kernel builder for the H programming language.

## Current Status

`hlgpu` is heavily in development (`0.1.0`). APIs, kernel builders, and runtime interfaces will change as GPU support matures.

## Project Scope

`hlgpu` exists to build native, first-class GPU compute support for H in a single standalone repository that anyone can fork, study, or contribute to. The long-term goal is to grow a practical GPU compute stack for H that can compete with established GPU compute ecosystems.

The library has no external dependencies and compiles directly with `hlc`. It can be built and tested on its own, or linked into `hllibs` and other H projects through `h.toml`.


## Quick Start

### Build and Test Standalone

Requires `hlc` in `PATH`. If a Vulkan compute driver is available, the test suite runs live GPU dispatches in addition to offline SPIR-V verification. Without a Vulkan driver, offline verification tests still run and live GPU tests skip cleanly.

```sh
make build
make test
```

You can also invoke the test runner directly:

```sh
hlc test -I src tests/hlgpu_test.hln
```

### Use in an H Project

Add `hlgpu` as a dependency in your project's `h.toml`:

```toml
[dependencies]
hlgpu = "../hlgpu"
```

### Minimal Example

```h
import "hlgpu"

def main() -> Void
  dev_opt = gpu_create_device()
  if dev_opt == nil
    return
  end
  dev = dev_opt
  defer dev.destroy()

  a: Array[F32] = [1.0.to_f32, 2.0.to_f32, 3.0.to_f32, 4.0.to_f32]
  b: Array[F32] = [10.0.to_f32, 20.0.to_f32, 30.0.to_f32, 40.0.to_f32]

  ba_opt = dev.create_buffer_f32(a.as_slice, false)
  bb_opt = dev.create_buffer_f32(b.as_slice, false)
  bo_opt = dev.create_storage_buffer(16, false)
  pipe_opt = dev.create_pipeline_from_builder(kernel_vec_add_f32_builder(64))
  if ba_opt == nil or bb_opt == nil or bo_opt == nil or pipe_opt == nil
    return
  end
  ba = ba_opt
  bb = bb_opt
  bo = bo_opt
  pipe = pipe_opt
  defer ba.destroy()
  defer bb.destroy()
  defer bo.destroy()
  defer pipe.destroy()

  pk = PushPacker.new()
  _ = pk.push_u32(4)
  bufs: Array[GpuBuffer] = [ba, bb, bo]
  _ = dev.dispatch(pipe, bufs.as_slice, pk.as_slice(), div_ceil_u32(4, 64))

  result = bo.download_f32(4)
end
```

## Related Projects

- [h-lang](https://github.com/buntatoes/h-lang): The H compiler and standard library.
- [hllibs](https://github.com/buntatoes/hllibs): Collection of libraries for H.

## License

Licensed under the BSD 3-Clause License. See [LICENSE](LICENSE) for details.
