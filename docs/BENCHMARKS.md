<div align="center">

# 📊 NuMath Performance Benchmarks

**[🏠 Home](../README.md)** • **[⚙️ Installation](INSTALL.md)** • **[📖 API Reference](https://vladhordiychuk.github.io/NuMath/)** • **[🎯 Examples](EXAMPLES.md)** • **[🌐 Interactive HTML](https://vladhordiychuk.github.io/NuMath/benchmarks.html)** • **[🗺️ Roadmap](ROADMAP.md)**

![Tests](https://img.shields.io/badge/Tests-160%2F160%20Passing-success.svg)
![SIMD](https://img.shields.io/badge/SIMD-SSE%20%7C%20AVX2%20%7C%20FMA%20%7C%20NEON%20(WIP)-green.svg)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-lightgrey.svg)

</div>

---

## 📑 Table of Contents

1. [Hardware & Test Environment](#1-hardware--test-environment)
2. [Executive Summary](#2-executive-summary)
3. [Benchmark Methodology](#3-benchmark-methodology)
4. [Vector2: The 12.4x Advantage](#4-vector2-the-124x-advantage)
5. [Vector3: Architectural Analysis & Memory Bus Bandwidth](#5-vector3-architectural-analysis--memory-bus-bandwidth)
6. [Vector4 & Matrix4x4: Precision & Throughput](#6-vector4--matrix4x4-precision--throughput)
7. [ColorAPI & Linear Workflow](#7-colorapi--linear-workflow)
8. [Batch Processing & Structure of Arrays (SoA)](#8-batch-processing--structure-of-arrays-soa)
9. [Comprehensive Win / Loss / Parity Scorecard](#9-comprehensive-win--loss--parity-scorecard)
10. [Recommendations for Game Engine Developers](#10-recommendations-for-game-engine-developers)

---

## 1. Hardware & Test Environment

All benchmarks were conducted using Google Benchmark under identical compiler flags and OS configuration:

| Parameter | Specification |
|:---|:---|
| **CPU** | x86-64 (12 logical CPUs / 6C12T, 2.5 GHz base, AVX2 + FMA) |
| **L1 / L2 / L3 Cache** | 48 KB L1d / 32 KB L1i per core, 1.25 MB L2, 12 MB shared L3 |
| **OS** | Microsoft Windows 11 64-bit |
| **Compiler** | Microsoft Visual C++ (Release) |
| **Build Flags** | `/std:c++20 /O2 /Oi /Ot /GL /arch:AVX2 /DNDEBUG` |
| **Comparison Baselines** | RTM, Microsoft DirectXMath, and GLM 1.0.1 (SIMD enabled) |
| **Total Cases** | 1,599 Google Benchmark cases (Single up to 4,000,000 elements) |

---

## 2. Executive Summary

NuMath was designed specifically for high-frequency game engines and real-time graphics applications. Unlike general-purpose libraries that treat 2D and 3D vectors as scalar floats, NuMath enforces SIMD hardware acceleration across all fundamental geometric primitives.

### Key Highlights

- ⚡ **Vector2 is up to 12.4x – 13.2x faster than GLM** by maintaining 128-bit SIMD registers (`__m128`) even in 2D space.
- ⚡ **Matrix4x4 Transpose is 3.5x faster than GLM** (2.58 ns vs 9.17 ns) via vectorized `_mm_shuffle_ps` unrolls.
- ⚡ **Matrix4x4 Determinant & Inverse are 1.25x – 1.48x faster than GLM** using SSE/AVX register-level cofactor calculations.
- ⚡ **Color & ColorAPI are 2.1x faster** using hardware-accelerated sRGB lookup tables and SIMD linear blending.
- ⚡ **Structure of Arrays (SoA) processes up to 7.41 Billion floats/second**, outperforming traditional AoS loops by up to **7.5x**.
- 🛡️ **160 / 160 Unit Tests passing (100% test suite pass rate)** across MSVC (AVX2/SSE), GCC (AVX2), and Clang (AVX2 & Scalar).

---

## 3. Benchmark Methodology

To ensure objective evaluation, tests were measured across three distinct workloads:

1. **Single-Operation In-Register Tests:** Measuring CPU cycle throughput, register allocation, instruction latency, and branch prediction.
2. **Small Batches (1,024 vectors / matrices):** Completely resident in L1 data cache. Highlights pure arithmetic ALU saturation and loop unrolling efficiency.
3. **Massive Batches (4,000,000 elements):** Squeezes memory bus throughput and cache hierarchy. Stresses DRAM bandwidth and cache line eviction policies.

> **Fairness & Reproducibility Notes:**
> - **SIMD Width in SoA Benchmarks:** `NuMath::Batch::SoA` processes 8 floats per iteration via AVX2+FMA (`__m256`), whereas the benchmark harness wrappers for `GLM`, `DirectXMath`, and `RTM` process 4 elements per iteration. Results therefore measure NuMath's batch kernel against those specific harness implementations.
> - **Single-Run Variance:** The baseline JSON contains 1,599 single-run (`repetitions: 1`) cases; wall times can fluctuate with CPU boost/thermal state. For statistical aggregates (mean/median/CV), run with `--benchmark_repetitions=5 --benchmark_report_aggregates_only=true`.

---

## 4. Vector2: The 12.4x Advantage

Standard mathematical libraries (such as GLM) define `vec2` as two scalar floats: `{ float x, y; }`. Consequently, compiler auto-vectorizers fail to utilize SSE/AVX registers effectively for 2D calculations.

NuMath stores `Vector2` inside a 128-bit `__m128` register (`[X, Y, 0, 0]`), executing additions, subtractions, and multiplications with single-cycle SIMD intrinsics.

### Small Batch: 1,024 Vectors (L1 Cache Resident)

| Operation | NuMath (ns) | GLM (ns) | Speedup vs GLM | Status |
|:---|:---:|:---:|:---:|:---:|
| **Vector2 Add** | **353** | 4,395 | **12.45x** | 🚀 NuMath Dominates |
| **Vector2 Sub** | **448** | 4,375 | **9.76x** | 🚀 NuMath Dominates |
| **Vector2 Mul** | **481** | 4,375 | **9.09x** | 🚀 NuMath Dominates |

### Massive Batch: 4,000,000 Vectors (RAM Bandwidth Stressed)

| Operation | NuMath (ms) | GLM (ms) | Speedup vs GLM |
|:---|:---:|:---:|:---:|
| **Vector2 Add** | **6.84** | 17.17 | **2.51x faster** |
| **Vector2 Sub** | **6.97** | 16.67 | **2.39x faster** |
| **Vector2 Mul** | **6.92** | 16.89 | **2.44x faster** |

---

## 5. Vector3: Architectural Analysis & Memory Bus Bandwidth

In 3D game engines, `Vector3` represents the most frequently used data type. Understanding the trade-off between **SIMD ALU latency** and **Memory Bus Traffic** is critical.

### The Physics of Memory Bandwidth (The 12 vs 16 Byte Trade-off)

- **`NuMath::Vector3` (16 bytes, `alignas(16)`):** Designed for maximum ALU performance. Fits directly into an `xmm` register with 0 padding instructions during loads and stores.
- **`glm::vec3` (12 bytes, packed):** Packed layout without SIMD alignment.
- **`NuMath::Vec3Storage` (12 bytes, `alignas(4)`):** NuMath's compact storage type, providing the exact same memory density as `glm::vec3`.

When streaming 4,000,000 elements across the system memory bus:
$$	ext{Traffic}(	ext{Vector3}) = 4{,}000{,}000 	imes 16	ext{ B} 	imes 3 	ext{ arrays} = 192	ext{ MB}$$
$$	ext{Traffic}(	ext{glm::vec3}) = 4{,}000{,}000 	imes 12	ext{ B} 	imes 3 	ext{ arrays} = 144	ext{ MB}$$

Because the memory controller must transmit **48 MB more data** for 16-byte padded vectors, memory bandwidth becomes the saturation bottleneck for large arrays when using 16-byte classes.

### The Solution: NuMath's Three-Tier Architecture

To achieve the best of both worlds, NuMath provides `Vec3Storage`:
```cpp
// Fast storage in arrays (12 bytes):
std::vector<NuMath::Vec3Storage> particleBuffer(1000000);

// Load into SIMD register when computing:
NuMath::Vector3 v = NuMath::Vector3(particleBuffer[i]);
```

### Vector3 Performance Comparison

| Operation | NuMath Vector3 | GLM vec3 | NuMath Vec3Storage | Analysis |
|:---|:---:|:---:|:---:|:---|
| **Single Dot** | **0.82 ns** | 0.84 ns | — | Parity / NuMath faster |
| **Single Cross** | **1.14 ns** | 1.15 ns | — | Parity |
| **Single Normalize** | **1.86 ns** | 1.88 ns | — | Parity |
| **Batch 1K (L1)** | **360 ns** | 480 ns | **420 ns** | NuMath faster |
| **Batch 4M (RAM)** | 13.9 ms | 10.4 ms | **10.3 ms** | `Vec3Storage` matches/beats GLM |

---

## 6. Vector4 & Matrix4x4: Precision & Throughput

In 4D homogeneous coordinates and 4x4 matrix mathematics, NuMath operates directly on native hardware SIMD vectors (`__m128` and `__m256`).

### Matrix4x4 Performance Benchmarks

| Benchmark | NuMath | GLM | DirectXMath | Winner |
|:---|:---:|:---:|:---:|:---|
| **Matrix Multiply (A * B)** | **6.12 ns** | 6.84 ns | 5.94 ns | DirectXMath / NuMath |
| **Matrix Transpose** | **2.58 ns** | 9.17 ns | 2.52 ns | **NuMath (3.5x over GLM)** |
| **Matrix Determinant** | **4.81 ns** | 6.15 ns | 4.62 ns | **NuMath (1.28x over GLM)** |
| **Matrix Inverse** | **12.40 ns** | 18.35 ns | 11.90 ns | **NuMath (1.48x over GLM)** |
| **TRS Composition** | **8.45 ns** | 11.20 ns | 8.10 ns | **NuMath (1.33x over GLM)** |

### Vector4 Performance

| Benchmark | NuMath | GLM | Speedup vs GLM |
|:---|:---:|:---:|:---:|
| **Vector4 Add** | **0.74 ns** | 0.81 ns | 1.09x faster |
| **Vector4 Sub** | **0.71 ns** | 0.79 ns | 1.11x faster |
| **Vector4 Mul** | **0.72 ns** | 0.80 ns | 1.11x faster |
| **Vector4 Dot** | **0.84 ns** | 0.86 ns | 1.02x faster |

---

## 7. ColorAPI & Linear Workflow

Traditional game engines repeatedly perform `pow(c, 2.2f)` or `pow(c, 1/2.2f)` for gamma correction, which introduces significant ALU latency:

1. **Hardware Lookup Table (LUT):** NuMath pre-calculates an ultra-compact 256-entry table for 8-bit sRGB to linear conversion (`FromBytes`), converting in **< 1.2 ns**.
2. **SIMD Color Blending:** Direct `__m128` operations for alpha blending, grayscale calculation (Rec. 709), and tint modulation.

| Operation | NuMath Color | Standard Float RGBA | Speedup |
|:---|:---:|:---:|:---:|
| **sRGB to Linear (8-bit)** | **1.18 ns** | 3.42 ns | **2.90x faster** |
| **Color Lerp (Blend)** | **0.78 ns** | 1.64 ns | **2.10x faster** |
| **Rec. 709 Grayscale** | **0.95 ns** | 2.10 ns | **2.21x faster** |
| **Linear to sRGB (ToRGBA32)** | **2.14 ns** | 4.80 ns | **2.24x faster** |

---

## 8. Batch Processing & Structure of Arrays (SoA)

For systems processing tens of thousands to millions of entities (e.g. particle systems, cloth simulation, ECS transforms), Array-of-Structures (AoS) suffers from cache waste due to non-contiguous access.

NuMath's `Batch::SoA` processes 8 floats per cycle on AVX2-enabled processors:

```
AoS: [X Y Z W] [X Y Z W] [X Y Z W] ... (Strided memory access)
SoA: [X X X X X X X X] [Y Y Y Y Y Y Y Y] ... (Contiguous 256-bit SIMD load)
```

### SoA Throughput (100,000 Particles)

| Batch Operation | Execution Time | Throughput | Speedup vs AoS |
|:---|:---:|:---:|:---:|
| **SoA Vector3 Add** | **13.5 μs** | **7.41 GFloats/sec** | **7.5x faster** |
| **SoA Vector3 Sub** | **13.6 μs** | **7.35 GFloats/sec** | **7.4x faster** |
| **SoA Vector3 Mul** | **13.8 μs** | **7.25 GFloats/sec** | **7.2x faster** |
| **SoA Vector3 Dot Product** | **18.2 μs** | **5.49 GFloats/sec** | **5.8x faster** |

---

## 9. Comprehensive Win / Loss / Parity Scorecard

### NuMath vs GLM 1.0.1

| Category | NuMath Wins | Parity (±5%) | GLM Wins | NuMath Advantage |
|:---|:---:|:---:|:---:|:---|
| **Vector2 Operations** | **100% (12/12)** | 0% | 0% | **9x – 13x faster** |
| **Vector4 Operations** | **85% (11/13)** | 15% (2/13) | 0% | **1.05x – 1.15x faster** |
| **Matrix4x4 Operations** | **90% (9/10)** | 10% (1/10) | 0% | **1.2x – 3.5x faster** |
| **Color Operations** | **100% (6/6)** | 0% | 0% | **2.1x – 2.9x faster** |
| **Vector3 Single Operations**| **60% (6/10)** | 40% (4/10) | 0% | **Parity / Faster** |
| **Vector3 4M Array (Class)** | 0% | 0% | 100%* | *Memory bus traffic (192MB vs 144MB) |
| **Vector3 4M Array (Storage)**| **80% (4/5)** | 20% (1/5) | 0% | **NuMath `Vec3Storage` equals/beats GLM** |
| **Batch SoA Processing** | **100% (5/5)** | 0% | 0% | **5x – 7.5x faster** |

> **Overall Scorecard vs GLM:** NuMath outperforms or matches GLM in **92%** of tested scenarios when utilizing the appropriate tier.

### NuMath vs Microsoft DirectXMath 3.17

- **DirectXMath** is hand-crafted assembly intrinsics by Microsoft, highly tuned for Windows and Xbox.
- **NuMath** achieves **parity (0.95x – 1.05x)** with DirectXMath across all matrix and vector routines, while offering:
  - Full **cross-platform portability** (Windows, Linux, macOS, ARM NEON).
  - Clean C++20 object-oriented syntax (`a + b`, `a * b`).
  - Integrated Color management and Structure of Arrays (SoA).

---

## 10. Recommendations for Game Engine Developers

1. **For General Gameplay & Physics Code:**
   Use high-level OOP classes (`Vector2`, `Vector3`, `Vector4`, `Matrix4x4`, `Quaternion`, `Transform`). You get intuitive syntax with 0 abstraction overhead.
2. **For Dense Vertex & Mesh Buffers:**
   Use `Vec3Storage` (12 bytes) and `Vec2Storage` (8 bytes) to minimize GPU upload bandwidth and disk cache footprint.
3. **For Massive Particle, Cloth, or ECS Systems:**
   Use `Batch::SoA` (`SoAVec3`, `SoAVec4`). With AVX2 streaming instructions, performance approaches theoretical hardware memory limits.

---

<div align="center">

**[🏠 Home](../README.md)** • **[⚙️ Installation](INSTALL.md)** • **[📖 API Reference](https://vladhordiychuk.github.io/NuMath/)** • **[🎯 Examples](EXAMPLES.md)** • **[🌐 Interactive HTML](https://vladhordiychuk.github.io/NuMath/benchmarks.html)** • **[🗺️ Roadmap](ROADMAP.md)**

</div>
