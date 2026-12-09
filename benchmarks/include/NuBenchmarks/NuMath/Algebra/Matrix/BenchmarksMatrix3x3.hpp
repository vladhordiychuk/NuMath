// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <NuMath/Algebra/Matrix/Matrix3x3.hpp>

#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    template <>
    inline NuMath::Matrix3x3 MakeTestValue<NuMath::Matrix3x3>(FastRNG& rng)
    {
        return NuMath::Matrix3x3(
            rng.NextFloat() + 2.0f, rng.NextFloat(),        rng.NextFloat(),
            rng.NextFloat(),        rng.NextFloat() + 2.0f, rng.NextFloat(),
            rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat() + 2.0f
        );
    }

    void RegisterMatrix3x3Benchmarks();

} // namespace NuMath::Benchmarks
