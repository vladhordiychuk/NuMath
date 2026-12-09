# NuMath

[![NuMath CI](https://github.com/vladhordiychuk/NuMath/actions/workflows/ci.yml/badge.svg)](https://github.com/vladhordiychuk/NuMath/actions/workflows/ci.yml)
![C++](https://img.shields.io/badge/C%2B%2B-20-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-lightgrey.svg)
![SIMD](https://img.shields.io/badge/SIMD-SSE%20%7C%20AVX2%20%7C%20NEON%20(WIP)-green.svg)
![Tests](https://img.shields.io/badge/Tests-160%2F160%20Passing-success.svg)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE.txt)

**High-performance SIMD-accelerated math library for C++20**

[Documentation](https://vladhordiychuk.github.io/NuMath/) • [Installation](docs/INSTALL.md) • [Interactive Benchmarks](https://vladhordiychuk.github.io/NuMath/benchmarks.html) • [Examples](docs/EXAMPLES.md) • [Roadmap](docs/ROADMAP.md)

---

## Why NuMath?

### Fast Vector2 & Batch Processing
```cpp
// Contiguous 2D vector addition (1,024 elements, L1-resident)
// Measured in benchmarks/ (wall time for full 1,024-element batch, MSVC Release AVX2):
Batch::Add(out, a, b, 1024); // Vec2Storage Batch: ~100 ns

// High-level array loop:
for (size_t i = 0; i < 1024; ++i)
{
    outVec[i] = aVec[i] + bVec[i];
}
// NuMath Vector2 array:  ~263 ns
// GLM vec2 array:      ~4,556 ns
```

### Built-in Linear Color Workflow
```cpp
// Enforced sRGB -> Linear conversion (not in GLM)
Color ui   = Color::FromBytes(255, 128, 64);
Color tint = Color(0.8f, 0.6f, 0.4f);

// Physically correct math in linear space
Color result = ui * tint;

// Explicit conversion back to sRGB RGBA32
uint32_t out = result.ToRGBA32();
```

### Batch SoA Processing (AVX2 / SSE)
```cpp
// Process 10,000 vectors in Structure-of-Arrays layout
alignas(32) float x[10000], y[10000];
auto view = Batch::SoA::MakeView(x, y);

// AVX2 / SSE: 4–8 floats per CPU cycle
Batch::SoA::Mul(view, view, 0.99f, 10000);
```

### Rich Debugging (Visual Studio Natvis)
```text
// Visual Studio Natvis debugger view:
Vector3 pos   { x=1.5, y=2.3, z=-0.8 }
Matrix4x4     [Rows] / [Columns] / [SIMD]
Color tint    { R=0.8, G=0.6, B=0.4 }
              [8-bit]: R=204, G=153, B=102
```

---

## Performance Highlights

Measured on x86-64 (12 logical CPUs / 6C12T, 2.5 GHz base, AVX2 + FMA, MSVC Release, 1,024 elements, wall time per batch, lower is better):

| Operation (1,024 elements) | **NuMath** | **RTM** | **DirectXMath** | **GLM** | Harness Result |
| :--- | :---: | :---: | :---: | :---: | :--- |
| **SoA Add** *(8-wide AVX2 vs 4-wide baselines)* | **177 ns** | 336 ns | 343 ns | 363 ns | **~1.9x–2.0x vs harness baselines** |
| **SoA Dot** *(8-wide AVX2 vs 4-wide baselines)* | **105 ns** | 257 ns | 201 ns | 237 ns | **~1.9x–2.4x vs harness baselines** |
| **Vec2 Add** *(Batch / Array)* | **100** / 263 ns | — | 525 ns | 4,556 ns | **Batch vs scalar/array loops** |
| **Vec3 Add** *(Batch / Array)* | **158** / 260 ns | 971 ns | 4,897 ns | 1,712 ns | **SIMD batch vs array loops** |
| **Quaternion Slerp** | **9,737 ns** | 13,343 ns | 21,682 ns | 25,365 ns | **~1.4x RTM, ~2.2x DX, ~2.6x GLM** |
| **Quaternion RotateVector** | **1,736 ns** | 3,025 ns | 5,819 ns | 4,454 ns | **~1.7x RTM, ~2.6x GLM, ~3.3x DX** |
| **Quaternion Normalize** | **960 ns** | 1,972 ns | 1,696 ns | 1,908 ns | **~1.8x–2.0x vs harness baselines** |
| **Matrix4x4 Inverse** *(Batch)* | **5,684 ns** | 25,780 ns | 9,892 ns | 6,991 ns | **~1.7x DirectX, ~4.5x RTM** |
| **Matrix4x4 Mul** *(Batch)* | 3,973 ns | 3,972 ns | **3,304 ns** | 8,123 ns | DirectXMath leads (~1.2x), parity with RTM |

**[View Interactive Benchmarks](https://vladhordiychuk.github.io/NuMath/benchmarks.html)** • **[Markdown Report](docs/BENCHMARKS.md)**

> **Methodology & Scope:** Results come from Google Benchmark (`benchmarks/`, 1,599 cases) in a single-run Release capture (`benchmarks_run.json`); exact ratios vary with CPU frequency scaling and OS noise. In SoA benchmarks, NuMath executes 8-wide AVX2+FMA streams while the `GLM`, `DirectXMath`, and `RTM` harness wrappers step 4 elements per iteration. Reproduce locally with multiple repetitions:
> ```bash
> cmake -B build -DNUMATH_BUILD_BENCHMARKS=ON -DNUMATH_USE_AVX2=ON
> cmake --build build --config Release --target NuMathBenchmarks
> ./build/benchmarks/Release/NuMathBenchmarks --benchmark_repetitions=5 --benchmark_report_aggregates_only=true
> ```

---

## Quick Start (30 seconds)

```cpp
#include <NuMath/NuMath.hpp>
using namespace NuMath;

int main()
{
    // 1. Vectors (SIMD-optimized)
    Vector3 position(0.0f, 10.0f, 0.0f);
    Vector3 velocity(1.0f, 0.0f, 0.0f);
    position += velocity * 0.016f;

    // 2. Matrices (column-major, GPU-ready)
    Matrix4x4 model = Matrix4x4::CreateTranslation(Vector3(10.0f, 0.0f, 5.0f));
    Matrix4x4 view = Matrix4x4::CreateLookAt(
        Vector3(0.0f, 5.0f, 10.0f), // camera
        Vector3::Zero(),            // target
        Vector3::UnitY()            // up
    );

    // 3. Colors (enforced linear workflow)
    Color skyColor = Color::FromBytes(135, 206, 235); // sRGB 8-bit -> Linear
    Color tinted = skyColor * 0.8f;                   // Math in linear space
    uint32_t rgba = tinted.ToRGBA32();                // Linear -> sRGB RGBA32

    // 4. Batch SoA Processing
    alignas(32) float x[1000], y[1000], z[1000];
    auto positions = Batch::SoA::MakeView(x, y, z);
    Batch::SoA::Mul(positions, positions, 0.99f, 1000);
}
```

**[See Full Installation Guide](docs/INSTALL.md)**

---

## Documentation

| Document | Contents |
| :--- | :--- |
| [**Installation**](docs/INSTALL.md) | CMake `FetchContent`, local integration, compiler requirements |
| [**API Reference**](docs/API.md) | Vectors, Matrices, Quaternions, Transforms, Color, Batch SoA |
| [**Examples**](docs/EXAMPLES.md) | Game loop, particle systems, ray casting |
| [**Benchmarks**](docs/BENCHMARKS.md) | Full comparisons vs GLM, DirectXMath, and RTM |
| [**Roadmap**](docs/ROADMAP.md) | Detailed milestones (v0.1 – v0.9) |

Generate local HTML API reference with Doxygen (`0` warnings):
```bash
doxygen Doxyfile
# Open docs/doxygen/html/index.html
```

---

## NuMath vs Competitors

| Feature | NuMath | RTM | DirectXMath | GLM |
| :--- | :---: | :---: | :---: | :---: |
| **Vec2 / Vec3 Batch** | **Built-in SIMD Batch** | SIMD (Vec3/4) | Storage + Load/Store | Scalar Vec2 / Array |
| **SoA Batch API** | **AVX2 / SSE** | None | None | None |
| **Quaternion Slerp / Rotate** | **SIMD-accelerated** | SIMD-accelerated | SIMD-accelerated | Scalar / Optional SIMD |
| **Color Management** | **Linear / sRGB** | None | Packed helpers | None |
| **Debugger Visualization** | Full Natvis | Partial | Full | Full |
| **API Design** | Modern C++20 | Low-level C-like | Low-level SIMD | Template-heavy |
| **Cross-Platform** | Win / Linux (macOS WIP) | Win / Linux / macOS | Windows-first (portable) | Universal |

---

## Unique Features

### 1. Full SIMD Utilization & Compact Storage
`NuMath` separates register-aligned math types (`alignas(16) Vector3`, `Matrix4x4`) from compact storage types (`Vec3Storage` — 12 bytes, `Vec2Storage` — 8 bytes), giving maximum SIMD throughput during math and minimal memory footprint in buffers/meshes.

### 2. Enforced Linear Color Workflow
```cpp
// Type-safe linear blending
Color colorA = Color::FromSRGB(1.0f, 0.0f, 0.0f);  // Normalized sRGB [0, 1] -> Linear
Color colorB = Color::FromBytes(0, 128, 255);       // 8-bit sRGB [0, 255] -> Linear
Color blend = Color::Lerp(colorA, colorB, 0.5f);    // Guaranteed linear math
uint32_t output = blend.ToRGBA32();                 // Explicit conversion back to sRGB
```

### 3. Batch SoA Processing
```cpp
alignas(32) float x[10000], y[10000], z[10000];
auto positions = Batch::SoA::MakeView(x, y, z);
Batch::SoA::Add(positions, positions, velocities, 10000);
```

---

## Testing & Reliability

* **160 / 160 unit tests passing** (GoogleTest — vectors, matrices, quaternions, transforms, color, batch/SoA, collisions).
* **1,599 benchmark cases** comparing against GLM, DirectXMath, and RTM.
* **Doxygen strict check:** 0 undocumented public symbols, 0 warnings.
* **Cross-platform CI:** Windows (MSVC AVX2/SSE) and Linux (GCC AVX2, Clang AVX2 & Scalar).

---

## Roadmap

Full checklist and technical details: **[docs/ROADMAP.md](docs/ROADMAP.md)**.

### v0.1 — SIMD Foundation *(Completed)*
- [x] `Vector2`, `Vector3`, `Vector4` with full 128-bit SSE SIMD
- [x] `Matrix4x4` column-major transformations, transpose & inverse
- [x] `Color` & `ColorAPI` (enforced linear/sRGB workflow + 256-entry `SRGBLut`)
- [x] Visual Studio Natvis visualizers

### v0.2 — Rotations, Extended Algebra & Transforms *(Completed)*
- [x] `Quaternion` (Hamilton product, `RotateVector`, `FromAxisAngle`, `FromEuler`, `Slerp`)
- [x] `Matrix2x2` & `Matrix3x3` full SIMD implementation
- [x] `Transform` API (TRS composition, `Combine`, `Inverse`, `TransformPoint` / `TransformDirection`)

### v0.3 — Storage Tier, Batch/SoA & Tooling *(Current / Completed)*
- [x] Compact `Storage` types (`Vec2/3/4Storage`, `Mat*Storage`), AoS `Batch` & AVX2/SSE `Batch::SoA` pipelines
- [x] Unified `BatchBackendConcept` across `AVX`, `SSE`, `NEON`, `Scalar` + FMA-chained `Matrix4x4::Mul`
- [x] Decoupled `<NuMath/IO/Format.hpp>`, `Ray`, `AABB`, `IntersectRayAABB`
- [x] 160 unit tests, 1,599 benchmarks (GLM / DirectXMath / RTM), strict 0-warning Doxygen + CI & Pages

### v0.4 — Complete Game Algebra & Tests *(Next)*
- [ ] `Matrix4x4`: `CreatePerspectiveZO` (`[0, 1]`), `CreatePerspectiveReverseZ`, `CreateOrthographicZO`, `CreateTRS`, `TransformPoint` / `TransformDirection`
- [ ] `Quaternion`: `Conjugate`, `Nlerp`, `ToEuler`, `LookRotation`, `FromToRotation`, `ToAxisAngle`, `Angle`
- [ ] `Vector2/3/4` & `Transform`: `DistanceSquared`, `Reflect`, `Project`, `ProjectOnPlane`, `Clamp`, `ClampLength`, `AngleBetween`, `Transform::Lerp`
- [ ] Unit tests for `Core/Math`, `IO/Format`, and `Quaternion::Slerp` edge cases

### v0.5 — Spatial Geometry & Collisions
- [ ] Primitives: `Plane`, `Sphere`, `Capsule`, `Triangle`, `Frustum` (6-plane extraction + SIMD culling)
- [ ] Collisions: `IntersectRayPlane`, `IntersectRaySphere`, `IntersectRayTriangle` (Möller–Trumbore), `IntersectRayCapsule`, `IntersectSphereAABB`, `IntersectAABBFrustum`

### v0.6 — Extended SoA Pipelines
- [ ] `MatrixBatchSoA` & `QuaternionBatchSoA` (skeletal animation & mass transform pipelines)
- [ ] Block-load AoS-to-SoA optimization for `Vec3Storage_Batch_Dot`

### v0.7 — Deterministic Random & Procedural Noise
- [ ] `Random` (`PCG32` / `Xoshiro256**`) — `NextUInt`, `NextFloat`, `Range`, `InsideUnitSphere`
- [ ] 2D/3D `PerlinNoise` & Simplex/fBm

### v0.8 — Multiplatform & ARM64 NEON
- [ ] Full ARM64 `SimdNEON` verification & unit test pass in CI (macOS Apple Silicon / Linux ARM64)

### v0.9 — Pre-Release & API Freeze *(Target)*
- [ ] Full `NuEngine` integration & real-world profiling pass
- [ ] Final API audit, updated `API.md` / `BENCHMARKS.md`, and API freeze prior to `v1.0`

---

## Contributing & Contact

* Found a bug or have a suggestion? [Open an issue](https://github.com/vladhordiychuk/NuMath/issues)
* Contact: weyn.nuengine@gmail.com

---

## License

**MIT License**

Copyright (c) 2025-2026 Vladyslav Hordiychuk. See [LICENSE.txt](LICENSE.txt) for details.
