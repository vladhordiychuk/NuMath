// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <rtm/vector4f.h>
#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    struct RTMVector3 : public rtm::float3f
    {
        RTMVector3() = default;
        RTMVector3(float x_, float y_, float z_)
        {
            x = x_;
            y = y_;
            z = z_;
        }
    };

    template<>
    inline RTMVector3 MakeTestValue<RTMVector3>(FastRNG& rng)
    {
        return RTMVector3(
            rng.NextFloat(),
            rng.NextFloat(),
            rng.NextFloat()
        );
    }

    void RegisterVector3Benchmarks_RTM();

} // namespace NuMath::Benchmarks
