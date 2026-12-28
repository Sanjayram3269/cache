# Cache-Aware Matrix Multiplication in C++

A systems-programming project comparing conventional row-major matrix multiplication with a cache-blocked implementation. It explores memory access patterns, spatial locality, loop ordering, and empirical performance measurement.

> **Reproducibility:** Performance varies with CPU, compiler, flags, operating system, and background load. Run the benchmark on your machine and use its CSV output as the source of truth. Do not treat figures from another environment as your own.

## What it demonstrates

- Baseline triple-loop matrix multiplication.
- Cache-blocked (tiled) matrix multiplication.
- Row-major storage and contiguous inner-loop traversal.
- Numerical comparison between implementations.
- Repeated timing with median runtime and calculated speedup.

## Algorithms

For square matrices, the operation is `C[i,j] = sum_k A[i,k] * B[k,j]`.

1. **Baseline (i-j-k):** conventional triple-loop implementation.
2. **Blocked (i-k-j):** processes tiles and updates contiguous output-row segments. The block size is configurable at compile time.

Blocking creates opportunities to reuse matrix elements in cache. A tile size of 32 is a starting point; the best size depends on the processor and workload.

## Build and run

Requirements: GCC or Clang with C++17 support, GNU Make, and Bash for the helper script.

```bash
make
./build/matmul_bench 512 5
```

Arguments are matrix dimension `N` and number of timed repetitions (default: 5).

Run the benchmark sweep:

```bash
chmod +x scripts/run_benchmarks.sh
./scripts/run_benchmarks.sh
```

This generates `results/benchmark.csv` for dimensions 128, 256, 384, 512, and 768.

Change the tile size:

```bash
make clean
make BLOCK=64
./build/matmul_bench 512 5
```

## Benchmark methodology

- Deterministic input matrices ensure both kernels use identical input.
- Each kernel is warmed up before timing.
- The optimized output is checked against the baseline.
- Multiple timed samples are collected; the median is reported.
- Speedup is baseline median runtime divided by blocked median runtime.
- CSV fields include dimension, tile size, repetitions, median runtimes, speedup, and maximum absolute difference.

For controlled experiments, document CPU model, compiler version, flags, OS, and power/performance mode. Close competing workloads and repeat the experiment. Hardware-counter analysis (for example cache misses) requires a supported profiler and is not part of this portable benchmark.

## Correctness and limitations

This is a CPU software benchmark, not an FPGA/GPU implementation. It does not currently use MKL, AOCL, OpenMP, SIMD intrinsics, x86 assembly, or hardware performance counters. It demonstrates cache-aware loop organization, not a guaranteed cache-miss reduction or universal speedup.

Floating-point accumulation order may lead to small numerical differences. The program reports maximum absolute difference and fails when it exceeds a scale-aware tolerance.

## Results

No machine-independent performance claim is embedded in this repository. Run the benchmark locally and commit `results/benchmark.csv` only with the hardware/compiler configuration used to generate it.

## Resume-ready description

**Cache-Aware Matrix Multiplication | C++17**
- Implemented baseline and cache-blocked matrix multiplication using tiled traversal and contiguous row-major memory access.
- Added numerical validation and repeated timing with median-runtime and speedup reporting across configurable matrix sizes.

Only add numeric speedups to a resume after reproducing them on the machine you identify.

## Future work

- Compare additional loop orders and tile sizes.
- Support rectangular matrices and edge tiles.
- Add cachegrind/perf counters where supported.
- Compare against a trusted BLAS implementation.
- Explore SIMD, multithreading, and roofline-style analysis.
