// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#include <NuBenchmarks/External/Algebra/Quaternion/RTMBenchmarksQuaternion.hpp>
#include <NuBenchmarks/External/Algebra/Vector/RTMBenchmarksVector3.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>

namespace NuMath::Benchmarks
{
    void RegisterQuaternionBenchmarks_RTM()
    {
#if ENABLE_QUATERNION_BENCHMARKS
#if ENABLE_ARRAY_BENCHMARKS
        // Native SIMD register/array operations (Pure SIMD, no float4f load/store overhead)
        REGISTER_ARRAY_BENCHMARK(RTMSIMDQuat, Mul, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            return RTMSIMDQuat{ rtm::quat_mul(a.q, b.q) };
        });

        REGISTER_ARRAY_BENCHMARK(RTMSIMDQuat, Normalize, BM_Array_UnaryOp, [](const auto& a) {
            return RTMSIMDQuat{ rtm::quat_normalize(a.q) };
        });

        REGISTER_ARRAY_BENCHMARK(RTMSIMDQuat, Slerp, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            return RTMSIMDQuat{ rtm::quat_slerp(a.q, b.q, 0.5f) };
        });

        REGISTER_ARRAY_SCALAR_BENCHMARK(RTMSIMDQuat, Dot, BM_Array_ScalarRet_Op,
            [](const auto& a, const auto& b) {
                return static_cast<float>(rtm::quat_dot(a.q, b.q));
            });

        REGISTER_ARRAY_BENCHMARK(RTMQuat, Mul, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            rtm::quatf qa = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&a));
            rtm::quatf qb = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&b));
            rtm::quatf res = rtm::quat_mul(qa, qb);
            RTMQuat out;
            rtm::quat_store(res, reinterpret_cast<rtm::float4f*>(&out));
            return out;
        });

        REGISTER_ARRAY_BENCHMARK(RTMQuat, Normalize, BM_Array_UnaryOp, [](const auto& a) {
            rtm::quatf qa = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&a));
            rtm::quatf res = rtm::quat_normalize(qa);
            RTMQuat out;
            rtm::quat_store(res, reinterpret_cast<rtm::float4f*>(&out));
            return out;
        });

        REGISTER_ARRAY_BENCHMARK(RTMQuat, Slerp, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            rtm::quatf qa = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&a));
            rtm::quatf qb = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&b));
            rtm::quatf res = rtm::quat_slerp(qa, qb, 0.5f);
            RTMQuat out;
            rtm::quat_store(res, reinterpret_cast<rtm::float4f*>(&out));
            return out;
        });

        REGISTER_ARRAY_SCALAR_BENCHMARK(RTMQuat, Dot, BM_Array_ScalarRet_Op,
            [](const auto& a, const auto& b) {
                rtm::quatf qa = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&a));
                rtm::quatf qb = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&b));
                return static_cast<float>(rtm::quat_dot(qa, qb));
            });

        REGISTER_ARRAY_MIXED_BENCHMARK(RTMQuat, RTMVector3, RotateVector,
            [](const RTMQuat& q, const RTMVector3& v) {
                rtm::quatf qq = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&q));
                rtm::vector4f vv = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&v));
                rtm::vector4f res = rtm::quat_mul_vector3(vv, qq);
                RTMVector3 out;
                rtm::vector_store3(res, reinterpret_cast<rtm::float3f*>(&out));
                return out;
            });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(RTMQuat, Mul, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            rtm::quatf qa = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&a));
            rtm::quatf qb = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&b));
            rtm::quatf res = rtm::quat_mul(qa, qb);
            RTMQuat out;
            rtm::quat_store(res, reinterpret_cast<rtm::float4f*>(&out));
            return out;
        });

        REGISTER_SINGLE_BENCHMARK(RTMQuat, Normalize, BM_Single_UnaryOp, [](const auto& a) {
            rtm::quatf qa = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&a));
            rtm::quatf res = rtm::quat_normalize(qa);
            RTMQuat out;
            rtm::quat_store(res, reinterpret_cast<rtm::float4f*>(&out));
            return out;
        });

        REGISTER_SINGLE_BENCHMARK(RTMQuat, Length, BM_Single_UnaryOp, [](const auto& a) {
            rtm::quatf qa = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&a));
            return static_cast<float>(rtm::quat_length(qa));
        });

        REGISTER_SINGLE_BENCHMARK(RTMQuat, Slerp, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            rtm::quatf qa = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&a));
            rtm::quatf qb = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&b));
            rtm::quatf res = rtm::quat_slerp(qa, qb, 0.5f);
            RTMQuat out;
            rtm::quat_store(res, reinterpret_cast<rtm::float4f*>(&out));
            return out;
        });

        REGISTER_SINGLE_BENCHMARK(RTMQuat, Dot, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            rtm::quatf qa = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&a));
            rtm::quatf qb = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&b));
            return static_cast<float>(rtm::quat_dot(qa, qb));
        });

        REGISTER_SINGLE_MIXED_BENCHMARK(RTMQuat, RTMVector3, RotateVector,
            [](const RTMQuat& q, const RTMVector3& v) {
                rtm::quatf qq = rtm::quat_load(reinterpret_cast<const rtm::float4f*>(&q));
                rtm::vector4f vv = rtm::vector_load3(reinterpret_cast<const rtm::float3f*>(&v));
                rtm::vector4f res = rtm::quat_mul_vector3(vv, qq);
                RTMVector3 out;
                rtm::vector_store3(res, reinterpret_cast<rtm::float3f*>(&out));
                return out;
            });

        // Native SIMD single operations (Pure SIMD, no float4f load/store overhead)
        REGISTER_SINGLE_BENCHMARK(RTMSIMDQuat, Mul, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            return RTMSIMDQuat{ rtm::quat_mul(a.q, b.q) };
        });

        REGISTER_SINGLE_BENCHMARK(RTMSIMDQuat, Normalize, BM_Single_UnaryOp, [](const auto& a) {
            return RTMSIMDQuat{ rtm::quat_normalize(a.q) };
        });

        REGISTER_SINGLE_BENCHMARK(RTMSIMDQuat, Length, BM_Single_UnaryOp, [](const auto& a) {
            return static_cast<float>(rtm::quat_length(a.q));
        });

        REGISTER_SINGLE_BENCHMARK(RTMSIMDQuat, Slerp, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            return RTMSIMDQuat{ rtm::quat_slerp(a.q, b.q, 0.5f) };
        });
#endif
#endif
    }
}
