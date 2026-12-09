// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

// GLMBenchmarksQuaternion.cpp
#include <NuBenchmarks/External/Algebra/Quaternion/GLMBenchmarksQuaternion.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>

namespace NuMath::Benchmarks
{
    void RegisterQuaternionBenchmarks_GLM()
    {
#if ENABLE_QUATERNION_BENCHMARKS
#if ENABLE_ARRAY_BENCHMARKS
        REGISTER_ARRAY_BENCHMARK(glm::quat, Mul, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a * b; });

        REGISTER_ARRAY_BENCHMARK(glm::quat, Add, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a + b; });

        REGISTER_ARRAY_SCALAR_BENCHMARK(glm::quat, Dot, BM_Array_ScalarRet_Op,
            [](const auto& a, const auto& b) { return glm::dot(a, b); });

        REGISTER_ARRAY_BENCHMARK(glm::quat, Normalize, BM_Array_UnaryOp,
            [](const auto& a) { return glm::normalize(a); });

        REGISTER_ARRAY_BENCHMARK(glm::quat, Inverse, BM_Array_UnaryOp,
            [](const auto& a) { return glm::inverse(a); });

        REGISTER_ARRAY_BENCHMARK(glm::quat, Slerp, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return glm::slerp(a, b, 0.5f); });

        REGISTER_ARRAY_MIXED_BENCHMARK(glm::quat, glm::vec3, RotateVector,
            [](const glm::quat& q, const glm::vec3& v) { return q * v; });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(glm::quat, Mul, BM_Single_BinaryOp,
            [](const auto& a, const auto& b) { return a * b; });

        REGISTER_SINGLE_BENCHMARK(glm::quat, Normalize, BM_Single_UnaryOp,
            [](const auto& a) { return glm::normalize(a); });

        REGISTER_SINGLE_BENCHMARK(glm::quat, Length, BM_Single_UnaryOp,
            [](const auto& a) { return glm::length(a); });

        REGISTER_SINGLE_BENCHMARK(glm::quat, Slerp, BM_Single_BinaryOp,
            [](const auto& a, const auto& b) { return glm::slerp(a, b, 0.5f); });

        REGISTER_SINGLE_MIXED_BENCHMARK(glm::quat, glm::vec3, RotateVector,
            [](const glm::quat& q, const glm::vec3& v) { return q * v; });
#endif
#endif
    }
}