// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#include <NuBenchmarks/External/Algebra/Vector/RTMBenchmarksVector3.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>

namespace NuMath::Benchmarks
{
    void RegisterVector3Benchmarks_RTM()
    {
#if ENABLE_VECTOR_BENCHMARKS
#if ENABLE_ARRAY_BENCHMARKS
        REGISTER_ARRAY_BENCHMARK(RTMVector3, HeavyMath, BM_Array_BinaryOp, [](const RTMVector3& a, const RTMVector3& b) {
            rtm::vector4f va = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&a));
            rtm::vector4f vb = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&b));
            rtm::vector4f sumNorm = rtm::vector_normalize3(rtm::vector_add(va, vb));
            rtm::vector4f dot = rtm::vector_dot3_as_vector(va, vb);
            rtm::vector4f res = rtm::vector_mul(sumNorm, dot);
            RTMVector3 out;
            rtm::vector_store3(res, reinterpret_cast<rtm::float3f*>(&out));
            return out;
        });

        REGISTER_ARRAY_BENCHMARK(RTMVector3, Add, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f va = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&a));
            rtm::vector4f vb = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&b));
            rtm::vector4f res = rtm::vector_add(va, vb);
            RTMVector3 out;
            rtm::vector_store3(res, reinterpret_cast<rtm::float3f*>(&out));
            return out;
        });

        REGISTER_ARRAY_BENCHMARK(RTMVector3, Sub, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f va = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&a));
            rtm::vector4f vb = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&b));
            rtm::vector4f res = rtm::vector_sub(va, vb);
            RTMVector3 out;
            rtm::vector_store3(res, reinterpret_cast<rtm::float3f*>(&out));
            return out;
        });

        REGISTER_ARRAY_BENCHMARK(RTMVector3, Mul, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f va = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&a));
            rtm::vector4f vb = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&b));
            rtm::vector4f res = rtm::vector_mul(va, vb);
            RTMVector3 out;
            rtm::vector_store3(res, reinterpret_cast<rtm::float3f*>(&out));
            return out;
        });

        REGISTER_ARRAY_SCALAR_BENCHMARK(RTMVector3, Dot, BM_Array_ScalarRet_Op,
            [](const RTMVector3& a, const RTMVector3& b) {
                rtm::vector4f va = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&a));
                rtm::vector4f vb = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&b));
                return static_cast<float>(rtm::vector_dot3(va, vb));
            });

        REGISTER_ARRAY_BENCHMARK(RTMVector3, Normalize, BM_Array_UnaryOp, [](const auto& a) {
            rtm::vector4f va = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&a));
            rtm::vector4f res = rtm::vector_normalize3(va);
            RTMVector3 out;
            rtm::vector_store3(res, reinterpret_cast<rtm::float3f*>(&out));
            return out;
        });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(RTMVector3, Add, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f res = rtm::vector_add(
                rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&a)),
                rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&b))
            );
            RTMVector3 out;
            rtm::vector_store3(res, reinterpret_cast<rtm::float3f*>(&out));
            return out;
        });

        REGISTER_SINGLE_BENCHMARK(RTMVector3, Sub, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f res = rtm::vector_sub(
                rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&a)),
                rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&b))
            );
            RTMVector3 out;
            rtm::vector_store3(res, reinterpret_cast<rtm::float3f*>(&out));
            return out;
        });

        REGISTER_SINGLE_BENCHMARK(RTMVector3, Mul, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f res = rtm::vector_mul(
                rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&a)),
                rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&b))
            );
            RTMVector3 out;
            rtm::vector_store3(res, reinterpret_cast<rtm::float3f*>(&out));
            return out;
        });

        REGISTER_SINGLE_BENCHMARK(RTMVector3, Dot, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f va = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&a));
            rtm::vector4f vb = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&b));
            return static_cast<float>(rtm::vector_dot3(va, vb));
        });

        REGISTER_SINGLE_BENCHMARK(RTMVector3, Distance, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f va = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&a));
            rtm::vector4f vb = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&b));
            return static_cast<float>(rtm::vector_distance3(va, vb));
        });

        REGISTER_SINGLE_BENCHMARK(RTMVector3, Normalize, BM_Single_UnaryOp, [](const auto& a) {
            rtm::vector4f va = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&a));
            rtm::vector4f res = rtm::vector_normalize3(va);
            RTMVector3 out;
            rtm::vector_store3(res, reinterpret_cast<rtm::float3f*>(&out));
            return out;
        });
#endif
#endif
    }
}
