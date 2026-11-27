# kernel.gsa

Staged GPU/CPU Kernel, Decoupled SNode Data-Layout & Differentiable Compute framework for **Geisha**.

- **Plain ADTs as Structured Fields (`src/field.gsa`, `src/sparse.gsa`)**: Zero-keyword `Generic` deriving (`data Particle : FieldElem { x: Vec2, v: Vec2, c: Mat2, f: Mat2 }`) — switch between **SoA**, **AoS**, and **2D Morton (Z-order)** without changing a single line of kernel code, plus 2-level **Bitmasked Sparse SNode** (`SparseField2D`) with active-block tracking and empty-block skipping.
- **IR-Level Source-to-Source Reverse-Mode AD (`src/ad.gsa`)**: `compileWithGrad` transforms any forward `KernelIR` into a native backward adjoint kernel (supporting math ops, branches, mutable locals, and automatic `atomicAdd` scatter gradients) that runs on CPU, Metal, and CUDA.
- **Natural Math eDSL (`src/edsl.gsa`, `src/linalg.gsa`)**: Implicit active builder stack + mixed host/kernel Open Concept operators (`0.5 * (1.5 - fx) * (1.5 - fx)`, `dt * newC`, `tid / nGrid`), zero-overhead `Vec2`/`Mat2`, auto-captured buffers (`useFieldF` / `useStruct` / `useSparse2D`), `sharedMem` + `barrier()`, and `atomicAdd`.
- **Compile Once, Dispatch Hot (`src/run.gsa`, `src/ir.gsa`)**: `compileElements` / `compileTiled` / `compileWithGrad` separate tracing & SHA-256 caching from zero-overhead `dispatch(k)`. Runtime scalars use lossless 32-bit uniform slots (`f32` and full-range `i32`) for **0 recompilations** when shapes or hyperparameters change.
- **Zero-Copy External Buffer Bridge (`src/device.gsa`, `src/field.gsa`)**: `rawBufFromExternal` / `field1DFFromExternal` wrap external `ForeignPtr`/`MTLBuffer` storage (e.g. `tensor.gsa` Tensors) with zero copies.
- **Multi-Backend Execution (Zero C glue on macOS)**:
  - **Apple Metal GPU (`src/metal.gsa`, `src/codegen_msl.gsa`)**: 0 lines of C/ObjC — direct ARM64 `objc_msgSend`, runtime MSL compilation, Unified Memory, deferred `MTLCommandBuffer` batching.
  - **Native CPU (`src/codegen_cpu.gsa`)**: Emits portable C11, compiles once with `clang -O3 -shared -fPIC` into `~/.geisha/cache/kernel/<sha256>.dylib`, loads via `sys.ffi.dlOpen`, fans out multi-core via POSIX `pthread`, and simulates `sharedMem` + `barrier()` deterministically.
  - **NVIDIA CUDA (`src/cuda.gsa`, `src/codegen_cuda.gsa`)**: Zero-`nvcc` runtime CUDA C codegen & dynamic `libnvrtc.so` / `libcuda.so.1` loader.

## Quickstart

```sh
geisha test
```

## Roadmap

- **M1 (Done)**: Staged eDSL + Structured SSA IR + Generic ADT `SoA`/`AoS` `StructField` + Multi-Core CPU & Zero-C Metal backends + MPM88 & tiled reduction.
- **M2 (Done)**: CUDA NVRTC/PTX codegen & dynamic runtime + zero-copy external buffer bridge (`tensor.gsa` interop).
- **M3 (Done)**: `Morton` Z-order 2D layout, `Bitmasked` 2D sparse SNode (`SparseField2D`), and IR-level source-to-source reverse-mode AD (`compileWithGrad`, verified by central-difference gradcheck & differentiable inverse ballistics on CPU & Metal).
- **M4 (Done)**: Zero-C GPU/CPU `Canvas`, binary PPM export, native macOS real-time `AppKit`/`CALayer` window (`src/gui.gsa`), and runnable Metal GPU demos (`examples/mpm88/`, `examples/julia/`).
