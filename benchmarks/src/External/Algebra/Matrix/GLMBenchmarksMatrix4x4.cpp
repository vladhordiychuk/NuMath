// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#include <NuBenchmarks/External/Algebra/Matrix/GLMBenchmarksMatrix4x4.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>

namespace NuMath::Benchmarks
{
    void RegisterMatrix4x4Benchmarks_GLM()
    {
#if ENABLE_MATRIX_BENCHMARKS
#if ENABLE_ARRAY_BENCHMARKS
        REGISTER_ARRAY_BENCHMARK(glm::mat4, Mul, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a * b; });

        REGISTER_ARRAY_BENCHMARK(glm::mat4, Add, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a + b; });

        REGISTER_ARRAY_BENCHMARK(glm::mat4, Sub, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a - b; });

        REGISTER_ARRAY_UNARY_SCALAR_BENCHMARK(glm::mat4, Determinant,
            [](const auto& a) { return glm::determinant(a); });

        REGISTER_ARRAY_BENCHMARK(glm::mat4, Transpose, BM_Array_UnaryOp,
            [](const auto& a) { return glm::transpose(a); });

        REGISTER_ARRAY_BENCHMARK(glm::mat4, Inverse, BM_Array_UnaryOp,
            [](const auto& a) { return glm::inverse(a); });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(glm::mat4, Mul, BM_Single_BinaryOp,
            [](const auto& a, const auto& b) { return a * b; });

        REGISTER_SINGLE_BENCHMARK(glm::mat4, Determinant, BM_Single_UnaryOp,
            [](const auto& a) { return glm::determinant(a); });

        REGISTER_SINGLE_BENCHMARK(glm::mat4, Inverse, BM_Single_UnaryOp,
            [](const auto& a) { return glm::inverse(a); });
#endif
#endif
    }

} // namespace NuMath::Benchmarks
