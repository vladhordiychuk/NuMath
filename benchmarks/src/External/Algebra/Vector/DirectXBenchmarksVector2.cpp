// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#include <NuBenchmarks/External/Algebra/Vector/DirectXBenchmarksVector2.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>

namespace NuMath::Benchmarks
{
    void RegisterVector2Benchmarks_DirectX()
    {
#if ENABLE_VECTOR_BENCHMARKS
#if ENABLE_ARRAY_BENCHMARKS
        REGISTER_ARRAY_SCALAR_BENCHMARK(DirectX::XMFLOAT2, Dot, BM_Array_ScalarRet_Op,
            [](const DirectX::XMFLOAT2& a, const DirectX::XMFLOAT2& b) {
                DirectX::XMVECTOR va = DirectX::XMLoadFloat2(&a);
                DirectX::XMVECTOR vb = DirectX::XMLoadFloat2(&b);
                DirectX::XMVECTOR res = DirectX::XMVector2Dot(va, vb);
                return DirectX::XMVectorGetX(res);
            });

        REGISTER_ARRAY_BENCHMARK(DirectX::XMFLOAT2, Add, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat2(&a);
            DirectX::XMVECTOR vb = DirectX::XMLoadFloat2(&b);
            DirectX::XMVECTOR res = DirectX::XMVectorAdd(va, vb);
            DirectX::XMFLOAT2 out; DirectX::XMStoreFloat2(&out, res); return out;
        });

        REGISTER_ARRAY_BENCHMARK(DirectX::XMFLOAT2, Sub, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat2(&a);
            DirectX::XMVECTOR vb = DirectX::XMLoadFloat2(&b);
            DirectX::XMVECTOR res = DirectX::XMVectorSubtract(va, vb);
            DirectX::XMFLOAT2 out; DirectX::XMStoreFloat2(&out, res); return out;
        });

        REGISTER_ARRAY_BENCHMARK(DirectX::XMFLOAT2, Mul, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat2(&a);
            DirectX::XMVECTOR vb = DirectX::XMLoadFloat2(&b);
            DirectX::XMVECTOR res = DirectX::XMVectorMultiply(va, vb);
            DirectX::XMFLOAT2 out; DirectX::XMStoreFloat2(&out, res); return out;
        });

        REGISTER_ARRAY_BENCHMARK(DirectX::XMFLOAT2, Normalize, BM_Array_UnaryOp, [](const auto& a) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat2(&a);
            DirectX::XMVECTOR res = DirectX::XMVector2Normalize(va);
            DirectX::XMFLOAT2 out; DirectX::XMStoreFloat2(&out, res); return out;
        });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT2, Add, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR res = DirectX::XMVectorAdd(DirectX::XMLoadFloat2(&a), DirectX::XMLoadFloat2(&b));
            DirectX::XMFLOAT2 out; DirectX::XMStoreFloat2(&out, res); return out;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT2, Sub, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR res = DirectX::XMVectorSubtract(DirectX::XMLoadFloat2(&a), DirectX::XMLoadFloat2(&b));
            DirectX::XMFLOAT2 out; DirectX::XMStoreFloat2(&out, res); return out;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT2, Mul, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR res = DirectX::XMVectorMultiply(DirectX::XMLoadFloat2(&a), DirectX::XMLoadFloat2(&b));
            DirectX::XMFLOAT2 out; DirectX::XMStoreFloat2(&out, res); return out;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT2, Dot, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR res = DirectX::XMVector2Dot(DirectX::XMLoadFloat2(&a), DirectX::XMLoadFloat2(&b));
            return DirectX::XMVectorGetX(res);
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT2, Distance, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR dist = DirectX::XMVector2Length(DirectX::XMVectorSubtract(DirectX::XMLoadFloat2(&a), DirectX::XMLoadFloat2(&b)));
            return DirectX::XMVectorGetX(dist);
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT2, AddAssign, BM_Single_AssignOp, [](auto& a, const auto& b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat2(&a);
            va = DirectX::XMVectorAdd(va, DirectX::XMLoadFloat2(&b));
            DirectX::XMStoreFloat2(&a, va); return a;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT2, SubAssign, BM_Single_AssignOp, [](auto& a, const auto& b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat2(&a);
            va = DirectX::XMVectorSubtract(va, DirectX::XMLoadFloat2(&b));
            DirectX::XMStoreFloat2(&a, va); return a;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT2, MulAssign, BM_Single_AssignOp, [](auto& a, const auto& b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat2(&a);
            va = DirectX::XMVectorMultiply(va, DirectX::XMLoadFloat2(&b));
            DirectX::XMStoreFloat2(&a, va); return a;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT2, ScalarMul, BM_Single_ScalarOp, [](const auto& a, float b) {
            DirectX::XMVECTOR res = DirectX::XMVectorScale(DirectX::XMLoadFloat2(&a), b);
            DirectX::XMFLOAT2 out; DirectX::XMStoreFloat2(&out, res); return out;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT2, Div, BM_Single_ScalarOp, [](const auto& a, float b) {
            DirectX::XMVECTOR res = DirectX::XMVectorScale(DirectX::XMLoadFloat2(&a), 1.0f / b);
            DirectX::XMFLOAT2 out; DirectX::XMStoreFloat2(&out, res); return out;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT2, ScalarMulAssign, BM_Single_ScalarAssignOp, [](auto& a, float b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat2(&a);
            va = DirectX::XMVectorScale(va, b);
            DirectX::XMStoreFloat2(&a, va); return a;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT2, DivAssign, BM_Single_ScalarAssignOp, [](auto& a, float b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat2(&a);
            va = DirectX::XMVectorScale(va, 1.0f / b);
            DirectX::XMStoreFloat2(&a, va); return a;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT2, Length, BM_Single_UnaryOp, [](const auto& a) {
            return DirectX::XMVectorGetX(DirectX::XMVector2Length(DirectX::XMLoadFloat2(&a)));
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT2, Normalize, BM_Single_UnaryOp, [](const auto& a) {
            DirectX::XMVECTOR res = DirectX::XMVector2Normalize(DirectX::XMLoadFloat2(&a));
            DirectX::XMFLOAT2 out; DirectX::XMStoreFloat2(&out, res); return out;
        });
#endif
#endif
    }
}
