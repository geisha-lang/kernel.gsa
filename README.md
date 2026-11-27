# kernel.gsa

Staged GPU/CPU Kernel & Decoupled Data-Layout framework for **Geisha**.

- **Plain ADTs as Structured Fields (`src/field.gsa`)**: Zero-keyword `Generic` deriving (`data Particle : FieldElem { x: Vec2, v: Vec2, c: Mat2, f: Mat2 }`) — no magic channel indices; switch between **SoA** and **AoS** without changing a single line of kernel code.
- **Natural Math eDSL (`src/edsl.gsa`, `src/linalg.gsa`)**: Implicit active builder stack + mixed host/kernel Open Concept operators (`0.5 * (1.5 - fx) * (1.5 - fx)`, `dt * newC`, `tid / nGrid`), zero-overhead `Vec2`/`Mat2`, auto-captured buffers (`useField` / `useStruct`), `sharedMem` + `barrier()`, and `atomicAdd`.
- **Compile Once, Dispatch Hot (`src/run.gsa`, `src/ir.gsa`)**: `compileElements` / `compileTiled` separate tracing & SHA-256 caching from zero-overhead `dispatch(k)`. Runtime scalars use lossless 32-bit uniform slots (`f32` and full-range `i32`) for **0 recompilations** when shapes or hyperparameters change.
- **Dual Native Backends (Zero C glue on macOS)**:
  - **Apple Metal GPU (`src/metal.gsa`, `src/codegen_msl.gsa`)**: 0 lines of C/ObjC — direct ARM64 `objc_msgSend`, runtime MSL compilation, Unified Memory (`MTLResourceStorageModeShared`), deferred `MTLCommandBuffer` batching, CAS-based `f32` atomics, and `threadgroup` shared memory + barriers.
  - **Native CPU (`src/codegen_cpu.gsa`)**: Emits portable C11, compiles once with `clang -O3 -shared -fPIC` into `~/.geisha/cache/kernel/<sha256>.dylib`, loads via `sys.ffi.dlOpen`, fans out multi-core via POSIX `pthread`, and supports deterministic threadgroup phase simulation for `sharedMem` + `barrier()` kernels.

## Quickstart

```sh
geisha test
```

## Module Layout

| Module | Responsibility |
| --- | --- |
| `src/device.gsa` | `Device` (`Cpu`, `Metal(Int)`), Unified Memory `RawBuf`, lossless 32-bit bitcast |
| `src/metal.gsa` | Zero-C Apple Metal runtime (`objc_msgSend`, MSL compiler, deferred batching) |
| `src/ir.gsa` | Structured SSA `KernelIR`, implicit builder stack, auto-captured buffers, SHA-256 signature |
| `src/edsl.gsa` | Strongly-typed scalar expressions, mixed host/kernel ops, locals, shared memory, control flow |
| `src/linalg.gsa` | Zero-overhead `Vec2` and `Mat2` value types with operator overloading |
| `src/field.gsa` | `FieldElem` Generic deriving + `StructField` (`SoA` <-> `AoS`) & auto-capturing handles |
| `src/codegen_msl.gsa` | Structured IR -> Apple Metal MSL compute shader emitter |
| `src/codegen_cpu.gsa` | Structured IR -> Native C11 + dynamic library cache + `pthread` multi-core dispatch |
| `src/run.gsa` | `compileElements` / `compileTiled` / `dispatch` / `launch*` / `sync` |
| `tests/spec.gsa` | Full CPU + Metal verification suite (zero-recompile, lossless i32, atomics, Generic ADT SoA/AoS, tiled reduction, 2D Neo-Hookean MPM88) |

## Roadmap

- **M1 (Done)**: Staged eDSL + Structured SSA IR + Generic ADT `SoA`/`AoS` `StructField` + Native Multi-Core CPU & Zero-C Metal backends + MPM88 & tiled reduction verified.
- **M2**: CUDA NVRTC/PTX backend + `tensor.gsa` zero-copy `Tensor <-> Field` bridge & `customVjp` integration.
- **M3**: Sparse SNode (`Bitmasked` blocks, `Morton` Z-order, `HashGrid`) + IR-level reverse-mode AD.
- **M4**: macOS real-time zero-copy `CAMetalLayer` visualizer (`objc.gsa`).
