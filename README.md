# taichi.gsa

Staged GPU/CPU Kernel & Decoupled Data-Layout (Taichi-style) framework for **Geisha**.

- **Pure-Geisha Staged eDSL (`src/edsl.gsa`, `src/linalg.gsa`)**: Strongly-typed `ExprF` / `ExprI` / `ExprB` and zero-overhead `Vec2` / `Mat2` using Geisha's multi-parameter Open Concepts (`+ - * /` and unary `-`), plus structured control flow (`forRange`, `whileLoop`, `ifThen`, `ifThenElse`), mutable locals (`VarF`/`VarI`), threadgroup `sharedMem`, `barrier()`, and `atomicAdd`.
- **Decoupled SNode Data Layout (`src/field.gsa`)**: Switch between **SoA** and **AoS** on `StructFieldF` without changing a single line of kernel code.
- **Shape-Agnostic, Scalar-Lifted Structured SSA IR (`src/ir.gsa`)**: All runtime scalar parameters are lifted into a uniform buffer; topology is hashed with SHA-256 (`std.sha256`) for **0 recompilations** when shapes or scalar hyperparameters change.
- **Dual Native Backends (Zero C glue on macOS)**:
  - **Apple Metal GPU (`src/metal.gsa`, `src/codegen_msl.gsa`)**: 0 lines of C/ObjC — direct ARM64 `objc_msgSend`, runtime MSL compilation, Unified Memory (`MTLResourceStorageModeShared`), deferred `MTLCommandBuffer` batching, CAS-based `f32` atomics, and `threadgroup` shared memory + barriers.
  - **Native CPU (`src/codegen_cpu.gsa`)**: Emits portable C11, compiles once with `clang -O3 -shared -fPIC` into `~/.geisha/cache/taichi/<sha256>.dylib`, loads via `sys.ffi.dlOpen`, and supports deterministic threadgroup phase simulation for `sharedMem` + `barrier()` kernels.

## Quickstart

```sh
geisha test
```

## Module Layout

| Module | Responsibility |
| --- | --- |
| `src/device.gsa` | `Device` (`Cpu`, `Metal(Int)`) and Unified Memory `RawBuf` |
| `src/metal.gsa` | Zero-C Apple Metal runtime (`objc_msgSend`, MSL compiler, deferred batching) |
| `src/ir.gsa` | Structured SSA `KernelIR`, `KBuilder`, and SHA-256 topology signature |
| `src/edsl.gsa` | Strongly-typed scalar expressions, Open Concept ops, locals, shared memory, control flow |
| `src/linalg.gsa` | Zero-overhead `Vec2` and `Mat2` value types with operator overloading |
| `src/field.gsa` | `FieldF` / `FieldI` / `StructFieldF` with `SoA` <-> `AoS` layout lowering |
| `src/codegen_msl.gsa` | Structured IR -> Apple Metal MSL compute shader emitter |
| `src/codegen_cpu.gsa` | Structured IR -> Native C11 + dynamic library cache + barrier phase simulator |
| `src/taichi.gsa` | Unified `launchElements` / `launchTiled` / `sync` facade |
| `tests/spec.gsa` | Full CPU + Metal verification suite (zero-recompile, atomics, SoA/AoS, tiled reduction, 2D Neo-Hookean MPM88) |

## Roadmap

- **M1 (Done)**: Staged eDSL + Structured SSA IR + `SoA`/`AoS` `StructField` + Native CPU & Zero-C Metal backends + MPM88 & tiled reduction verified.
- **M2**: CUDA NVRTC/PTX backend + `tensor.gsa` zero-copy `Tensor <-> Field` bridge & `customVjp` integration.
- **M3**: Sparse SNode (`Bitmasked` blocks, `Morton` Z-order, `HashGrid`) + DiffTaichi IR-level reverse-mode AD.
- **M4**: macOS real-time zero-copy `CAMetalLayer` visualizer (`objc.gsa`).
