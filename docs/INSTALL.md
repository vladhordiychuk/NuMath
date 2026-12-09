<div align="center">

# ⚙️ Installation & Setup

**[🏠 Home](../README.md)** • **[📖 API Reference](API.md)** • **[🎯 Examples](EXAMPLES.md)** • **[📊 Benchmarks](https://vladhordiychuk.github.io/NuMath/benchmarks.html)** • **[🗺️ Roadmap](ROADMAP.md)**

</div>

---

## 📋 Requirements

### Minimum Requirements

| Component | Version | Notes |
|-----------|---------|-------|
| **C++ Standard** | C++20 | Required for concepts, modules |
| **Compiler** | See below | MSVC/GCC/Clang supported |
| **CPU** | SSE4.1+ | Intel 2008+, AMD 2011+ |
| **CMake** | 3.20+ | Optional (for build system) |

### Supported Compilers

✅ **MSVC** 19.29+ (Visual Studio 2019 16.10+)  
✅ **GCC** 11.0+  
✅ **Clang** 13.0+  
✅ **AppleClang** 14.0+ (Xcode 14+)

### Optional (Performance)

🚀 **AVX2** support (Intel Haswell 2013+, AMD Excavator 2015+) - Auto-detected, +30-40% performance  
🚀 **FMA** support (Same as AVX2) - Fused multiply-add instructions

---

## 🚀 Quick Install (CMake)

### Method 1: CMake `FetchContent` (Recommended)

```cmake
include(FetchContent)

FetchContent_Declare(
    NuMath
    GIT_REPOSITORY https://github.com/vladhordiychuk/NuMath.git
    GIT_TAG        v0.3.0
)
FetchContent_MakeAvailable(NuMath)

target_link_libraries(YourGame PRIVATE NuMath::NuMath)
```

### Method 2: As a Subdirectory

```cmake
# In your project's CMakeLists.txt

# 1. Add NuMath as subdirectory
add_subdirectory(external/NuMath)

# 2. Link NuMath to your target (propagates C++20 and SIMD flags)
target_link_libraries(YourGame PRIVATE NuMath::NuMath)
```

### Method 3: Manual Include Path

```cmake
# If NuMath is not added via CMake target

# 1. Add include directory
target_include_directories(YourGame PUBLIC
    "${NUMATH_PATH}/include"
)

# 2. Enable C++20
target_compile_features(YourGame PUBLIC cxx_std_20)

# 3. (Optional) Enable AVX2 for best performance
if(MSVC)
    target_compile_options(YourGame PRIVATE /arch:AVX2)
else()
    target_compile_options(YourGame PRIVATE -mavx2 -mfma)
endif()
```

### Complete Example

```cmake
cmake_minimum_required(VERSION 3.20)
project(MyGame CXX)

# Add NuMath
add_subdirectory(external/NuMath)

# Create your executable
add_executable(MyGame
    src/main.cpp
    src/Physics.cpp
    src/Renderer.cpp
)

# Link NuMath (automatically sets cxx_std_20 and SIMD flags)
target_link_libraries(MyGame PRIVATE NuMath::NuMath)

if(MSVC)
    target_compile_options(MyGame PRIVATE /W4)
else()
    target_compile_options(MyGame PRIVATE -Wall -Wextra -Wpedantic)
endif()
```

---

## 📦 Manual Installation (No CMake)

### Step 1: Copy Files

```bash
# Copy the include directory to your project
cp -r NuMath/include/NuMath /path/to/your/project/include/
```

### Step 2: Configure Compiler

**Visual Studio (MSVC):**
```
Project Properties → C/C++ → General → Additional Include Directories
Add: $(ProjectDir)\include

Project Properties → C/C++ → Language → C++ Language Standard
Set: ISO C++20 Standard (/std:c++20)

Project Properties → C/C++ → Code Generation → Enable Enhanced Instruction Set
Set: Advanced Vector Extensions 2 (/arch:AVX2)
```

**GCC/Clang:**
```bash
g++ -std=c++20 -mavx2 -mfma -I./include src/main.cpp -o game
```

---

## ✅ Verify Installation

### Test Program

Create `test_numath.cpp`:

```cpp
#include <NuMath/NuMath.hpp>
#include <NuMath/IO/Format.hpp>
#include <iostream>

int main() {
    using namespace NuMath;
    
    // Test Vector3
    Vector3 a(1, 2, 3);
    Vector3 b(4, 5, 6);
    Vector3 result = a + b;
    
    std::cout << "Vector3 Test: " << result << std::endl;
    // Expected: Vector3(5.000, 7.000, 9.000)
    
    // Test Matrix4x4
    Matrix4x4 transform = Matrix4x4::CreateTranslation(Vector3(10, 0, 5));
    Vector4 point(0, 0, 0, 1);
    Vector4 transformed = transform * point;
    
    std::cout << "Matrix4x4 Test: " << transformed << std::endl;
    // Expected: Vector4(10.000, 0.000, 5.000, 1.000)
    
    // Test Color
    Color color = Color::FromSRGB(1.0f, 0.5f, 0.25f);
    uint32_t rgba = color.ToRGBA32();
    
    std::cout << "Color Test: 0x" << std::hex << rgba << std::endl;
    // Expected: 0xff4080ff
    
    std::cout << "\n✅ NuMath is working correctly!" << std::endl;
    return 0;
}
```

### Compile & Run

```bash
# CMake
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
./test_numath

# Manual (GCC)
g++ -std=c++20 -mavx2 -O3 -I./include test_numath.cpp -o test_numath
./test_numath

# Manual (MSVC)
cl /std:c++20 /arch:AVX2 /O2 /EHsc /I.\include test_numath.cpp
test_numath.exe
```

**Expected Output:**
```
Vector3 Test: Vector3(5.000, 7.000, 9.000)
Matrix4x4 Test: Vector4(10.000, 0.000, 5.000, 1.000)
Color Test: 0xff4080ff

✅ NuMath is working correctly!
```

---

## 🛠️ Platform-Specific Notes

### Windows (Visual Studio)

1. **Enable Natvis Debugging:**
   - Copy `NuMath/NuMath.natvis` to your project root
   - Or: `Tools → Options → Debugging → Native → Add` and select the `.natvis` file

2. **Precompiled Headers (Optional):**
   ```cpp
   // pch.h
   #include <NuMath/NuMath.hpp>
   ```

3. **Recommended Project Settings:**
   - Configuration: `Release`
   - Optimization: `/O2` (Maximum Speed)
   - Intrinsics: `Yes (/Oi)`
   - Whole Program Optimization: `Yes`

### Linux (GCC/Clang)

```bash
# Install build tools
sudo apt-get install build-essential cmake

# Verify CPU supports AVX2
grep -o 'avx2' /proc/cpuinfo | head -1
# Output: avx2 (if supported)

# Build with optimizations
g++ -std=c++20 -O3 -march=native -flto \
    -I./include src/main.cpp -o game
```

### macOS (AppleClang)

```bash
# Install Xcode Command Line Tools
xcode-select --install

# Build with optimizations
clang++ -std=c++20 -O3 -march=native \
    -I./include src/main.cpp -o game
    
# Note: Apple Silicon (M1/M2) uses ARM NEON, not AVX2
# NuMath auto-detects and uses appropriate SIMD backend
```

---

## 🎯 Advanced Configuration

### SIMD Backend Selection

NuMath automatically selects the fastest SIMD intrinsics available based on compiler flags and target architecture:

- **AVX2 / FMA:** Activated when building with `/arch:AVX2` (MSVC) or `-mavx2 -mfma` (GCC/Clang). Provides 256-bit wide registers for high-throughput batch operations.
- **SSE4.1:** Default baseline on x86_64 (`/arch:SSE2` or default 64-bit mode). Provides 128-bit wide registers for all Vector/Matrix classes.
- **ARM NEON:** Automatically enabled when compiling for ARM64 (`__ARM_NEON` or `__aarch64__`).
- **Scalar Fallback:** Used when no SIMD instructions are available.

```cpp
#include <NuMath/Core/Common.hpp>

// Check enabled SIMD feature sets at compile time
#if NU_HAS_AVX2
    // 256-bit AVX2 backend enabled (8 floats / cycle)
#elif NU_HAS_SSE41
    // 128-bit SSE4.1 backend enabled (4 floats / cycle)
#elif defined(NU_USE_NEON)
    // 128-bit ARM NEON backend enabled
#endif
```

### Memory Alignment for Batch Processing

For maximum performance with AVX2 batch operations (`Batch::SoA`), arrays must be aligned to 32 bytes:

```cpp
// Static / Stack allocation:
alignas(32) float x[10000];
alignas(32) float y[10000];
alignas(32) float z[10000];
alignas(32) float w[10000];

// Dynamic heap allocation:
#if defined(_MSC_VER)
    float* posX = static_cast<float*>(_aligned_malloc(count * sizeof(float), 32));
    // ... use buffer ...
    _aligned_free(posX);
#else
    float* posX = static_cast<float*>(std::aligned_alloc(32, count * sizeof(float)));
    // ... use buffer ...
    std::free(posX);
#endif
```

---

## 🐛 Troubleshooting

### Error: "cannot open source file NuMath/NuMath.hpp"

**Solution:** Include path not configured correctly. Ensure the include directory containing `NuMath` is added:

```cmake
# CMake: Add this line
target_include_directories(YourTarget PUBLIC "${NUENGINE_PATH}/NuEngine/NuMath/include")

# Manual: Add -I flag
g++ -I./NuEngine/NuMath/include ...
```

### Error: "ISO C++20 does not allow ..."

**Solution:** Enable C++20 standard in your build configuration:

```cmake
# CMake
target_compile_features(YourTarget PUBLIC cxx_std_20)

# GCC/Clang
g++ -std=c++20 ...

# MSVC
cl /std:c++20 ...
```

### Compile-time Feature Verification

You can verify the active backend directly in your application:

```cpp
#include <NuMath/Core/Common.hpp>
#include <iostream>

void PrintSimdConfig() {
#if NU_HAS_AVX2
    std::cout << "NuMath backend: AVX2 (256-bit, 8 floats/cycle)\n";
#elif NU_HAS_SSE41
    std::cout << "NuMath backend: SSE4.1 (128-bit, 4 floats/cycle)\n";
#elif defined(NU_USE_NEON)
    std::cout << "NuMath backend: ARM NEON (128-bit)\n";
#else
    std::cout << "NuMath backend: Scalar fallback\n";
#endif
}
```

### Performance is slower than expected

**Checklist:**
1. ✅ Release build enabled? (`-O3` or `/O2`)
2. ✅ AVX2 enabled in compiler? (`-mavx2 -mfma` or `/arch:AVX2`)
3. ✅ Link-Time Optimization enabled? (`-flto` or `/GL`)
4. ✅ Using `Vec3Storage` (12 bytes) or `SoA` for massive array transformations to optimize memory bus bandwidth?
5. ✅ Data buffers aligned? (`alignas(16)` for SSE, `alignas(32)` for AVX2)

---

## 📚 Next Steps

- **[📖 Read API Documentation](API.md)** - Learn how to use Vectors, Matrices, Quaternions, and Colors
- **[🎯 See Code Examples](EXAMPLES.md)** - Game loops, particle systems, ray casting
- **[📊 View Benchmarks](https://vladhordiychuk.github.io/NuMath/benchmarks.html)** - Understand performance characteristics
- **[🏠 Back to Main README](../README.md)** - Overview and features

---

<div align="center">

**Need Help?** [Open an Issue](https://github.com/vladhordiychuk/NuMath/issues) • [Email Support](mailto:weyn.nuengine@gmail.com)

**[🏠 Home](../README.md)** • **[📖 API](API.md)** • **[🎯 Examples](EXAMPLES.md)** • **[📊 Benchmarks](https://vladhordiychuk.github.io/NuMath/benchmarks.html)** • **[🗺️ Roadmap](ROADMAP.md)**

</div>