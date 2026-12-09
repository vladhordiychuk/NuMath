// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <NuMath/Algebra/Vector/Vector4.hpp>
#include <NuMath/Batch/Vector/VectorBatch.hpp>
#include <NuMath/Batch/Vector/VectorBatchSoA.hpp>

#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    template <>
    inline Vector4 MakeTestValue<Vector4>(FastRNG& rng)
    {
        return Vector4(rng.NextFloat(), rng.NextFloat(), rng.NextFloat(), rng.NextFloat());
    }

    void RegisterVector4Benchmarks();

} // namespace NuMath::Benchmarks
