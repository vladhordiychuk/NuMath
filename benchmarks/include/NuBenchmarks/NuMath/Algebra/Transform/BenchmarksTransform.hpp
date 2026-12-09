// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <NuMath/Algebra/Transform/Transform.hpp>
#include <NuMath/Algebra/Vector/Vector3.hpp>

#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    template <>
    inline Transform MakeTestValue<Transform>(FastRNG& rng)
    {
        (void)rng;
        return Transform(Vector3(10.0f, 20.0f, 30.0f),
                         Quaternion::FromAxisAngle(Vector3(0.267261f, 0.534522f, 0.801784f), 0.785398f),
                         Vector3(2.0f, 3.0f, 4.0f)
        );
    }

    void RegisterTransformBenchmarks();

} // namespace NuMath::Benchmarks
