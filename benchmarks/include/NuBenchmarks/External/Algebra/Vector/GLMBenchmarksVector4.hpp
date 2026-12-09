// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <glm/glm.hpp>
#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    template<>
    inline glm::vec4 MakeTestValue<glm::vec4>(FastRNG& rng)
    {
        return glm::vec4(rng.NextFloat(), rng.NextFloat(), rng.NextFloat(), rng.NextFloat());
    }

    void RegisterVector4Benchmarks_GLM();

} // namespace NuMath::Benchmarks
