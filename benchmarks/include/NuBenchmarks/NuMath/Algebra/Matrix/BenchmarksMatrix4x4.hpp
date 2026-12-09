// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <NuMath/Algebra/Matrix/Matrix4x4.hpp>

#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    template <>
    inline NuMath::Matrix4x4 MakeTestValue<NuMath::Matrix4x4>(FastRNG& rng)
    {
        return NuMath::Matrix4x4(
            rng.NextFloat() + 2.0f, rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat(),
            rng.NextFloat(),        rng.NextFloat() + 2.0f, rng.NextFloat(),        rng.NextFloat(),
            rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat() + 2.0f, rng.NextFloat(),
            rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat() + 2.0f
        );
    }

    template <>
    inline NuMath::MatrixAPI::NuMat4 MakeTestValue<NuMath::MatrixAPI::NuMat4>(FastRNG& rng)
    {
        return MakeTestValue<NuMath::Matrix4x4>(rng).SimdData();
    }

    template <>
    inline NuMath::Mat4Storage MakeTestValue<NuMath::Mat4Storage>(FastRNG& rng)
    {
        return NuMath::Mat4Storage{
            NuMath::Vec4Storage{ rng.NextFloat() + 2.0f, rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat() },
            NuMath::Vec4Storage{ rng.NextFloat(),        rng.NextFloat() + 2.0f, rng.NextFloat(),        rng.NextFloat() },
            NuMath::Vec4Storage{ rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat() + 2.0f, rng.NextFloat() },
            NuMath::Vec4Storage{ rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat() + 2.0f }
        };
    }

    void RegisterMatrix4x4Benchmarks();

} // namespace NuMath::Benchmarks
