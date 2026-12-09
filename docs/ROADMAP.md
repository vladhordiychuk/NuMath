# NuMath Engineering Roadmap

[Home](../README.md) · [API Docs (Doxygen)](https://vladhordiychuk.github.io/NuMath/) · [Installation](INSTALL.md) · [Examples](EXAMPLES.md) · [Benchmarks](https://vladhordiychuk.github.io/NuMath/benchmarks.html)

[![NuMath CI](https://github.com/vladhordiychuk/NuMath/actions/workflows/ci.yml/badge.svg)](https://github.com/vladhordiychuk/NuMath/actions/workflows/ci.yml)
![Current](https://img.shields.io/badge/Current-v0.3.0-blue.svg)
![Target](https://img.shields.io/badge/Roadmap_Target-v0.9-orange.svg)
![Tests](https://img.shields.io/badge/Tests-160%2F160%20Passing-brightgreen.svg)

---

## Milestone Overview

| Version | Focus | Status | Key Deliverables |
| :---: | :--- | :---: | :--- |
| **v0.1** | **SIMD Foundation** | Completed | `Vector2/3/4`, `Matrix4x4`, `Color` (Linear/sRGB + `SRGBLut`), MSVC Natvis |
| **v0.2** | **Rotations & Transforms** | Completed | `Quaternion` (`Slerp`, `FromEuler`, `RotateVector`), `Matrix2x2/3x3`, `Transform` API |
| **v0.3** | **Storage, Batch/SoA & Tooling** | Completed | Compact `Storage`, AoS/SoA `Batch`, `BatchBackendConcept`, FMA `Mat4::Mul`, `IO/Format.hpp`, `Ray`/`AABB`, 160 tests, 1,599 benchmarks, CI & Doxygen Pages |
| **v0.4** | **Complete Game Algebra & Tests** | Next | Vulkan/DX12 `[0, 1]` & Reverse-Z projections, `Nlerp`, `ToEuler`, `LookRotation`, `FromToRotation`, `Reflect`, `ProjectOnPlane`, expanded unit tests |
| **v0.5** | **Spatial Geometry & Collisions** | Planned | `Plane`, `Sphere`, `Capsule`, `Triangle`, `Frustum` culling, Möller–Trumbore ray-triangle |
| **v0.6** | **Extended SoA Pipelines** | Planned | `MatrixBatchSoA`, `QuaternionBatchSoA`, `Vec3Storage_Batch_Dot` AoS-to-SoA optimization |
| **v0.7** | **Random & Procedural Noise** | Planned | `PCG32` / `Xoshiro256**`, 2D/3D `PerlinNoise` & Simplex/fBm |
| **v0.8** | **Multiplatform & ARM64 NEON** | Planned | Full `SimdNEON` CI verification on Apple Silicon / ARM64 |
| **v0.9** | **Pre-Release & API Freeze** | Target | Full `NuEngine` integration, API audit, final docs & benchmarks, API freeze before `v1.0` |

---

## v0.1 — SIMD Foundation *(Completed)*
- [x] `Vector2`, `Vector3`, `Vector4` with full 128-bit SSE SIMD
- [x] `Matrix4x4` column-major transformations, transpose & inverse
- [x] `Color` & `ColorAPI` (enforced linear/sRGB workflow + 256-entry `SRGBLut`)
- [x] Visual Studio Natvis visualizers

## v0.2 — Rotations, Extended Algebra & Transforms *(Completed)*
- [x] `Quaternion` (Hamilton product, `RotateVector`, `FromAxisAngle`, `FromEuler`, `Slerp`)
- [x] `Matrix2x2` & `Matrix3x3` full SIMD implementation
- [x] `Transform` API (TRS composition, `Combine`, `Inverse`, `TransformPoint` / `TransformDirection`)

## v0.3 — Storage Tier, Batch/SoA & Tooling *(Current / Completed)*
- [x] Compact storage types (`Vec2Storage`, `Vec3Storage`, `Vec4Storage`, `QuatStorage`, `ColorStorage`, `Mat2/3/4Storage`)
- [x] AoS `Batch` & AVX2/SSE `Batch::SoA` pipelines with 4× unrolled loops and `NU_RESTRICT`
- [x] Unified `BatchBackend` interface across `AVX`, `SSE`, `NEON`, and `Scalar` enforced via C++20 `BatchBackendConcept`
- [x] FMA-chained `Matrix4x4::Mul` & `const NuMat4& b` register passing
- [x] Decoupled `<NuMath/IO/Format.hpp>` (`ToString`, `operator<<`, `std::formatter`) and removed `std::initializer_list`
- [x] Initial Geometry (`Ray`, `AABB`, NaN-safe `IntersectRayAABB`, `IntersectAABB`)
- [x] 160 unit tests across MSVC / GCC / Clang (`AVX2`, `SSE`, `Scalar`), 1,599 benchmarks (GLM / DirectXMath / RTM), strict 0-warning Doxygen + CI & Pages

---

## v0.4 — Complete Game Algebra & Tests *(Next)*

### Matrix4x4 (Vulkan / DirectX 12 / Metal)
- [ ] `CreatePerspectiveZO(fovY, aspect, nearZ, farZ)` — depth range `[0, 1]`
- [ ] `CreatePerspectiveReverseZ` & `CreatePerspectiveInfiniteReverseZ` (`near -> 1.0`, `far -> 0.0`)
- [ ] `CreateOrthographicZO(left, right, bottom, top, nearZ, farZ)` — for Cascaded Shadow Maps
- [ ] `CreateTRS(position, rotation, scale)`
- [ ] `TransformPoint(const Vector3&)` & `TransformDirection(const Vector3&)`

### Quaternion
- [ ] `Conjugate()` exposed directly on `Quaternion`
- [ ] `Nlerp(a, b, t)` with shortest-path hemisphere check (`dot < 0`)
- [ ] `ToEuler()` (inverse of `FromEuler`, needed for editor inspectors)
- [ ] `LookRotation(forward, up)`
- [ ] `FromToRotation(fromDir, toDir)`
- [ ] `ToAxisAngle(outAxis, outAngle)` & `Angle(a, b)`

### Vector2 / Vector3 / Vector4 & Transform
- [ ] `DistanceSquared(other)`
- [ ] `Reflect(normal)`
- [ ] `Project(onto)` & `ProjectOnPlane(planeNormal)`
- [ ] `Clamp(min, max)` & `ClampLength(maxLength)`
- [ ] `AngleBetween(a, b)`
- [ ] `Transform::Lerp(a, b, t)` & `Transform::Identity()`

### Test Coverage Expansion
- [x] `TestColor.cpp` (sRGB ↔ Linear roundtrip, `FromBytes`, `Lerp`, `SRGBLut` precision)
- [ ] `TestCoreMath.cpp` (`Angle`, `Arithmetic`, `Bit`, `FloatingPoint`, `Interpolation`, `Trigonometry`)
- [ ] `TestFormat.cpp` (`ToString`, `operator<<`, `std::format` for all 11 types)
- [x] `TestMatrixBatch.cpp` (`Add`, `Sub`, `Mul`, `Transpose`, `Inverse` with non-multiple-of-4 sizes)
- [x] `Batch::SoA` unit tests (`TestVectorBatchSoA.cpp`)
- [ ] `Quaternion::Slerp` edge-case accuracy tests (`dot ≈ 1`, `dot ≈ -1`, `dot ≈ 0`)

---

## v0.5 — Spatial Geometry & Collisions

### Primitives (`include/NuMath/Geometry/Primitives/`)
- [ ] `Plane` (normal + distance, `DistanceToPoint`, `Normalize`, 3-point construction)
- [ ] `Sphere` (center + radius, `Contains`, `Encapsulate`)
- [ ] `Capsule` (segment + radius)
- [ ] `Triangle` (normal, area, barycentric coordinates)
- [ ] `Frustum` (6-plane extraction from View-Projection `[0, 1]` / Reverse-Z + SIMD culling)

### Collisions (`include/NuMath/Geometry/Collision/`)
- [x] NaN-safe `IntersectRayAABB` (robust IEEE-754 slab method for axis-aligned rays)
- [ ] `IntersectRayPlane`
- [ ] `IntersectRaySphere`
- [ ] `IntersectRayTriangle` (Möller–Trumbore)
- [ ] `IntersectRayCapsule`
- [ ] `IntersectSphereAABB`, `IntersectSphereSphere`, `IntersectAABBFrustum`
- [ ] Edge-case unit tests in `tests/Geometry/TestCollision.cpp`

---

## v0.6 — Extended SoA Pipelines
- [ ] `Batch/Matrix/MatrixBatchSoA.hpp` (mass matrix multiplication / inversion for skinning & instancing)
- [ ] `Batch/Quaternion/QuaternionBatchSoA.hpp` (mass `Nlerp`/`Slerp` & `RotateVector` for skeletal blending)
- [ ] Block-load AoS-to-SoA optimization for `Vec3Storage_Batch_Dot`

---

## v0.7 — Deterministic Random & Procedural Noise
- [ ] `Random/Random.hpp` — `PCG32` / `Xoshiro256**` (`NextUInt`, `NextFloat`, `Range`, `InsideUnitSphere`, `OnUnitSphere`)
- [ ] `Random/PerlinNoise.hpp` — 2D/3D Perlin & Simplex noise + fBm

---

## v0.8 — Multiplatform & ARM64 NEON
- [ ] Full ARM64 `SimdNEON.hpp` unit test verification in CI (macOS Apple Silicon / Linux ARM64)

---

## v0.9 — Pre-Release & API Freeze *(Target)*
- [ ] Full `NuEngine` integration & real-world profiling pass
- [ ] Final API audit, updated `docs/API.md` & `docs/BENCHMARKS.md`, and API freeze prior to `v1.0`

---

[Home](../README.md) · [API Docs](https://vladhordiychuk.github.io/NuMath/) · [Installation](INSTALL.md) · [Examples](EXAMPLES.md) · [Benchmarks](https://vladhordiychuk.github.io/NuMath/benchmarks.html)
