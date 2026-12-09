// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <NuMath/Algebra/Vector/Vector2.hpp>

#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    template <>
    inline Vector2 MakeTestValue<Vector2>(FastRNG& rng)
    {
        return Vector2(rng.NextFloat(), rng.NextFloat());
    }

    void RegisterVector2Benchmarks();

} // namespace NuMath::Benchmarks

