// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#include <NuBenchmarks/External/Algebra/Vector/DirectXBenchmarksVector3.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>

namespace NuMath::Benchmarks
{
    void RegisterVector3Benchmarks_DirectX()
    {
#if ENABLE_VECTOR_BENCHMARKS
#if ENABLE_ARRAY_BENCHMARKS
        REGISTER_ARRAY_BENCHMARK(DirectX::XMFLOAT3, HeavyMath, BM_Array_BinaryOp, [](const DirectX::XMFLOAT3& a, const DirectX::XMFLOAT3& b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat3(&a);
            DirectX::XMVECTOR vb = DirectX::XMLoadFloat3(&b);
            DirectX::XMVECTOR sumNorm = DirectX::XMVector3Normalize(DirectX::XMVectorAdd(va, vb));
            DirectX::XMVECTOR dot = DirectX::XMVector3Dot(va, vb);
            DirectX::XMVECTOR res = DirectX::XMVectorMultiply(sumNorm, dot);
            DirectX::XMFLOAT3 out; DirectX::XMStoreFloat3(&out, res); return out;
        });

        REGISTER_ARRAY_BENCHMARK(DirectX::XMFLOAT3, Add, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat3(&a);
            DirectX::XMVECTOR vb = DirectX::XMLoadFloat3(&b);
            DirectX::XMVECTOR res = DirectX::XMVectorAdd(va, vb);
            DirectX::XMFLOAT3 out; DirectX::XMStoreFloat3(&out, res); return out;
        });

