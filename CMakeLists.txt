cmake_minimum_required(VERSION 3.20)

project(NuMath VERSION 0.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# -----------------------------------------------------------------------------
# Options
# -----------------------------------------------------------------------------
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    set(NUMATH_STANDALONE ON)
    set(NUMATH_BUILD_TESTS_DEFAULT ON)
else()
    set(NUMATH_STANDALONE OFF)
    set(NUMATH_BUILD_TESTS_DEFAULT OFF)
endif()

option(NUMATH_BUILD_TESTS "Build NuMath unit tests" ${NUMATH_BUILD_TESTS_DEFAULT})
option(NUMATH_BUILD_BENCHMARKS "Build NuMath benchmarks vs GLM/DirectXMath/RTM" OFF)
option(NUMATH_USE_AVX2 "Use AVX2 & FMA backend for SIMD" ON)
option(NUMATH_USE_SSE  "Use SSE4.1/4.2 backend for SIMD" OFF)
option(NUMATH_USE_NEON "Use NEON backend for SIMD" OFF)

# -----------------------------------------------------------------------------
# NuMath Library Target
# -----------------------------------------------------------------------------
add_library(NuMath INTERFACE)
add_library(NuMath::NuMath ALIAS NuMath)

target_include_directories(NuMath INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_compile_features(NuMath INTERFACE cxx_std_20)

set(NATVIS_FILE "${CMAKE_CURRENT_SOURCE_DIR}/NuMath.natvis")
if(MSVC AND EXISTS "${NATVIS_FILE}")
    target_sources(NuMath INTERFACE 
        $<BUILD_INTERFACE:${NATVIS_FILE}>
    )
    source_group("Visualizers" FILES ${NATVIS_FILE})
endif()

# -----------------------------------------------------------------------------
# Configuration SIMD backend
# -----------------------------------------------------------------------------
if(NUMATH_USE_AVX2)
    message(STATUS "[NuMath] SIMD Backend: AVX2 + FMA")
    if(MSVC)
        target_compile_options(NuMath INTERFACE /arch:AVX2)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_options(NuMath INTERFACE -mavx2 -mfma -msse4.1)
    endif()

    target_compile_definitions(NuMath INTERFACE
        NU_HAS_AVX=1
        NU_HAS_AVX2=1
        NU_HAS_FMA=1
        NU_HAS_SSE41=1
    )
elseif(NUMATH_USE_SSE)
    message(STATUS "[NuMath] SIMD Backend: SSE4.1/4.2")
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_options(NuMath INTERFACE -msse4.2)
    endif()

    target_compile_definitions(NuMath INTERFACE
        NU_HAS_AVX=0
        NU_HAS_AVX2=0
        NU_HAS_FMA=0
        NU_HAS_SSE41=1
    )
elseif(NUMATH_USE_NEON)
    message(STATUS "[NuMath] SIMD Backend: ARM NEON")
    target_compile_definitions(NuMath INTERFACE
        NU_HAS_AVX=0
        NU_HAS_AVX2=0
        NU_HAS_FMA=0
        NU_HAS_SSE41=0
        NU_HAS_NEON=1
    )
else()
    message(STATUS "[NuMath] SIMD Backend: Scalar Fallback")
    target_compile_definitions(NuMath INTERFACE
        NU_MATH_FORCE_SCALAR=1
        NU_HAS_AVX=0
        NU_HAS_AVX2=0
        NU_HAS_FMA=0
        NU_HAS_SSE41=0
    )
endif()

# -----------------------------------------------------------------------------
# Tests & Benchmarks
# -----------------------------------------------------------------------------
if(NUMATH_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(NUMATH_BUILD_BENCHMARKS)
    add_subdirectory(benchmarks)
endif()

# -----------------------------------------------------------------------------
# Install & Export Target
# -----------------------------------------------------------------------------
include(GNUInstallDirs)
install(TARGETS NuMath EXPORT NuMathTargets)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT NuMathTargets
    FILE NuMathConfig.cmake
    NAMESPACE NuMath::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/NuMath
)
