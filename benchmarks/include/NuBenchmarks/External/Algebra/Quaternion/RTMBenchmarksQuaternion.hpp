// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuBenchmarks/Utils/BenchmarksCommon.hpp>

#include <rtm/quatf.h>
#include <benchmark/benchmark.h>

namespace NuMath::Benchmarks
{
    struct RTMQuat : public rtm::float4f
    {
        RTMQuat() = default;
        RTMQuat(float x_, float y_, float z_, float w_)
        {
            x = x_;
            y = y_;
            z = z_;
            w = w_;
        }
    };

    template<>
    inline RTMQuat MakeTestValue<RTMQuat>(FastRNG& rng)
    {
        auto u = MakeRandomUnitQuat(rng);
        return RTMQuat(u.x, u.y, u.z, u.w);
    }

    struct RTMSIMDQuat
    {
        rtm::quatf q;
        operator rtm::quatf() const { return q; }
    };

    template<>
    inline RTMSIMDQuat MakeTestValue<RTMSIMDQuat>(FastRNG& rng)
    {
        auto u = MakeRandomUnitQuat(rng);
        return RTMSIMDQuat{ rtm::quat_set(u.x, u.y, u.z, u.w) };
    }

    void RegisterQuaternionBenchmarks_RTM();

} // namespace NuMath::Benchmarks
