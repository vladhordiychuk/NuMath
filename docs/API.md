<div align="center">

# 📖 NuMath API Reference

**[🏠 Home](../README.md)** • **[⚙️ Installation](INSTALL.md)** • **[🎯 Examples](EXAMPLES.md)** • **[📊 Benchmarks](https://vladhordiychuk.github.io/NuMath/benchmarks.html)** • **[🗺️ Roadmap](ROADMAP.md)**

</div>

---

## 📑 Table of Contents

1. [Vector Types](#1-vector-types)
   - [Vector2](#vector2)
   - [Vector3](#vector3)
   - [Vector4](#vector4)
   - [Compact Storage Types](#compact-storage-types)
2. [Rotations & Transformations](#2-rotations--transformations)
   - [Quaternion](#quaternion)
   - [Transform](#transform)
3. [Matrix Types](#3-matrix-types)
   - [Matrix2x2](#matrix2x2)
   - [Matrix3x3](#matrix3x3)
   - [Matrix4x4](#matrix4x4)
4. [Color Management & ColorAPI](#4-color-management--colorapi)
   - [Color Class](#color-class)
   - [ColorAPI (Direct SIMD)](#colorapi-direct-simd)
   - [Linear Workflow](#linear-workflow)
5. [Batch Processing](#5-batch-processing)
   - [Structure of Arrays (SoA)](#structure-of-arrays-soa)
   - [Array of Structures Batch (AoS)](#array-of-structures-batch-aos)
6. [Architecture & Memory Layout](#6-architecture--memory-layout)
   - [Three-Tier Architecture](#three-tier-architecture)
   - [SIMD Intrinsics & Feature Flags](#simd-intrinsics--feature-flags)
   - [Memory Alignment](#memory-alignment)

---

## 1. Vector Types

### Vector2

**2D vector with full SIMD acceleration (`alignas(16)`)**

#### Construction

```cpp
#include <NuMath/Algebra/Vector/Vector2.hpp>

// Default constructor (zero vector)
Vector2 v1;  // (0, 0)

// Component constructor
Vector2 v2(1.5f, 2.5f);

// Uniform constructor
Vector2 v3(5.0f, 5.0f);  // (5, 5)

// Copy / Move
Vector2 v4 = v2;
Vector2 v5 = std::move(v2);

// From initializer list
Vector2 v6 = {3.0f, 4.0f};
```

#### Static Constructors

```cpp
Vector2::Zero();      // (0, 0)
Vector2::One();       // (1, 1)
Vector2::UnitX();     // (1, 0)
Vector2::UnitY();     // (0, 1)
```

#### Arithmetic Operations

```cpp
Vector2 a(1, 2);
Vector2 b(3, 4);

// Addition & Subtraction
Vector2 sum = a + b;          // (4, 6)
Vector2 diff = a - b;         // (-2, -2)
a += b;
a -= b;

// Multiplication & Division (component-wise)
Vector2 prod = a * b;         // (3, 8)
Vector2 quot = a / b;
a *= b;
a /= b;

// Scalar operations
Vector2 scaled = a * 2.0f;    // (2, 4)
Vector2 divided = a / 2.0f;   // (0.5, 1)
a *= 0.5f;
a /= 2.0f;

// Negation
Vector2 neg = -a;             // (-1, -2)
```

#### Mathematical Operations

```cpp
Vector2 a(3, 4);
Vector2 b(1, 0);

// Dot product
float dot = a.Dot(b);         // 3.0f

// Length operations
float len = a.Length();       // 5.0f
float lenSq = a.LengthSq();   // 25.0f

// Normalization
Vector2 norm = a.Normalize(); // (0.6f, 0.8f)
a.NormalizeInPlace();

// Distance
float dist = a.Distance(b);
float distSq = a.DistanceSq(b);

// Component-wise Min, Max, Abs, Clamp
Vector2 minVec = Vector2::Min(a, b);
Vector2 maxVec = Vector2::Max(a, b);
Vector2 absVec = a.Abs();

// Linear interpolation
Vector2 lerpVec = Vector2::Lerp(a, b, 0.5f);
```

#### Comparison & Access

```cpp
Vector2 a(1.0f, 2.0f);
Vector2 b(1.0f, 2.0f);
Vector2 c(1.00001f, 2.00001f);

bool exact = (a == b);                // true
bool notEqual = (a != c);             // true
bool near = a.NearEqual(c, 0.001f);   // true

// Component access
float x = a.X();
float y = a.Y();
float directX = a[0];

// Raw pointer to 16-byte aligned SIMD data
const float* data = a.Data();
```

#### Swizzling

```cpp
Vector2 v(1, 2);
Vector2 xx = v.XX();          // (1, 1)
Vector2 yy = v.YY();          // (2, 2)
Vector2 yx = v.YX();          // (2, 1)
```

---

### Vector3

**3D vector with SIMD acceleration (`alignas(16)`)**

#### Additional Operations (vs Vector2)

```cpp
#include <NuMath/Algebra/Vector/Vector3.hpp>

Vector3 a(1, 2, 3);
Vector3 b(4, 5, 6);

// Cross product
Vector3 cross = a.Cross(b);   // (-3, 6, -3)

// Component access
float z = a.Z();
float directZ = a[2];

// Static unit vectors
Vector3::Zero();              // (0, 0, 0)
Vector3::One();               // (1, 1, 1)
Vector3::UnitX();             // (1, 0, 0)
Vector3::UnitY();             // (0, 1, 0)
Vector3::UnitZ();             // (0, 0, 1)
```

#### Swizzling

```cpp
Vector3 v(1, 2, 3);
Vector2 xy = v.XY();          // (1, 2)
Vector2 xz = v.XZ();          // (1, 3)
Vector3 zyx = v.ZYX();        // (3, 2, 1)
```

---

### Vector4

**4D vector / homogeneous coordinates (`alignas(16)`)**

```cpp
#include <NuMath/Algebra/Vector/Vector4.hpp>

Vector4 v(1, 2, 3, 1);

// Component access
float w = v.W();
float directW = v[3];

// Conversion
Vector3 v3 = v.XYZ();         // Truncate to 3D vector

// Static constructor
Vector4::UnitW();             // (0, 0, 0, 1)
```

---

### Compact Storage Types

For dense vertex buffers, particle meshes, and disk serialization where 16-byte alignment overhead would waste memory bus bandwidth:

```cpp
#include <NuMath/Core/StorageTypes.hpp>

// 1. Compact 12-byte struct (alignas(4)) - exactly matches glm::vec3 memory footprint
NuMath::Vec3Storage compactPos = { 10.0f, 20.0f, 30.0f };
static_assert(sizeof(NuMath::Vec3Storage) == 12);

// 2. Compact 8-byte struct (alignas(4))
NuMath::Vec2Storage compactUV = { 0.5f, 1.0f };
static_assert(sizeof(NuMath::Vec2Storage) == 8);

// 3. 16-byte aligned struct (alignas(16))
NuMath::Vec4Storage compactColor = { 1.0f, 0.0f, 0.0f, 1.0f };
static_assert(sizeof(NuMath::Vec4Storage) == 16);

// Seamless zero-cost load into SIMD classes:
Vector3 simdV = Vector3(compactPos);
Vec3Storage savedBack = simdV.ToStorage();
```

---

## 2. Rotations & Transformations

### Quaternion

**SIMD-accelerated 4D Hamiltonian quaternion for 3D rotation without gimbal lock**

```cpp
#include <NuMath/Algebra/Quaternion/Quaternion.hpp>

// Identity quaternion (0, 0, 0, 1)
Quaternion q = Quaternion::Identity();

// Construct from Axis and Angle (radians)
Vector3 axis = Vector3::UnitY();
float angle = 1.5707963f; // 90 degrees
Quaternion qRot = Quaternion::FromAxisAngle(axis, angle);

// Construct from Euler angles (pitch, yaw, roll)
Quaternion qEuler = Quaternion::FromEuler(0.0f, 1.5707963f, 0.0f);

// Rotate a 3D vector directly
Vector3 originalVec(1.0f, 0.0f, 0.0f);
Vector3 rotatedVec = qRot.RotateVector(originalVec);

// Concatenate rotations: qCombined = q2 * q1
Quaternion qCombined = qRot * qEuler;

// Spherical Linear Interpolation (Slerp)
Quaternion interpolated = Quaternion::Slerp(q, qRot, 0.5f);

// Inverse & Normalization
Quaternion inv = qRot.Inverse();
Quaternion norm = qRot.Normalize();
```

---

### Transform

**Unified 3D object transform (Position, Rotation, Scale)**

```cpp
#include <NuMath/Algebra/Transform/Transform.hpp>

// Identity transform
Transform t;

// Explicit TRS constructor
Transform tCustom(
    Vector3(10.0f, 0.0f, 5.0f),                    // Position
    Quaternion::FromAxisAngle(Vector3::UnitY(), 0.5f), // Rotation
    Vector3(2.0f, 2.0f, 2.0f)                      // Scale
);

// Access components
t.SetPosition(Vector3(0.0f, 5.0f, 10.0f));
t.SetRotation(Quaternion::Identity());
t.SetScale(Vector3::One());

Vector3 pos = t.GetPosition();
Quaternion rot = t.GetRotation();
Vector3 scl = t.GetScale();

// Transform points and directions
Vector3 worldPt = t.TransformPoint(Vector3(1.0f, 0.0f, 0.0f));
Vector3 worldDir = t.TransformDirection(Vector3::UnitZ());

// Direction vectors in world space
Vector3 forward = t.GetForward();
Vector3 up = t.GetUp();
Vector3 right = t.GetRight();

// Hierarchical composition (parent * child)
Transform parent;
Transform child;
Transform combined = parent.Combine(child); // or parent * child

// Convert to 4x4 matrix for GPU shaders
Matrix4x4 modelMatrix = t.GetMatrix();
Matrix4x4 invMatrix = t.GetInverseMatrix();
```

---

## 3. Matrix Types

### Matrix2x2

**2x2 matrix for 2D graphics, shear, and rotations**

```cpp
#include <NuMath/Algebra/Matrix/Matrix2x2.hpp>

Matrix2x2 identity; // Default constructor initializes to identity
Matrix2x2 rot2D = Matrix2x2::CreateRotation(0.785f); // 45°
Matrix2x2 scale2D = Matrix2x2::CreateScale(Vector2(2.0f, 2.0f));

float det = rot2D.Determinant();
Matrix2x2 inv = rot2D.Inverse();
Matrix2x2 trans = rot2D.Transpose();
```

---

### Matrix3x3

**3x3 matrix for normal matrices and 2D affine transformations**

```cpp
#include <NuMath/Algebra/Matrix/Matrix3x3.hpp>

Matrix3x3 m3; // Default constructor initializes to identity
Matrix3x3 rot3D = Matrix3x3::CreateRotation(Quaternion::Identity());
Matrix3x3 scale3D = Matrix3x3::CreateScale(Vector3(2.0f, 2.0f, 2.0f));

float det = m3.Determinant();
Matrix3x3 inv = m3.Inverse();
```

---

### Matrix4x4

**4x4 transformation matrix (Column-Major storage, Row-Major API)**

#### Construction & Transformations

```cpp
#include <NuMath/Algebra/Matrix/Matrix4x4.hpp>

// Default constructor initializes to identity matrix
Matrix4x4 identity;

// Row-Major constructor (4 rows)
Matrix4x4 m(
    1, 0, 0, 10,  // Row 0
    0, 1, 0, 0,   // Row 1
    0, 0, 1, 0,   // Row 2
    0, 0, 0, 1    // Row 3
);

// Translation, Rotation (from Quaternion), Scale
Matrix4x4 T = Matrix4x4::CreateTranslation(Vector3(10, 5, 0));
Matrix4x4 R = Matrix4x4::CreateRotation(Quaternion::FromEuler(0.0f, 1.57f, 0.0f));
Matrix4x4 S = Matrix4x4::CreateScale(Vector3(2, 2, 2));

// Combined TRS
Matrix4x4 model = T * R * S;
```

#### Camera & Projections

```cpp
// Look-At View Matrix
Vector3 eye(0, 5, 10);
Vector3 target(0, 0, 0);
Vector3 up = Vector3::UnitY();
Matrix4x4 view = Matrix4x4::CreateLookAt(eye, target, up);

// Perspective Projection (FOV in radians, aspect, near, far)
Matrix4x4 proj = Matrix4x4::CreatePerspective(1.57f, 16.0f / 9.0f, 0.1f, 1000.0f);

// Orthographic Projection
Matrix4x4 ortho = Matrix4x4::CreateOrthographic(-10.0f, 10.0f, -10.0f, 10.0f, 0.1f, 100.0f);
```

#### Matrix Algebra & GPU Upload

```cpp
Matrix4x4 A, B;
Matrix4x4 C = A * B;
Vector4 transformedVec = A * Vector4(1, 2, 3, 1);

Matrix4x4 trans = A.Transpose();
Matrix4x4 inv = A.Inverse();
float det = A.Determinant();

// Direct GPU upload (Internal storage is column-major, ready for OpenGL / Vulkan / DirectX)
const float* data = model.Data();
// glUniformMatrix4fv(location, 1, GL_FALSE, data);
```

---

## 4. Color Management & ColorAPI

### Color Class

**Physically correct linear RGB color class with sRGB boundary conversions**

```cpp
#include <NuMath/Algebra/Color/Color.hpp>

// Linear space construction
Color linear(1.0f, 0.5f, 0.2f, 1.0f);

// From sRGB color inputs (textures, UI, color pickers)
Color fromWeb = Color::FromBytes(255, 128, 64, 255);       // Uses hardware-optimized LUT
Color fromFloat = Color::FromSRGB(1.0f, 0.5f, 0.25f);
Color fromHex = Color::FromRGBA32(0xFF4080FF);

// Linear operations (physically correct lighting)
Color lit = fromWeb * 1.5f;
Color blended = Color::Lerp(fromWeb, Colors::Linear::White, 0.5f);
Color grayscale = lit.ToGrayscale();  // Rec. 709 luminance
Color saturated = lit.Saturate();     // Clamped to [0, 1]

// Back to sRGB for rendering / presentation
uint32_t packedRGBA = blended.ToRGBA32();
Vector4 shaderParam = blended.ToVector4();
```

---

### ColorAPI (Direct SIMD)

For high-throughput rendering systems that bypass class overhead and work directly with `__m128`:

```cpp
#include <NuMath/Algebra/Color/ColorAPI.hpp>

using namespace NuMath;

ColorAPI::NuColor c1 = ColorAPI::FromBytes(255, 100, 50);
ColorAPI::NuColor c2 = ColorAPI::Colors::White();

ColorAPI::NuColor blended = ColorAPI::Lerp(c1, c2, 0.5f);
ColorAPI::NuColor gray = ColorAPI::ToGrayscale(blended);
uint32_t packed = ColorAPI::ToRGBA32(gray);
```

---

### Linear Workflow

```
[ sRGB Texture / UI (0..255) ]
           │
           ▼  (Color::FromBytes / FromSRGB)
[ Linear Radiometric Space ] ───► Addition, Lighting, Shading, Blending
           │
           ▼  (Color::ToRGBA32)
[ Framebuffer Display (sRGB) ]
```

---

## 5. Batch Processing

### Structure of Arrays (SoA)

**Processes 8 floats per cycle using AVX2 (throughput up to 7.41 G/s)**

```cpp
#include <NuMath/Batch/Vector/VectorBatchSoA.hpp>

// Allocate aligned component arrays
alignas(32) float pos_x[10000], pos_y[10000], pos_z[10000];
alignas(32) float vel_x[10000], vel_y[10000], vel_z[10000];
alignas(32) float out_x[10000], out_y[10000], out_z[10000];

// Zero-overhead stream views
auto positions  = NuMath::Batch::SoA::MakeView(pos_x, pos_y, pos_z);
auto velocities = NuMath::Batch::SoA::MakeView(vel_x, vel_y, vel_z);
auto results    = NuMath::Batch::SoA::MakeView(out_x, out_y, out_z);

size_t count = 10000;

// Batch Add: results = positions + velocities
NuMath::Batch::SoA::Add(results, positions, velocities, count);

// Batch Sub: results = positions - velocities
NuMath::Batch::SoA::Sub(results, positions, velocities, count);

// Batch Mul (view or scalar): results = positions * velocities / damping
NuMath::Batch::SoA::Mul(results, positions, velocities, count);
NuMath::Batch::SoA::Mul(velocities, velocities, 0.99f, count);

// Batch Dot Product: scalar output stream
alignas(32) float dotProducts[10000];
NuMath::Batch::SoA::Dot(dotProducts, positions, velocities, count);
```

---

### Array of Structures Batch (AoS)

For bulk operations on contiguous arrays of `Vec4Storage`:

```cpp
#include <NuMath/Batch/Vector/VectorBatch.hpp>

std::vector<NuMath::Vec4Storage> a(10000);
std::vector<NuMath::Vec4Storage> b(10000);
std::vector<NuMath::Vec4Storage> r(10000);

NuMath::Batch::Add(r.data(), a.data(), b.data(), 10000);
NuMath::Batch::Sub(r.data(), a.data(), b.data(), 10000);
NuMath::Batch::Mul(r.data(), a.data(), b.data(), 10000);
NuMath::Batch::Div(r.data(), a.data(), b.data(), 10000);

std::vector<float> dots(10000);
NuMath::Batch::Dot(dots.data(), a.data(), b.data(), 10000);
```

---

## 6. Architecture & Memory Layout

### Three-Tier Architecture

| Tier | Namespace / Types | Purpose | Key Advantage |
|:---|:---|:---|:---|
| **Tier 1: OOP Classes** | `Vector2/3/4`, `Matrix4x4`, `Quaternion`, `Color`, `Transform` | High-level ergonomics, operator overloading | Zero-abstraction cost, auto-vectorized |
| **Tier 2: Direct SIMD API** | `VectorAPI`, `MatrixAPI`, `QuaternionAPI`, `ColorAPI` | Engine backends, compute kernels | Works directly on native SIMD registers |
| **Tier 3: Storage & Batch** | `Vec2/3/4Storage`, `SoAVec2/3/4`, `Batch::SoA` | Mass data throughput, ECS, vertex buffers | Minimal memory traffic (12-byte Vec3), 7.41 G/s |

---

### SIMD Intrinsics & Feature Flags

NuMath detects hardware instruction sets at compile time:

```cpp
#include <NuMath/Core/Common.hpp>

#if NU_HAS_AVX2
    // 256-bit AVX2 active (8 floats/instruction)
#elif NU_HAS_SSE41
    // 128-bit SSE4.1 active (4 floats/instruction)
#elif defined(NU_USE_NEON)
    // 128-bit ARM NEON active
#else
    // Baseline scalar mode
#endif
```

---

### Memory Alignment

- **Vector Classes (`Vector2`, `Vector3`, `Vector4`, `Quaternion`):** `alignas(16)`. Always fits in an `xmm` register.
- **Storage Types (`Vec3Storage`, `Vec2Storage`):** `alignas(4)`. Compact contiguous memory layout (12 and 8 bytes).
- **SoA Arrays (`Batch::SoA`):** `alignas(32)` recommended for unaligned-penalty-free 256-bit AVX2 streaming.

---

## 📚 Next Steps

- **[⚙️ Installation Guide](INSTALL.md)** - Set up NuMath in CMake or Visual Studio
- **[🎯 Code Examples](EXAMPLES.md)** - Game loops, particle systems, camera controls
- **[📊 View Benchmarks](https://vladhordiychuk.github.io/NuMath/benchmarks.html)** - Comprehensive performance benchmarks vs GLM and DirectXMath
- **[🏠 Main README](../README.md)** - Project overview

---

<div align="center">

**Questions?** [Open an Issue](https://github.com/vladhordiychuk/NuMath/issues) • [Email Support](mailto:weyn.nuengine@gmail.com)

**[🏠 Home](../README.md)** • **[⚙️ Install](INSTALL.md)** • **[🎯 Examples](EXAMPLES.md)** • **[📊 Benchmarks](https://vladhordiychuk.github.io/NuMath/benchmarks.html)** • **[🗺️ Roadmap](ROADMAP.md)**

</div>
