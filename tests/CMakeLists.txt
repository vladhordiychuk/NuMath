cmake_minimum_required(VERSION 3.20)
project(NuMathUnitTests LANGUAGES CXX)

file(GLOB_RECURSE TEST_SOURCES 
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

find_package(GTest QUIET)

if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.14.0
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(NuMathUnitTests ${TEST_SOURCES})

target_compile_features(NuMathUnitTests PRIVATE cxx_std_20)

target_link_libraries(NuMathUnitTests PRIVATE 
    NuMath
    GTest::gtest 
    GTest::gtest_main
)

include(CTest)
add_test(NAME NuMathUnitTests COMMAND NuMathUnitTests)
