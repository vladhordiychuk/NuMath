// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#include <NuBenchmarks/External/Algebra/Quaternion/DirectXBenchmarksQuaternion.hpp>
#include <NuBenchmarks/External/Algebra/Vector/DirectXBenchmarksVector3.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>

namespace NuMath::Benchmarks
{
    void RegisterQuaternionBenchmarks_DirectX()
    {
#if ENABLE_QUATERNION_BENCHMARKS
#if ENABLE_ARRAY_BENCHMARKS
        // Native SIMD register/array operations (Pure SIMD, no XMFLOAT4 overhead)
        REGISTER_ARRAY_BENCHMARK(DirectXSIMDQuat, Mul, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            return DirectXSIMDQuat{ DirectX::XMQuaternionMultiply(a.v, b.v) };
        });

        REGISTER_ARRAY_BENCHMARK(DirectXSIMDQuat, Normalize, BM_Array_UnaryOp, [](const auto& a) {
            return DirectXSIMDQuat{ DirectX::XMQuaternionNormalize(a.v) };
        });

        REGISTER_ARRAY_BENCHMARK(DirectXSIMDQuat, Slerp, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            return DirectXSIMDQuat{ DirectX::XMQuaternionSlerp(a.v, b.v, 0.5f) };
        });

        REGISTER_ARRAY_BENCHMARK(DirectXQuat, Mul, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR qa = DirectX::XMLoadFloat4(&a);
            DirectX::XMVECTOR qb = DirectX::XMLoadFloat4(&b);
            DirectX::XMVECTOR res = DirectX::XMQuaternionMultiply(qa, qb);
            DirectXQuat out; DirectX::XMStoreFloat4(&out, res); return out;
        });

        REGISTER_ARRAY_BENCHMARK(DirectXQuat, Normalize, BM_Array_UnaryOp, [](const auto& a) {
            DirectX::XMVECTOR qa = DirectX::XMLoadFloat4(&a);
            DirectX::XMVECTOR res = DirectX::XMQuaternionNormalize(qa);
            DirectXQuat out; DirectX::XMStoreFloat4(&out, res); return out;
        });

        REGISTER_ARRAY_BENCHMARK(DirectXQuat, Slerp, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR qa = DirectX::XMLoadFloat4(&a);
            DirectX::XMVECTOR qb = DirectX::XMLoadFloat4(&b);
            DirectX::XMVECTOR res = DirectX::XMQuaternionSlerp(qa, qb, 0.5f);
            DirectXQuat out; DirectX::XMStoreFloat4(&out, res); return out;
        });

        REGISTER_ARRAY_MIXED_BENCHMARK(DirectXQuat, DirectX::XMFLOAT3, RotateVector,
            [](const DirectXQuat& q, const DirectX::XMFLOAT3& v) {
                DirectX::XMVECTOR qq = DirectX::XMLoadFloat4(&q);
                DirectX::XMVECTOR vv = DirectX::XMLoadFloat3(&v);
                DirectX::XMVECTOR res = DirectX::XMVector3Rotate(vv, qq);
                DirectX::XMFLOAT3 out; DirectX::XMStoreFloat3(&out, res); return out;
            });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(DirectXQuat, Mul, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR qa = DirectX::XMLoadFloat4(&a);
            DirectX::XMVECTOR qb = DirectX::XMLoadFloat4(&b);
            DirectX::XMVECTOR res = DirectX::XMQuaternionMultiply(qa, qb);
            DirectXQuat out; DirectX::XMStoreFloat4(&out, res); return out;
        });

        REGISTER_SINGLE_BENCHMARK(DirectXQuat, Normalize, BM_Single_UnaryOp, [](const auto& a) {
            DirectX::XMVECTOR qa = DirectX::XMLoadFloat4(&a);
            DirectX::XMVECTOR res = DirectX::XMQuaternionNormalize(qa);
            DirectXQuat out; DirectX::XMStoreFloat4(&out, res); return out;
        });

        REGISTER_SINGLE_BENCHMARK(DirectXQuat, Length, BM_Single_UnaryOp, [](const auto& a) {
            DirectX::XMVECTOR qa = DirectX::XMLoadFloat4(&a);
            DirectX::XMVECTOR res = DirectX::XMQuaternionLength(qa);
            return DirectX::XMVectorGetX(res);
        });

        REGISTER_SINGLE_BENCHMARK(DirectXQuat, Slerp, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR qa = DirectX::XMLoadFloat4(&a);
            DirectX::XMVECTOR qb = DirectX::XMLoadFloat4(&b);
            DirectX::XMVECTOR res = DirectX::XMQuaternionSlerp(qa, qb, 0.5f);
            DirectXQuat out; DirectX::XMStoreFloat4(&out, res); return out;
        });

        REGISTER_SINGLE_MIXED_BENCHMARK(DirectXQuat, DirectX::XMFLOAT3, RotateVector,
            [](const DirectXQuat& q, const DirectX::XMFLOAT3& v) {
                DirectX::XMVECTOR qq = DirectX::XMLoadFloat4(&q);
                DirectX::XMVECTOR vv = DirectX::XMLoadFloat3(&v);
                DirectX::XMVECTOR res = DirectX::XMVector3Rotate(vv, qq);
                DirectX::XMFLOAT3 out; DirectX::XMStoreFloat3(&out, res); return out;
            });

        // Native SIMD single operations (Pure SIMD, no XMFLOAT4 overhead)
        REGISTER_SINGLE_BENCHMARK(DirectXSIMDQuat, Mul, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            return DirectXSIMDQuat{ DirectX::XMQuaternionMultiply(a.v, b.v) };
        });

        REGISTER_SINGLE_BENCHMARK(DirectXSIMDQuat, Normalize, BM_Single_UnaryOp, [](const auto& a) {
            return DirectXSIMDQuat{ DirectX::XMQuaternionNormalize(a.v) };
        });

        REGISTER_SINGLE_BENCHMARK(DirectXSIMDQuat, Length, BM_Single_UnaryOp, [](const auto& a) {
            return DirectX::XMVectorGetX(DirectX::XMQuaternionLength(a.v));
        });

        REGISTER_SINGLE_BENCHMARK(DirectXSIMDQuat, Slerp, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            return DirectXSIMDQuat{ DirectX::XMQuaternionSlerp(a.v, b.v, 0.5f) };
        });
#endif
#endif
    }
}
