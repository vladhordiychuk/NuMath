// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

// GLMBenchmarksMatrix2x2.cpp
#include <NuBenchmarks/External/Algebra/Matrix/GLMBenchmarksMatrix2x2.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>

namespace NuMath::Benchmarks
{
    void RegisterMatrix2x2Benchmarks_GLM()
    {
#if ENABLE_MATRIX_BENCHMARKS
#if ENABLE_ARRAY_BENCHMARKS
        REGISTER_ARRAY_BENCHMARK(glm::mat2, Mul, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a * b; });

        REGISTER_ARRAY_BENCHMARK(glm::mat2, Add, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a + b; });

        REGISTER_ARRAY_BENCHMARK(glm::mat2, Sub, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a - b; });

        REGISTER_ARRAY_UNARY_SCALAR_BENCHMARK(glm::mat2, Determinant,
            [](const auto& a) { return glm::determinant(a); });

        REGISTER_ARRAY_BENCHMARK(glm::mat2, Transpose, BM_Array_UnaryOp,
            [](const auto& a) { return glm::transpose(a); });

        REGISTER_ARRAY_BENCHMARK(glm::mat2, Inverse, BM_Array_UnaryOp,
            [](const auto& a) { return glm::inverse(a); });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(glm::mat2, Mul, BM_Single_BinaryOp,
            [](const auto& a, const auto& b) { return a * b; });

        REGISTER_SINGLE_BENCHMARK(glm::mat2, Determinant, BM_Single_UnaryOp,
            [](const auto& a) { return glm::determinant(a); });

        REGISTER_SINGLE_BENCHMARK(glm::mat2, Inverse, BM_Single_UnaryOp,
            [](const auto& a) { return glm::inverse(a); });
#endif
#endif
    }
}
