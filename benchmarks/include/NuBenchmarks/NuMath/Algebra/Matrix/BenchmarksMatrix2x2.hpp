// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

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
