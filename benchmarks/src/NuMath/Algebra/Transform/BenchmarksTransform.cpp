// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

// BenchmarksTransform.cpp
#include <NuBenchmarks/NuMath/Algebra/Transform/BenchmarksTransform.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>

namespace NuMath::Benchmarks
{
    void RegisterTransformBenchmarks()
    {
#if ENABLE_TRANSFORM_BENCHMARKS
#if ENABLE_ARRAY_BENCHMARKS
        REGISTER_ARRAY_BENCHMARK(NuMath::Transform, Combine, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a.Combine(b); });

        REGISTER_ARRAY_BENCHMARK(NuMath::Transform, Inverse, BM_Array_UnaryOp,
            [](const auto& a) { return a.Inverse(); });

        REGISTER_ARRAY_MIXED_BENCHMARK(NuMath::Transform, NuMath::Vector3, TransformPoint,
            [](const NuMath::Transform& t, const NuMath::Vector3& p) { return t.TransformPoint(p); });

        REGISTER_ARRAY_MIXED_BENCHMARK(NuMath::Transform, NuMath::Vector3, TransformDirection,
            [](const NuMath::Transform& t, const NuMath::Vector3& d) { return t.TransformDirection(d); });

        REGISTER_ARRAY_BENCHMARK(NuMath::Transform, Lerp, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return NuMath::Transform::Lerp(a, b, 0.5f); });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(NuMath::Transform, Combine, BM_Single_BinaryOp,
            [](const auto& a, const auto& b) { return a.Combine(b); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Transform, Inverse, BM_Single_UnaryOp,
            [](const auto& a) { return a.Inverse(); });

        REGISTER_SINGLE_MIXED_BENCHMARK(NuMath::Transform, NuMath::Vector3, TransformPoint,
            [](const NuMath::Transform& t, const NuMath::Vector3& p) { return t.TransformPoint(p); });
#endif
#endif
    }
}