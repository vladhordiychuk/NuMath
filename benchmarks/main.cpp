// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#define NOMINMAX
#include <windows.h>
#include <timeapi.h>
#pragma comment(lib, "winmm.lib")

struct ScopedTimerResolution
{
    ScopedTimerResolution(UINT ms = 1) : m_period(ms) { timeBeginPeriod(m_period); }
    ~ScopedTimerResolution() { timeEndPeriod(m_period); }
    UINT m_period;
};

#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>

#include <NuBenchmarks/NuMath/Algebra/Vector/BenchmarksVector2.hpp>
#include <NuBenchmarks/NuMath/Algebra/Vector/BenchmarksVector3.hpp>
#include <NuBenchmarks/NuMath/Algebra/Vector/BenchmarksVector4.hpp>
#include <NuBenchmarks/NuMath/Algebra/Matrix/BenchmarksMatrix2x2.hpp>
#include <NuBenchmarks/NuMath/Algebra/Matrix/BenchmarksMatrix3x3.hpp>
#include <NuBenchmarks/NuMath/Algebra/Matrix/BenchmarksMatrix4x4.hpp>
#include <NuBenchmarks/NuMath/Algebra/Quaternion/BenchmarksQuaternion.hpp>
#include <NuBenchmarks/NuMath/Algebra/Transform/BenchmarksTransform.hpp>

#include <NuBenchmarks/External/Algebra/Vector/GLMBenchmarksVector2.hpp>
#include <NuBenchmarks/External/Algebra/Vector/GLMBenchmarksVector3.hpp>
#include <NuBenchmarks/External/Algebra/Vector/GLMBenchmarksVector4.hpp>
#include <NuBenchmarks/External/Algebra/Matrix/GLMBenchmarksMatrix2x2.hpp>
#include <NuBenchmarks/External/Algebra/Matrix/GLMBenchmarksMatrix3x3.hpp>
#include <NuBenchmarks/External/Algebra/Matrix/GLMBenchmarksMatrix4x4.hpp>
#include <NuBenchmarks/External/Algebra/Quaternion/GLMBenchmarksQuaternion.hpp>

#include <NuBenchmarks/External/Algebra/Vector/DirectXBenchmarksVector2.hpp>
#include <NuBenchmarks/External/Algebra/Vector/DirectXBenchmarksVector3.hpp>
#include <NuBenchmarks/External/Algebra/Vector/DirectXBenchmarksVector4.hpp>
#include <NuBenchmarks/External/Algebra/Matrix/DirectXBenchmarksMatrix4x4.hpp>
#include <NuBenchmarks/External/Algebra/Quaternion/DirectXBenchmarksQuaternion.hpp>

#include <NuBenchmarks/External/Algebra/Vector/RTMBenchmarksVector3.hpp>
#include <NuBenchmarks/External/Algebra/Vector/RTMBenchmarksVector4.hpp>
#include <NuBenchmarks/External/Algebra/Quaternion/RTMBenchmarksQuaternion.hpp>
#include <NuBenchmarks/External/Algebra/Matrix/RTMBenchmarksMatrix4x4.hpp>

void PinToCore(size_t coreId = 0)
{
    DWORD_PTR mask = (1ull << coreId);
    SetProcessAffinityMask(GetCurrentProcess(), mask);
}

void WarmupCPU()
{
    volatile double x = 1.0;
    for (int i = 0; i < 100000000; ++i) {
        x *= 1.0000001;
        x /= 1.0000001;
    }
}

#include <vector>
#include <string_view>
#include <string>

int main(int argc, char** argv)
{
#ifdef CI_BUILD
    return 0;
#endif
    ScopedTimerResolution timerResolution(1);
    PinToCore(0);
    WarmupCPU();

    NuMath::Benchmarks::RegisterVector2Benchmarks_GLM();
    NuMath::Benchmarks::RegisterVector3Benchmarks_GLM();
    NuMath::Benchmarks::RegisterVector4Benchmarks_GLM();
    NuMath::Benchmarks::RegisterMatrix4x4Benchmarks_GLM();
    NuMath::Benchmarks::RegisterMatrix3x3Benchmarks_GLM();
    NuMath::Benchmarks::RegisterMatrix2x2Benchmarks_GLM();
    NuMath::Benchmarks::RegisterQuaternionBenchmarks_GLM();

    NuMath::Benchmarks::RegisterVector2Benchmarks();
    NuMath::Benchmarks::RegisterVector3Benchmarks();
    NuMath::Benchmarks::RegisterVector4Benchmarks();
    NuMath::Benchmarks::RegisterMatrix2x2Benchmarks();
    NuMath::Benchmarks::RegisterMatrix3x3Benchmarks();
    NuMath::Benchmarks::RegisterMatrix4x4Benchmarks();
    NuMath::Benchmarks::RegisterQuaternionBenchmarks();
    NuMath::Benchmarks::RegisterTransformBenchmarks();

    NuMath::Benchmarks::RegisterVector2Benchmarks_DirectX();
    NuMath::Benchmarks::RegisterVector3Benchmarks_DirectX();
    NuMath::Benchmarks::RegisterVector4Benchmarks_DirectX();
    NuMath::Benchmarks::RegisterMatrix4x4Benchmarks_DirectX();
    NuMath::Benchmarks::RegisterQuaternionBenchmarks_DirectX();

    NuMath::Benchmarks::RegisterVector3Benchmarks_RTM();
    NuMath::Benchmarks::RegisterVector4Benchmarks_RTM();
    NuMath::Benchmarks::RegisterMatrix4x4Benchmarks_RTM();
    NuMath::Benchmarks::RegisterQuaternionBenchmarks_RTM();

    std::vector<char*> args(argv, argv + argc);
    bool has_min_time = false;
    bool has_reps = false;
    for (int i = 1; i < argc; ++i) {
        if (std::string_view(argv[i]).find("--benchmark_min_time") != std::string_view::npos) has_min_time = true;
        if (std::string_view(argv[i]).find("--benchmark_repetitions") != std::string_view::npos) has_reps = true;
    }
    std::string min_time_arg = "--benchmark_min_time=" IN_TIME_STR;
    std::string reps_arg = "--benchmark_repetitions=1";
    if (!has_min_time) args.push_back(min_time_arg.data());
    if (!has_reps) args.push_back(reps_arg.data());

    int actual_argc = static_cast<int>(args.size());
    ::benchmark::Initialize(&actual_argc, args.data());
    ::benchmark::RunSpecifiedBenchmarks();
    return 0;
}