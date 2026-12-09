// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <DirectXMath.h>
#include <benchmark/benchmark.h>
#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

namespace NuMath::Benchmarks
{
    template <>
    inline DirectX::XMFLOAT4X4 MakeTestValue<DirectX::XMFLOAT4X4>(FastRNG& rng)
    {
        DirectX::XMFLOAT4X4 m;
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                m.m[i][j] = rng.NextFloat() + (i == j ? 2.0f : 0.0f);
            }
        }
        return m;
    }

    template <>
    inline DirectX::XMMATRIX MakeTestValue<DirectX::XMMATRIX>(FastRNG& rng)
    {
        return DirectX::XMMATRIX(
            rng.NextFloat() + 2.0f, rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat(),
            rng.NextFloat(),        rng.NextFloat() + 2.0f, rng.NextFloat(),        rng.NextFloat(),
            rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat() + 2.0f, rng.NextFloat(),
            rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat() + 2.0f
        );
    }

    void RegisterMatrix4x4Benchmarks_DirectX();

} // namespace NuMath::Benchmarks
