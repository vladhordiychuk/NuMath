// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#include <NuBenchmarks/External/Algebra/Matrix/DirectXBenchmarksMatrix4x4.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>

namespace NuMath::Benchmarks
{
    void RegisterMatrix4x4Benchmarks_DirectX()
    {
#if ENABLE_MATRIX_BENCHMARKS
#if ENABLE_ARRAY_BENCHMARKS
        // Native SIMD register/array operations (Pure SIMD, no XMFLOAT4X4 overhead)
        REGISTER_ARRAY_BENCHMARK(DirectX::XMMATRIX, Mul, BM_Array_BinaryOp,
            [](const DirectX::XMMATRIX& a, const DirectX::XMMATRIX& b) {
                return DirectX::XMMatrixMultiply(a, b);
            });

        REGISTER_ARRAY_UNARY_SCALAR_BENCHMARK(DirectX::XMMATRIX, Determinant,
            [](const DirectX::XMMATRIX& a) {
                return DirectX::XMVectorGetX(DirectX::XMMatrixDeterminant(a));
            });

        REGISTER_ARRAY_BENCHMARK(DirectX::XMMATRIX, Transpose, BM_Array_UnaryOp,
            [](const DirectX::XMMATRIX& a) {
                return DirectX::XMMatrixTranspose(a);
            });

        REGISTER_ARRAY_BENCHMARK(DirectX::XMMATRIX, Inverse, BM_Array_UnaryOp,
            [](const DirectX::XMMATRIX& a) {
                DirectX::XMVECTOR det;
                return DirectX::XMMatrixInverse(&det, a);
            });

        REGISTER_ARRAY_BENCHMARK(DirectX::XMFLOAT4X4, Mul, BM_Array_BinaryOp,
            [](const DirectX::XMFLOAT4X4& a, const DirectX::XMFLOAT4X4& b) {
                DirectX::XMMATRIX ma = DirectX::XMLoadFloat4x4(&a);
                DirectX::XMMATRIX mb = DirectX::XMLoadFloat4x4(&b);
                DirectX::XMMATRIX res = DirectX::XMMatrixMultiply(ma, mb);
                DirectX::XMFLOAT4X4 out; DirectX::XMStoreFloat4x4(&out, res); return out;
            });

        REGISTER_ARRAY_UNARY_SCALAR_BENCHMARK(DirectX::XMFLOAT4X4, Determinant,
            [](const DirectX::XMFLOAT4X4& a) {
                DirectX::XMMATRIX ma = DirectX::XMLoadFloat4x4(&a);
                return DirectX::XMVectorGetX(DirectX::XMMatrixDeterminant(ma));
            });

        REGISTER_ARRAY_BENCHMARK(DirectX::XMFLOAT4X4, Transpose, BM_Array_UnaryOp,
            [](const DirectX::XMFLOAT4X4& a) {
                DirectX::XMMATRIX ma = DirectX::XMLoadFloat4x4(&a);
                DirectX::XMMATRIX res = DirectX::XMMatrixTranspose(ma);
                DirectX::XMFLOAT4X4 out; DirectX::XMStoreFloat4x4(&out, res); return out;
            });

        REGISTER_ARRAY_BENCHMARK(DirectX::XMFLOAT4X4, Inverse, BM_Array_UnaryOp,
            [](const DirectX::XMFLOAT4X4& a) {
                DirectX::XMMATRIX ma = DirectX::XMLoadFloat4x4(&a);
                DirectX::XMVECTOR det;
                DirectX::XMMATRIX res = DirectX::XMMatrixInverse(&det, ma);
                DirectX::XMFLOAT4X4 out; DirectX::XMStoreFloat4x4(&out, res); return out;
            });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT4X4, Mul, BM_Single_BinaryOp,
            [](const DirectX::XMFLOAT4X4& a, const DirectX::XMFLOAT4X4& b) {
                DirectX::XMMATRIX res = DirectX::XMMatrixMultiply(
                    DirectX::XMLoadFloat4x4(&a), DirectX::XMLoadFloat4x4(&b));
                DirectX::XMFLOAT4X4 out; DirectX::XMStoreFloat4x4(&out, res); return out;
            });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMFLOAT4X4, Inverse, BM_Single_UnaryOp,
            [](const DirectX::XMFLOAT4X4& a) {
                DirectX::XMVECTOR det;
                DirectX::XMMATRIX res = DirectX::XMMatrixInverse(&det, DirectX::XMLoadFloat4x4(&a));
                DirectX::XMFLOAT4X4 out; DirectX::XMStoreFloat4x4(&out, res); return out;
            });

        // Native SIMD single operations (Pure SIMD, no XMFLOAT4X4 overhead)
        REGISTER_SINGLE_BENCHMARK(DirectX::XMMATRIX, Mul, BM_Single_BinaryOp,
            [](const DirectX::XMMATRIX& a, const DirectX::XMMATRIX& b) {
                return DirectX::XMMatrixMultiply(a, b);
            });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMMATRIX, Determinant, BM_Single_UnaryOp,
            [](const DirectX::XMMATRIX& a) {
                return DirectX::XMVectorGetX(DirectX::XMMatrixDeterminant(a));
            });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMMATRIX, Transpose, BM_Single_UnaryOp,
            [](const DirectX::XMMATRIX& a) {
                return DirectX::XMMatrixTranspose(a);
            });

        REGISTER_SINGLE_BENCHMARK(DirectX::XMMATRIX, Inverse, BM_Single_UnaryOp,
            [](const DirectX::XMMATRIX& a) {
                DirectX::XMVECTOR det;
                return DirectX::XMMatrixInverse(&det, a);
            });
#endif
#endif
    }
}
