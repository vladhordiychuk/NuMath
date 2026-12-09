// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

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
