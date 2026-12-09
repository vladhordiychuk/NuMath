// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <glm/glm.hpp>
#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    template<>
    inline glm::vec2 MakeTestValue<glm::vec2>(FastRNG& rng)
    {
        return glm::vec2(rng.NextFloat(), rng.NextFloat());
    }

    void RegisterVector2Benchmarks_GLM();

} // namespace NuMath::Benchmarks
