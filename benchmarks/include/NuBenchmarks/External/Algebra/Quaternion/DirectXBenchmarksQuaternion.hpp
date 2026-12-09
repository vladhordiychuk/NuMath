// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <DirectXMath.h>
#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    struct DirectXQuat : public DirectX::XMFLOAT4
    {
        using DirectX::XMFLOAT4::XMFLOAT4;
    };

    template<>
    inline DirectXQuat MakeTestValue<DirectXQuat>(FastRNG& rng)
    {
        auto u = MakeRandomUnitQuat(rng);
        return DirectXQuat(u.x, u.y, u.z, u.w);
    }

    struct DirectXSIMDQuat
    {
        DirectX::XMVECTOR v;
        operator DirectX::XMVECTOR() const { return v; }
    };

    template<>
    inline DirectXSIMDQuat MakeTestValue<DirectXSIMDQuat>(FastRNG& rng)
    {
        auto u = MakeRandomUnitQuat(rng);
        return DirectXSIMDQuat{ DirectX::XMVectorSet(u.x, u.y, u.z, u.w) };
    }

    void RegisterQuaternionBenchmarks_DirectX();

} // namespace NuMath::Benchmarks
