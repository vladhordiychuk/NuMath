cmake_minimum_required(VERSION 3.20)
project(NuMathBenchmarks LANGUAGES CXX)

file(GLOB_RECURSE BENCH_SOURCES "src/*.cpp")

find_package(benchmark QUIET)
if(NOT benchmark_FOUND)
    include(FetchContent)
    set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
    set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        google_benchmark
        GIT_REPOSITORY https://github.com/google/benchmark.git
        GIT_TAG        v1.8.3
    )
    FetchContent_MakeAvailable(google_benchmark)
endif()

find_package(glm QUIET)
if(NOT glm_FOUND AND NOT TARGET glm::glm)
    include(FetchContent)
    FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG        1.0.1
    )
    FetchContent_MakeAvailable(glm)
endif()

if(NOT TARGET rtm)
    add_library(rtm INTERFACE)
    target_include_directories(rtm INTERFACE
        "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/rtm/includes"
    )
endif()

add_executable(NuMathBenchmarks 
    ${BENCH_SOURCES}
    main.cpp
)

set_target_properties(NuMathBenchmarks PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

target_include_directories(NuMathBenchmarks PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_definitions(NuMathBenchmarks PRIVATE
    GLM_FORCE_AVX2
    GLM_FORCE_DEFAULT_ALIGNED_GENTYPES
    GLM_FORCE_INLINE
)

target_link_libraries(NuMathBenchmarks PRIVATE 
    NuMath
    benchmark::benchmark
    glm::glm
    rtm
    winmm
)
