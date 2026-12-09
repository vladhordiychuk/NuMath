// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <NuMath/Algebra/Quaternion/Quaternion.hpp>
#include <NuMath/Algebra/Vector/Vector3.hpp>

#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    template <>
    inline Quaternion MakeTestValue<Quaternion>(FastRNG& rng)
    {
        auto q = MakeRandomUnitQuat(rng);
        return Quaternion(q.x, q.y, q.z, q.w);
    }

    void RegisterQuaternionBenchmarks();

} // namespace NuMath::Benchmarks
