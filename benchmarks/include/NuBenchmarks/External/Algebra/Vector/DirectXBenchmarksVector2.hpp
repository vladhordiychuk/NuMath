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
    inline DirectX::XMFLOAT2 MakeTestValue<DirectX::XMFLOAT2>(FastRNG& rng)
    {
        return DirectX::XMFLOAT2(
            rng.NextFloat(),
            rng.NextFloat()
        );
    }

    void RegisterVector2Benchmarks_DirectX();

} // namespace NuMath::Benchmarks
