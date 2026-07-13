# CMSIS-NN middleware

Arm CMSIS-NN is fetched at configure time via CMake FetchContent (CMSIS-Core 5.9.0 + CMSIS-NN v6.0.0). Only convolution and support kernels are enabled to keep firmware size small.

## Files

| File | Role |
|------|------|
| `nn_inference.c/h` | Demo `arm_convolve_wrapper_s8()` hook with quantized weights/bias |
| `port/` | Freestanding C library stubs (`stdint.h`, `string.h`, …) for toolchains without newlib |

## Offline builds

First configure requires network access. Cached sources live under `firmware/build/_deps/`. Reconfigure with the same build directory works offline afterward.
