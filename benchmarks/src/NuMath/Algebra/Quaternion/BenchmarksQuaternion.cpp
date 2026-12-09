// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#include <NuBenchmarks/NuMath/Algebra/Quaternion/BenchmarksQuaternion.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>

namespace NuMath::Benchmarks
{
    void RegisterQuaternionBenchmarks()
    {
#if ENABLE_QUATERNION_BENCHMARKS
#if ENABLE_ARRAY_BENCHMARKS
        REGISTER_ARRAY_BENCHMARK(NuMath::Quaternion, Mul, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a * b; });

        REGISTER_ARRAY_BENCHMARK(NuMath::Quaternion, Add, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a + b; });

        REGISTER_ARRAY_SCALAR_BENCHMARK(NuMath::Quaternion, Dot, BM_Array_ScalarRet_Op,
            [](const auto& a, const auto& b) { return a.Dot(b); });

        REGISTER_ARRAY_BENCHMARK(NuMath::Quaternion, Normalize, BM_Array_UnaryOp,
            [](const auto& a) { return a.Normalize(); });

        REGISTER_ARRAY_BENCHMARK(NuMath::Quaternion, Inverse, BM_Array_UnaryOp,
            [](const auto& a) { return a.Inverse(); });

        REGISTER_ARRAY_BENCHMARK(NuMath::Quaternion, Slerp, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return NuMath::Quaternion::Slerp(a, b, 0.5f); });

        REGISTER_ARRAY_MIXED_BENCHMARK(NuMath::Quaternion, NuMath::Vector3, RotateVector,
            [](const NuMath::Quaternion& q, const NuMath::Vector3& v) { return q.RotateVector(v); });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(NuMath::Quaternion, Mul, BM_Single_BinaryOp,
            [](const auto& a, const auto& b) { return a * b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Quaternion, Normalize, BM_Single_UnaryOp,
            [](const auto& a) { return a.Normalize(); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Quaternion, Length, BM_Single_UnaryOp,
            [](const auto& a) { return a.Length(); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Quaternion, Slerp, BM_Single_BinaryOp,
            [](const auto& a, const auto& b) { return NuMath::Quaternion::Slerp(a, b, 0.5f); });

        REGISTER_SINGLE_MIXED_BENCHMARK(NuMath::Quaternion, NuMath::Vector3, RotateVector,
            [](const NuMath::Quaternion& q, const NuMath::Vector3& v) { return q.RotateVector(v); });
#endif
#endif
    }
}