// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#include <NuBenchmarks/External/Algebra/Matrix/GLMBenchmarksMatrix3x3.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>

namespace NuMath::Benchmarks
{
    void RegisterMatrix3x3Benchmarks_GLM()
    {
#if ENABLE_MATRIX_BENCHMARKS
#if ENABLE_ARRAY_BENCHMARKS
        REGISTER_ARRAY_BENCHMARK(glm::mat3, Mul, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a * b; });

        REGISTER_ARRAY_BENCHMARK(glm::mat3, Add, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a + b; });

        REGISTER_ARRAY_BENCHMARK(glm::mat3, Sub, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a - b; });

        REGISTER_ARRAY_UNARY_SCALAR_BENCHMARK(glm::mat3, Determinant,
            [](const auto& a) { return glm::determinant(a); });

        REGISTER_ARRAY_BENCHMARK(glm::mat3, Transpose, BM_Array_UnaryOp,
            [](const auto& a) { return glm::transpose(a); });

        REGISTER_ARRAY_BENCHMARK(glm::mat3, Inverse, BM_Array_UnaryOp,
            [](const auto& a) { return glm::inverse(a); });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(glm::mat3, Mul, BM_Single_BinaryOp,
            [](const auto& a, const auto& b) { return a * b; });

        REGISTER_SINGLE_BENCHMARK(glm::mat3, Determinant, BM_Single_UnaryOp,
            [](const auto& a) { return glm::determinant(a); });

        REGISTER_SINGLE_BENCHMARK(glm::mat3, Inverse, BM_Single_UnaryOp,
            [](const auto& a) { return glm::inverse(a); });
#endif
#endif
    }
}
