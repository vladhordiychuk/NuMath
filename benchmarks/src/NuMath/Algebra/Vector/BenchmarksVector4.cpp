// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#include <NuBenchmarks/NuMath/Algebra/Vector/BenchmarksVector4.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>

namespace NuMath::Benchmarks
{
    void RegisterVector4Benchmarks()
    {
#if ENABLE_VECTOR_BENCHMARKS
#if ENABLE_SOA_BENCHMARKS
        REGISTER_SOA_BENCHMARK(Add,
            [](auto r, auto a, auto b, size_t count) {
                NuMath::Batch::SoA::Add(r, a, b, count);
            });

        REGISTER_SOA_BENCHMARK(Sub,
            [](auto r, auto a, auto b, size_t count) {
                NuMath::Batch::SoA::Sub(r, a, b, count);
            });

        REGISTER_SOA_BENCHMARK(Mul,
            [](auto r, auto a, auto b, size_t count) {
                NuMath::Batch::SoA::Mul(r, a, b, count);
            });

        REGISTER_SOA_SCALAR_BENCHMARK(Dot,
            [](float* r, auto a, auto b, size_t count) {
                NuMath::Batch::SoA::Dot(r, a, b, count);
            });

        benchmark::RegisterBenchmark("Nu_Vec4_AoS_to_SoA_Pack",
            NuMath::Benchmarks::BM_Vec4_AoS_to_SoA_Pack)->Range(BENCH_START, BENCH_END);

        benchmark::RegisterBenchmark("Nu_Vec4_SoA_to_AoS_Unpack",
            NuMath::Benchmarks::BM_Vec4_SoA_to_AoS_Unpack)->Range(BENCH_START, BENCH_END);

        benchmark::RegisterBenchmark("Nu_Vec4_EndToEnd_Pack_Math_Unpack",
            NuMath::Benchmarks::BM_Vec4_EndToEnd_Pack_Math_Unpack)->Range(BENCH_START, BENCH_END);
#endif

#if ENABLE_BATCH_BENCHMARKS
        REGISTER_BATCH_SCALAR_BENCHMARK(NuMath::Vec4Storage, Dot,
            [](float* r, const auto* a, const auto* b, size_t count) {
                NuMath::Batch::Dot(r, a, b, count);
            });

        REGISTER_BATCH_BENCHMARK(NuMath::Vec4Storage, Add,
            [](auto* r, auto* a, auto* b, size_t count) {
                NuMath::Batch::Add(r, a, b, count);
            });

        REGISTER_BATCH_BENCHMARK(NuMath::Vec4Storage, Sub,
            [](auto* r, auto* a, auto* b, size_t count) {
                NuMath::Batch::Sub(r, a, b, count);
            });

        REGISTER_BATCH_BENCHMARK(NuMath::Vec4Storage, Mul,
            [](auto* r, auto* a, auto* b, size_t count) {
                NuMath::Batch::Mul(r, a, b, count);
            });

        REGISTER_BATCH_BENCHMARK(NuMath::Vec4Storage, Div,
            [](auto* r, auto* a, auto* b, size_t count) {
                NuMath::Batch::Div(r, a, b, count);
            });

        REGISTER_BATCH_UNARY_BENCHMARK(NuMath::Vec4Storage, Normalize,
            [](auto* r, const auto* a, size_t count) {
                NuMath::Batch::Normalize(r, a, count);
            });

        REGISTER_BATCH_UNARY_BENCHMARK(NuMath::Vec4Storage, FastNormalize,
            [](auto* r, const auto* a, size_t count) {
                NuMath::Batch::FastNormalize(r, a, count);
            });

        REGISTER_BATCH_BENCHMARK(NuMath::Vec4Storage, HeavyMath,
            [](auto* r, auto* a, auto* b, size_t count)
            {
                auto op = [](const NuMath::Vec4Storage& sa, const NuMath::Vec4Storage& sb, NuMath::Vec4Storage& sr) noexcept {
                    auto va = NuMath::VectorAPI::Load(sa);
                    auto vb = NuMath::VectorAPI::Load(sb);
                    auto vbNorm = NuMath::VectorAPI::Normalize4(vb);
                    auto sum = NuMath::VectorAPI::Add(va, vbNorm);
                    auto dot = NuMath::VectorAPI::Dot4(va, vb);
                    auto dotVec = NuMath::VectorAPI::SetAll(dot);
                    auto res = NuMath::VectorAPI::Mul(sum, dotVec);
                    NuMath::VectorAPI::Store(sr, res);
                };
                size_t i = 0;
                for (; i + 3 < count; i += 4)
                {
                    op(a[i],     b[i],     r[i]);
                    op(a[i + 1], b[i + 1], r[i + 1]);
                    op(a[i + 2], b[i + 2], r[i + 2]);
                    op(a[i + 3], b[i + 3], r[i + 3]);
                }
                for (; i < count; ++i)
                {
                    op(a[i], b[i], r[i]);
                }
            });
#endif

#if ENABLE_ARRAY_BENCHMARKS
        REGISTER_ARRAY_BENCHMARK(NuMath::Vector4, HeavyMath, BM_Array_BinaryOp,
            [](const NuMath::Vector4& a, const NuMath::Vector4& b) {
                NuMath::Vector4 bNorm = b.Normalize();
                NuMath::Vector4 sum = a + bNorm;
                float dot = a.Dot(b);
                return sum * dot;
            });

        REGISTER_ARRAY_BENCHMARK(NuMath::Vector4, Add, BM_Array_BinaryOp,
            [](auto& a, auto& b) { return a + b; });

        REGISTER_ARRAY_BENCHMARK(NuMath::Vector4, Sub, BM_Array_BinaryOp,
            [](auto& a, auto& b) { return a - b; });

        REGISTER_ARRAY_BENCHMARK(NuMath::Vector4, Mul, BM_Array_BinaryOp,
            [](auto& a, auto& b) { return a * b; });

        REGISTER_ARRAY_BENCHMARK(NuMath::Vector4, Div, BM_Array_BinaryOp,
            [](auto& a, auto& b) { return a / b; });

        REGISTER_ARRAY_SCALAR_BENCHMARK(NuMath::Vector4, Dot, BM_Array_ScalarRet_Op,
            [](const auto& a, const auto& b) { return a.Dot(b); });

        REGISTER_ARRAY_BENCHMARK(NuMath::Vector4, Normalize, BM_Array_UnaryOp,
            [](auto& a) { return a.Normalize(); });

        REGISTER_ARRAY_BENCHMARK(NuMath::Vector4, FastNormalize, BM_Array_UnaryOp,
            [](auto& a) { return a.FastNormalize(); });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(NuMath::Vector4, Add, BM_Single_BinaryOp,
            [](auto& a, auto& b) { return a + b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector4, Sub, BM_Single_BinaryOp,
            [](auto& a, auto& b) { return a - b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector4, Mul, BM_Single_BinaryOp,
            [](auto& a, auto& b) { return a * b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector4, Dot, BM_Single_BinaryOp,
            [](auto& a, auto& b) { return a.Dot(b); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector4, Distance, BM_Single_BinaryOp,
            [](auto& a, auto& b) { return a.Distance(b); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector4, AddAssign, BM_Single_AssignOp,
            [](auto& a, const auto& b) { return a += b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector4, SubAssign, BM_Single_AssignOp,
            [](auto& a, const auto& b) { return a -= b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector4, MulAssign, BM_Single_AssignOp,
            [](auto& a, const auto& b) { return a *= b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector4, ScalarMul, BM_Single_ScalarOp,
            [](auto& a, float b) { return a * b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector4, Div, BM_Single_ScalarOp,
            [](auto& a, float b) { return a / b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector4, ScalarMulAssign, BM_Single_ScalarAssignOp,
            [](auto& a, float b) { return a *= b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector4, DivAssign, BM_Single_ScalarAssignOp,
            [](auto& a, float b) { return a /= b; });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector4, Length, BM_Single_UnaryOp,
            [](auto& a) { return a.Length(); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector4, Normalize, BM_Single_UnaryOp,
            [](auto& a) { return a.Normalize(); });

        REGISTER_SINGLE_BENCHMARK(NuMath::Vector4, FastNormalize, BM_Single_UnaryOp,
            [](auto& a) { return a.FastNormalize(); });
#endif
#endif
    }
}
