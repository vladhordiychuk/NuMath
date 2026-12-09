// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#include <NuBenchmarks/External/Algebra/Matrix/RTMBenchmarksMatrix4x4.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>

namespace NuMath::Benchmarks
{
    void RegisterMatrix4x4Benchmarks_RTM()
    {
#if ENABLE_MATRIX_BENCHMARKS
#if ENABLE_ARRAY_BENCHMARKS
        REGISTER_ARRAY_BENCHMARK(RTMMatrix4x4, Mul, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) {
                return RTMMatrix4x4{ rtm::matrix_mul(a.m, b.m) };
            });

        REGISTER_ARRAY_BENCHMARK(RTMMatrix4x4, Transpose, BM_Array_UnaryOp,
            [](const auto& a) {
                return RTMMatrix4x4{ rtm::matrix_transpose(a.m) };
            });

        REGISTER_ARRAY_BENCHMARK(RTMMatrix4x4, Inverse, BM_Array_UnaryOp,
            [](const auto& a) {
                return RTMMatrix4x4{ rtm::matrix_inverse(a.m) };
            });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(RTMMatrix4x4, Mul, BM_Single_BinaryOp,
            [](const auto& a, const auto& b) {
                return RTMMatrix4x4{ rtm::matrix_mul(a.m, b.m) };
            });

        REGISTER_SINGLE_BENCHMARK(RTMMatrix4x4, Inverse, BM_Single_UnaryOp,
            [](const auto& a) {
                return RTMMatrix4x4{ rtm::matrix_inverse(a.m) };
            });
#endif
#endif
    }

} // namespace NuMath::Benchmarks
