// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <glm/glm.hpp>
#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    template <>
    inline glm::mat4 MakeTestValue<glm::mat4>(FastRNG& rng)
    {
        return glm::mat4(
            rng.NextFloat() + 2.0f, rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat(),
            rng.NextFloat(),        rng.NextFloat() + 2.0f, rng.NextFloat(),        rng.NextFloat(),
            rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat() + 2.0f, rng.NextFloat(),
            rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat() + 2.0f
        );
    }

    void RegisterMatrix4x4Benchmarks_GLM();

} // namespace NuMath::Benchmarks
