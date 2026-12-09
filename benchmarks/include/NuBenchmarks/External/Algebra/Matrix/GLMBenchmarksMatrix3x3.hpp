// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <glm/glm.hpp>
#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    template <>
    inline glm::mat3 MakeTestValue<glm::mat3>(FastRNG& rng)
    {
        return glm::mat3(
            rng.NextFloat() + 2.0f, rng.NextFloat(),        rng.NextFloat(),
            rng.NextFloat(),        rng.NextFloat() + 2.0f, rng.NextFloat(),
            rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat() + 2.0f
        );
    }
    void RegisterMatrix3x3Benchmarks_GLM();

} // namespace NuMath::Benchmarks
