// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#include <NuBenchmarks/NuMath/Algebra/Matrix/BenchmarksMatrix4x4.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>
#include <NuMath/Batch/Matrix/MatrixBatch.hpp>

namespace NuMath::Benchmarks
{
    void RegisterMatrix4x4Benchmarks()
    {
#if ENABLE_MATRIX_BENCHMARKS
#if ENABLE_ARRAY_BENCHMARKS
        REGISTER_ARRAY_BENCHMARK(NuMath::Matrix4x4, Mul, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a * b; });

        REGISTER_ARRAY_BENCHMARK(NuMath::Matrix4x4, Add, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a + b; });

        REGISTER_ARRAY_BENCHMARK(NuMath::Matrix4x4, Sub, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return a - b; });

        REGISTER_ARRAY_UNARY_SCALAR_BENCHMARK(NuMath::Matrix4x4, Determinant,
            [](const auto& a) { return a.Determinant(); });

        REGISTER_ARRAY_BENCHMARK(NuMath::Matrix4x4, Transpose, BM_Array_UnaryOp,
            [](const auto& a) { return a.Transpose(); });

        REGISTER_ARRAY_BENCHMARK(NuMath::Matrix4x4, Inverse, BM_Array_UnaryOp,
            [](const auto& a) { return a.Inverse(); });
#endif

#if ENABLE_BATCH_BENCHMARKS
        REGISTER_BATCH_BENCHMARK(NuMath::Mat4Storage, Add,
            [](auto* r, auto* a, auto* b, size_t count) {
                NuMath::Batch::Add(r, a, b, count);
            });

        REGISTER_BATCH_BENCHMARK(NuMath::Mat4Storage, Sub,
            [](auto* r, auto* a, auto* b, size_t count) {
                NuMath::Batch::Sub(r, a, b, count);
            });

        REGISTER_BATCH_BENCHMARK(NuMath::Mat4Storage, Mul,
            [](auto* r, auto* a, auto* b, size_t count) {
                NuMath::Batch::Mul(r, a, b, count);
            });

        REGISTER_BATCH_UNARY_BENCHMARK(NuMath::Mat4Storage, Transpose,
            [](auto* r, auto* a, size_t count) {
                NuMath::Batch::Transpose(r, a, count);
            });

        REGISTER_BATCH_UNARY_BENCHMARK(NuMath::Mat4Storage, Inverse,
            [](auto* r, auto* a, size_t count) {
                NuMath::Batch::Inverse(r, a, count);
            });

        REGISTER_BATCH_UNARY_SCALAR_BENCHMARK(NuMath::Mat4Storage, Determinant,
            [](auto* r, auto* a, size_t count) {
                NuMath::Batch::Determinant(r, a, count);
            });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(NuMath::MatrixAPI::NuMat4, Mul_Direct, BM_Single_BinaryOp,
            [](const auto& a, const auto& b) { return NuMath::MatrixAPI::Mul(a, b); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Matrix4x4, Mul, BM_Single_BinaryOp,
            [](const auto& a, const auto& b) { return a * b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Matrix4x4, Determinant, BM_Single_UnaryOp,
            [](const auto& a) { return a.Determinant(); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Matrix4x4, Inverse, BM_Single_UnaryOp,
            [](const auto& a) { return a.Inverse(); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Matrix4x4, Transpose, BM_Single_UnaryOp,
            [](const auto& a) { return a.Transpose(); });
#endif
#endif
    }
}
