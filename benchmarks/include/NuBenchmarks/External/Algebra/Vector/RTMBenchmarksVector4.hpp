// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <rtm/vector4f.h>
#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    struct RTMVector4 : public rtm::float4f
    {
        RTMVector4() = default;
        RTMVector4(float x_, float y_, float z_, float w_)
        {
            x = x_;
            y = y_;
            z = z_;
            w = w_;
        }
    };

    template<>
    inline RTMVector4 MakeTestValue<RTMVector4>(FastRNG& rng)
    {
        return RTMVector4(
            rng.NextFloat(),
            rng.NextFloat(),
            rng.NextFloat(),
            rng.NextFloat()
        );
    }

    void RegisterVector4Benchmarks_RTM();

} // namespace NuMath::Benchmarks
