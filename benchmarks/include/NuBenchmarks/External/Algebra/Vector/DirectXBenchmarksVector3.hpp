// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <DirectXMath.h>
#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    template<>
    inline DirectX::XMFLOAT3 MakeTestValue<DirectX::XMFLOAT3>(FastRNG& rng)
    {
        return DirectX::XMFLOAT3(
            rng.NextFloat(),
            rng.NextFloat(),
            rng.NextFloat()
        );
    }

    template<>
    inline DirectX::XMFLOAT3A MakeTestValue<DirectX::XMFLOAT3A>(FastRNG& rng)
    {
        return DirectX::XMFLOAT3A(
            rng.NextFloat(),
            rng.NextFloat(),
            rng.NextFloat()
        );
    }

    void RegisterVector3Benchmarks_DirectX();

} // namespace NuMath::Benchmarks
