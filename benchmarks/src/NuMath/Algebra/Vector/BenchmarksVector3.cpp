// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#include <NuBenchmarks/NuMath/Algebra/Vector/BenchmarksVector3.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>
#include <NuMath/Batch/Vector/VectorBatch.hpp>

namespace NuMath::Benchmarks
{
    void RegisterVector3Benchmarks()
    {
#if ENABLE_VECTOR_BENCHMARKS
#if ENABLE_BATCH_BENCHMARKS
        REGISTER_BATCH_BENCHMARK(NuMath::Vec3Storage, Add,
            [](auto* r, const auto* a, const auto* b, size_t count) {
                NuMath::Batch::Add(r, a, b, count);
            });

        REGISTER_BATCH_BENCHMARK(NuMath::Vec3Storage, Sub,
            [](auto* r, const auto* a, const auto* b, size_t count) {
                NuMath::Batch::Sub(r, a, b, count);
            });

        REGISTER_BATCH_BENCHMARK(NuMath::Vec3Storage, Mul,
            [](auto* r, const auto* a, const auto* b, size_t count) {
                NuMath::Batch::Mul(r, a, b, count);
            });

        REGISTER_BATCH_BENCHMARK(NuMath::Vec3Storage, Div,
            [](auto* r, const auto* a, const auto* b, size_t count) {
                NuMath::Batch::Div(r, a, b, count);
            });

        REGISTER_BATCH_SCALAR_BENCHMARK(NuMath::Vec3Storage, Dot,
            [](float* r, const auto* a, const auto* b, size_t count) {
                NuMath::Batch::Dot(r, a, b, count);
            });

        REGISTER_BATCH_BENCHMARK(NuMath::Vec3Storage, Cross,
            [](auto* r, const auto* a, const auto* b, size_t count) {
                NuMath::Batch::Cross(r, a, b, count);
            });

        REGISTER_BATCH_UNARY_BENCHMARK(NuMath::Vec3Storage, Normalize,
            [](auto* r, const auto* a, size_t count) {
                NuMath::Batch::Normalize(r, a, count);
            });

        REGISTER_BATCH_UNARY_BENCHMARK(NuMath::Vec3Storage, FastNormalize,
            [](auto* r, const auto* a, size_t count) {
                NuMath::Batch::FastNormalize(r, a, count);
            });
#endif

#if ENABLE_ARRAY_BENCHMARKS
        REGISTER_ARRAY_BENCHMARK(NuMath::Vector3, HeavyMath, BM_Array_BinaryOp,
            [](const NuMath::Vector3& a, const NuMath::Vector3& b) {
                return (a + b).Normalize() * a.Dot(b);
            });

        REGISTER_ARRAY_BENCHMARK(NuMath::Vector3, Add, BM_Array_BinaryOp,
            [](auto& a, auto& b) { return a + b; });

        REGISTER_ARRAY_BENCHMARK(NuMath::Vector3, Sub, BM_Array_BinaryOp,
            [](auto& a, auto& b) { return a - b; });

        REGISTER_ARRAY_BENCHMARK(NuMath::Vector3, Mul, BM_Array_BinaryOp,
            [](auto& a, auto& b) { return a * b; });

        REGISTER_ARRAY_BENCHMARK(NuMath::Vector3, Div, BM_Array_BinaryOp,
            [](auto& a, auto& b) { return a / b; });

        REGISTER_ARRAY_SCALAR_BENCHMARK(NuMath::Vector3, Dot, BM_Array_ScalarRet_Op,
            [](auto& a, auto& b) { return a.Dot(b); });

        REGISTER_ARRAY_BENCHMARK(NuMath::Vector3, Normalize, BM_Array_UnaryOp,
            [](auto& a) { return a.Normalize(); });

        REGISTER_ARRAY_BENCHMARK(NuMath::Vector3, FastNormalize, BM_Array_UnaryOp,
            [](auto& a) { return a.FastNormalize(); });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(NuMath::Vector3, Add, BM_Single_BinaryOp,
            [](auto& a, auto& b) { return a + b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector3, Sub, BM_Single_BinaryOp,
            [](auto& a, auto& b) { return a - b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector3, Mul, BM_Single_BinaryOp,
            [](auto& a, auto& b) { return a * b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector3, Dot, BM_Single_BinaryOp,
            [](auto& a, auto& b) { return a.Dot(b); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector3, Cross, BM_Single_BinaryOp,
            [](auto& a, auto& b) { return a.Cross(b); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector3, Distance, BM_Single_BinaryOp,
            [](auto& a, auto& b) { return a.Distance(b); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector3, AddAssign, BM_Single_AssignOp,
            [](auto& a, const auto& b) { return a += b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector3, SubAssign, BM_Single_AssignOp,
            [](auto& a, const auto& b) { return a -= b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector3, MulAssign, BM_Single_AssignOp,
            [](auto& a, const auto& b) { return a *= b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector3, ScalarMul, BM_Single_ScalarOp,
            [](auto& a, float b) { return a * b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector3, Div, BM_Single_ScalarOp,
            [](auto& a, float b) { return a / b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector3, ScalarMulAssign, BM_Single_ScalarAssignOp,
            [](auto& a, float b) { return a *= b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector3, DivAssign, BM_Single_ScalarAssignOp,
            [](auto& a, float b) { return a /= b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector3, Length, BM_Single_UnaryOp,
            [](auto& a) { return a.Length(); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector3, Normalize, BM_Single_UnaryOp,
            [](auto& a) { return a.Normalize(); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector3, FastNormalize, BM_Single_UnaryOp,
            [](auto& a) { return a.FastNormalize(); });
#endif
#endif
    }
}
