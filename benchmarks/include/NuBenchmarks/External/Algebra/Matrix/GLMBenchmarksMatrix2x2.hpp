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
    inline glm::mat2 MakeTestValue<glm::mat2>(FastRNG& rng)
    {
        return glm::mat2(
            rng.NextFloat() + 2.0f, rng.NextFloat(),
            rng.NextFloat(),        rng.NextFloat() + 2.0f
        );
    }
    void RegisterMatrix2x2Benchmarks_GLM();

} // namespace NuMath::Benchmarks
