// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    template <>
    inline glm::quat MakeTestValue<glm::quat>(FastRNG& rng)
    {
        auto u = MakeRandomUnitQuat(rng);
        glm::quat q;
        q.x = u.x;
        q.y = u.y;
        q.z = u.z;
        q.w = u.w;
        return q;
    }
    void RegisterQuaternionBenchmarks_GLM();

} // namespace NuMath::Benchmarks
