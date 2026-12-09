// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <rtm/matrix4x4f.h>
#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    struct RTMMatrix4x4
    {
        rtm::matrix4x4f m;
    };

    template <>
    inline RTMMatrix4x4 MakeTestValue<RTMMatrix4x4>(FastRNG& rng)
    {
        rtm::vector4f c0 = rtm::vector_set(rng.NextFloat() + 2.0f, rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat());
        rtm::vector4f c1 = rtm::vector_set(rng.NextFloat(),        rng.NextFloat() + 2.0f, rng.NextFloat(),        rng.NextFloat());
        rtm::vector4f c2 = rtm::vector_set(rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat() + 2.0f, rng.NextFloat());
        rtm::vector4f c3 = rtm::vector_set(rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat() + 2.0f);
        return RTMMatrix4x4{ rtm::matrix4x4f{ c0, c1, c2, c3 } };
    }

    void RegisterMatrix4x4Benchmarks_RTM();

} // namespace NuMath::Benchmarks
