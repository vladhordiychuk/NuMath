// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#include <NuBenchmarks/NuMath/Algebra/Matrix/BenchmarksMatrix3x3.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>
#include <NuMath/Batch/Matrix/MatrixBatch.hpp>

namespace NuMath::Benchmarks
{
    void RegisterMatrix3x3Benchmarks()
    {
#if ENABLE_MATRIX_BENCHMARKS
#if ENABLE_BATCH_BENCHMARKS
        REGISTER_BATCH_BENCHMARK(NuMath::Mat3Storage, Add,
            [](auto* r, const auto* a, const auto* b, size_t count) {
                NuMath::Batch::Add(r, a, b, count);
            });

        REGISTER_BATCH_BENCHMARK(NuMath::Mat3Storage, Sub,
            [](auto* r, const auto* a, const auto* b, size_t count) {
                NuMath::Batch::Sub(r, a, b, count);
            });

        REGISTER_BATCH_BENCHMARK(NuMath::Mat3Storage, Mul,
            [](auto* r, const auto* a, const auto* b, size_t count) {
                NuMath::Batch::Mul(r, a, b, count);
            });

        REGISTER_BATCH_UNARY_BENCHMARK(NuMath::Mat3Storage, Transpose,
            [](auto* r, const auto* a, size_t count) {
                NuMath::Batch::Transpose(r, a, count);
            });

        REGISTER_BATCH_UNARY_BENCHMARK(NuMath::Mat3Storage, Inverse,
            [](auto* r, const auto* a, size_t count) {
                NuMath::Batch::Inverse(r, a, count);
            });

        REGISTER_BATCH_UNARY_SCALAR_BENCHMARK(NuMath::Mat3Storage, Determinant,
            [](auto* r, const auto* a, size_t count) {
                NuMath::Batch::Determinant(r, a, count);
            });
#endif

#if ENABLE_ARRAY_BENCHMARKS
        REGISTER_ARRAY_BENCHMARK(NuMath::Matrix3x3, Mul, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a * b; });

        REGISTER_ARRAY_BENCHMARK(NuMath::Matrix3x3, Add, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a + b; });

        REGISTER_ARRAY_BENCHMARK(NuMath::Matrix3x3, Sub, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a - b; });

        REGISTER_ARRAY_UNARY_SCALAR_BENCHMARK(NuMath::Matrix3x3, Determinant,
            [](const auto& a) { return a.Determinant(); });

        REGISTER_ARRAY_BENCHMARK(NuMath::Matrix3x3, Transpose, BM_Array_UnaryOp,
            [](const auto& a) { return a.Transpose(); });

        REGISTER_ARRAY_BENCHMARK(NuMath::Matrix3x3, Inverse, BM_Array_UnaryOp,
            [](const auto& a) { return a.Inverse(); });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(NuMath::Matrix3x3, Mul, BM_Single_BinaryOp,
            [](const auto& a, const auto& b) { return a * b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Matrix3x3, Determinant, BM_Single_UnaryOp,
            [](const auto& a) { return a.Determinant(); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Matrix3x3, Inverse, BM_Single_UnaryOp,
            [](const auto& a) { return a.Inverse(); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Matrix3x3, Transpose, BM_Single_UnaryOp,
            [](const auto& a) { return a.Transpose(); });
#endif
#endif
    }
}
