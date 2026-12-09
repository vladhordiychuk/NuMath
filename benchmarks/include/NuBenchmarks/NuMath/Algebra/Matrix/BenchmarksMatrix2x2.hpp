// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <NuMath/Algebra/Matrix/Matrix2x2.hpp>

#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    template <>
    inline Matrix2x2 MakeTestValue<Matrix2x2>(FastRNG& rng)
    {
        return Matrix2x2(
            rng.NextFloat() + 2.0f, rng.NextFloat(),
            rng.NextFloat(),        rng.NextFloat() + 2.0f
        );
    }
    void RegisterMatrix2x2Benchmarks();

} // namespace NuMath::Benchmarks