        REGISTER_ARRAY_BENCHMARK(DirectX::XMFLOAT3, Sub, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat3(&a);
            DirectX::XMVECTOR vb = DirectX::XMLoadFloat3(&b);
            DirectX::XMVECTOR res = DirectX::XMVectorSubtract(va, vb);
            DirectX::XMFLOAT3 out; DirectX::XMStoreFloat3(&out, res); return out;
        });

        REGISTER_ARRAY_BENCHMARK(DirectX::XMFLOAT3, Mul, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat3(&a);
            DirectX::XMVECTOR vb = DirectX::XMLoadFloat3(&b);
            DirectX::XMVECTOR res = DirectX::XMVectorMultiply(va, vb);
            DirectX::XMFLOAT3 out; DirectX::XMStoreFloat3(&out, res); return out;
        });

        REGISTER_ARRAY_SCALAR_BENCHMARK(DirectX::XMFLOAT3, Dot, BM_Array_ScalarRet_Op,
            [](const DirectX::XMFLOAT3& a, const DirectX::XMFLOAT3& b) {
                DirectX::XMVECTOR va = DirectX::XMLoadFloat3(&a);
                DirectX::XMVECTOR vb = DirectX::XMLoadFloat3(&b);
                DirectX::XMVECTOR res = DirectX::XMVector3Dot(va, vb);
                return DirectX::XMVectorGetX(res);
            });

        REGISTER_ARRAY_BENCHMARK(DirectX::XMFLOAT3, Normalize, BM_Array_UnaryOp, [](const auto& a) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat3(&a);
            DirectX::XMVECTOR res = DirectX::XMVector3Normalize(va);
            DirectX::XMFLOAT3 out; DirectX::XMStoreFloat3(&out, res); return out;
        });

        REGISTER_ARRAY_BENCHMARK(DirectX::XMFLOAT3A, Add, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat3A(&a);
            DirectX::XMVECTOR vb = DirectX::XMLoadFloat3A(&b);
            DirectX::XMVECTOR res = DirectX::XMVectorAdd(va, vb);
            DirectX::XMFLOAT3A out; DirectX::XMStoreFloat3A(&out, res); return out;
        });

        REGISTER_ARRAY_BENCHMARK(DirectX::XMFLOAT3A, Mul, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat3A(&a);
            DirectX::XMVECTOR vb = DirectX::XMLoadFloat3A(&b);
            DirectX::XMVECTOR res = DirectX::XMVectorMultiply(va, vb);
            DirectX::XMFLOAT3A out; DirectX::XMStoreFloat3A(&out, res); return out;
        });

        REGISTER_ARRAY_SCALAR_BENCHMARK(DirectX::XMFLOAT3A, Dot, BM_Array_ScalarRet_Op,
            [](const DirectX::XMFLOAT3A& a, const DirectX::XMFLOAT3A& b) {
                DirectX::XMVECTOR va = DirectX::XMLoadFloat3A(&a);
                DirectX::XMVECTOR vb = DirectX::XMLoadFloat3A(&b);
                DirectX::XMVECTOR res = DirectX::XMVector3Dot(va, vb);
                return DirectX::XMVectorGetX(res);
            });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT3, Add, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR res = DirectX::XMVectorAdd(DirectX::XMLoadFloat3(&a), DirectX::XMLoadFloat3(&b));
            DirectX::XMFLOAT3 out; DirectX::XMStoreFloat3(&out, res); return out;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT3, Sub, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR res = DirectX::XMVectorSubtract(DirectX::XMLoadFloat3(&a), DirectX::XMLoadFloat3(&b));
            DirectX::XMFLOAT3 out; DirectX::XMStoreFloat3(&out, res); return out;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT3, Mul, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR res = DirectX::XMVectorMultiply(DirectX::XMLoadFloat3(&a), DirectX::XMLoadFloat3(&b));
            DirectX::XMFLOAT3 out; DirectX::XMStoreFloat3(&out, res); return out;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT3, Dot, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR res = DirectX::XMVector3Dot(DirectX::XMLoadFloat3(&a), DirectX::XMLoadFloat3(&b));
            return DirectX::XMVectorGetX(res);
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT3, Cross, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR res = DirectX::XMVector3Cross(DirectX::XMLoadFloat3(&a), DirectX::XMLoadFloat3(&b));
            DirectX::XMFLOAT3 out; DirectX::XMStoreFloat3(&out, res); return out;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT3, Distance, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR dist = DirectX::XMVector3Length(DirectX::XMVectorSubtract(DirectX::XMLoadFloat3(&a), DirectX::XMLoadFloat3(&b)));
            return DirectX::XMVectorGetX(dist);
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT3, AddAssign, BM_Single_AssignOp, [](auto& a, const auto& b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat3(&a);
            va = DirectX::XMVectorAdd(va, DirectX::XMLoadFloat3(&b));
            DirectX::XMStoreFloat3(&a, va); return a;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT3, SubAssign, BM_Single_AssignOp, [](auto& a, const auto& b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat3(&a);
            va = DirectX::XMVectorSubtract(va, DirectX::XMLoadFloat3(&b));
            DirectX::XMStoreFloat3(&a, va); return a;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT3, MulAssign, BM_Single_AssignOp, [](auto& a, const auto& b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat3(&a);
            va = DirectX::XMVectorMultiply(va, DirectX::XMLoadFloat3(&b));
            DirectX::XMStoreFloat3(&a, va); return a;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT3, ScalarMul, BM_Single_ScalarOp, [](const auto& a, float b) {
            DirectX::XMVECTOR res = DirectX::XMVectorScale(DirectX::XMLoadFloat3(&a), b);
            DirectX::XMFLOAT3 out; DirectX::XMStoreFloat3(&out, res); return out;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT3, Div, BM_Single_ScalarOp, [](const auto& a, float b) {
            DirectX::XMVECTOR res = DirectX::XMVectorScale(DirectX::XMLoadFloat3(&a), 1.0f / b);
            DirectX::XMFLOAT3 out; DirectX::XMStoreFloat3(&out, res); return out;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT3, ScalarMulAssign, BM_Single_ScalarAssignOp, [](auto& a, float b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat3(&a);
            va = DirectX::XMVectorScale(va, b);
            DirectX::XMStoreFloat3(&a, va); return a;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT3, DivAssign, BM_Single_ScalarAssignOp, [](auto& a, float b) {
            DirectX::XMVECTOR va = DirectX::XMLoadFloat3(&a);
            va = DirectX::XMVectorScale(va, 1.0f / b);
            DirectX::XMStoreFloat3(&a, va); return a;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT3, Length, BM_Single_UnaryOp, [](const auto& a) {
            return DirectX::XMVectorGetX(DirectX::XMVector3Length(DirectX::XMLoadFloat3(&a)));
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT3, Normalize, BM_Single_UnaryOp, [](const auto& a) {
            DirectX::XMVECTOR res = DirectX::XMVector3Normalize(DirectX::XMLoadFloat3(&a));
            DirectX::XMFLOAT3 out; DirectX::XMStoreFloat3(&out, res); return out;
        });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT3A, Add, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            DirectX::XMVECTOR res = DirectX::XMVectorAdd(DirectX::XMLoadFloat3A(&a), DirectX::XMLoadFloat3A(&b));
            DirectX::XMFLOAT3A out; DirectX::XMStoreFloat3A(&out, res); return out;
        });
#endif
#endif
    }
}
