// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Algebra/Vector/VectorAPI.hpp>
#include <NuMath/Core/StorageTypes.hpp>
#include <NuMath/Algebra/Vector/Vector3.hpp>
#include <NuMath/Batch/Vector/VectorBatchSoA.hpp>

#include <benchmark/benchmark.h>
#include <glm/glm.hpp>

#include <vector>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <memory>

#include <random>

namespace NuMath::Benchmarks
{
    struct FastRNG
    {
        uint32_t state = 0x811C9DC5;
        inline float NextFloat()
        {
            state ^= state << 13;
            state ^= state >> 17;
            state ^= state << 5;

            return 0.1f + static_cast<float>(state) * 2.3283064365386963e-10f;
        }
    };

    struct AlignedFloatBuffer
    {
        float* ptr = nullptr;
        explicit AlignedFloatBuffer(size_t count)
        {
            size_t bytes = ((count * sizeof(float) + 31) / 32) * 32;
            ptr = static_cast<float*>(_aligned_malloc(bytes, 32));
            if (ptr) std::memset(ptr, 0, bytes);
        }
        ~AlignedFloatBuffer()
        {
            if (ptr) _aligned_free(ptr);
        }
        AlignedFloatBuffer(const AlignedFloatBuffer&) = delete;
        AlignedFloatBuffer& operator=(const AlignedFloatBuffer&) = delete;
        float* data() noexcept { return ptr; }
        const float* data() const noexcept { return ptr; }
        float& operator[](size_t i) noexcept { return ptr[i]; }
    };

    struct UnitQuatComponents
    {
        float x, y, z, w;
    };

    inline UnitQuatComponents MakeRandomUnitQuat(FastRNG& rng)
    {
        float u1 = rng.NextFloat() - 0.1f;
        float u2 = rng.NextFloat() - 0.1f;
        float u3 = rng.NextFloat() - 0.1f;
        if (u1 <= 0.0f) u1 = 0.0001f;
        if (u1 >= 1.0f) u1 = 0.9999f;

        float sqrt1MinusU1 = std::sqrt(1.0f - u1);
        float sqrtU1 = std::sqrt(u1);
        constexpr float twoPi = 6.28318530717958647692f;
        float theta1 = twoPi * u2;
        float theta2 = twoPi * u3;

        return {
            sqrt1MinusU1 * std::sin(theta1),
            sqrt1MinusU1 * std::cos(theta1),
            sqrtU1 * std::sin(theta2),
            sqrtU1 * std::cos(theta2)
        };
    }

    template <typename T>
    inline T MakeTestValue(FastRNG& rng);

    template <>
    inline NuMath::Vec4Storage MakeTestValue<NuMath::Vec4Storage>(FastRNG& rng) {
        return { rng.NextFloat(), rng.NextFloat(), rng.NextFloat(), rng.NextFloat() };
    }

    template <>
    inline NuMath::Vec3Storage MakeTestValue<NuMath::Vec3Storage>(FastRNG& rng) {
        return { rng.NextFloat(), rng.NextFloat(), rng.NextFloat() };
    }

    template <>
    inline NuMath::Vec2Storage MakeTestValue<NuMath::Vec2Storage>(FastRNG& rng) {
        return { rng.NextFloat(), rng.NextFloat() };
    }

    template <>
    inline NuMath::Mat2Storage MakeTestValue<NuMath::Mat2Storage>(FastRNG& rng) {
        return NuMath::Mat2Storage{
            NuMath::Vec2Storage{ rng.NextFloat() + 2.0f, rng.NextFloat() },
            NuMath::Vec2Storage{ rng.NextFloat(),        rng.NextFloat() + 2.0f }
        };
    }

    template <>
    inline NuMath::Mat3Storage MakeTestValue<NuMath::Mat3Storage>(FastRNG& rng) {
        return NuMath::Mat3Storage{
            NuMath::Vec3Storage{ rng.NextFloat() + 2.0f, rng.NextFloat(),        rng.NextFloat() },
            NuMath::Vec3Storage{ rng.NextFloat(),        rng.NextFloat() + 2.0f, rng.NextFloat() },
            NuMath::Vec3Storage{ rng.NextFloat(),        rng.NextFloat(),        rng.NextFloat() + 2.0f }
        };
    }

    template <>
    inline NuMath::Vector3 MakeTestValue<NuMath::Vector3>(FastRNG& rng) {
        return NuMath::Vector3(rng.NextFloat(), rng.NextFloat(), rng.NextFloat());
    }

    template <>
    inline glm::vec3 MakeTestValue<glm::vec3>(FastRNG& rng) {
        return glm::vec3(rng.NextFloat(), rng.NextFloat(), rng.NextFloat());
    }

    template <>
    inline __m128 MakeTestValue<__m128>(FastRNG& rng) {
        return _mm_set_ps(rng.NextFloat(), rng.NextFloat(), rng.NextFloat(), rng.NextFloat());
    }

    inline void ReportThroughput(benchmark::State& state, size_t count, size_t bytesPerOp) {
        state.SetItemsProcessed(state.iterations() * count);
        state.SetBytesProcessed(state.iterations() * count * bytesPerOp);
    }

    // =========================================================================
    // SoA Benchmarks (32-byte aligned per stream)
    // =========================================================================

    template <typename SoAFunc>
    void BM_SoA_Op(benchmark::State& state, SoAFunc func)
    {
        const size_t count = state.range(0);
        FastRNG rng;

        AlignedFloatBuffer storage(count * 8);
        AlignedFloatBuffer results(count * 4);

        for (size_t i = 0; i < count * 8; ++i) storage[i] = rng.NextFloat();

        float* ax = storage.data() + count * 0; float* ay = storage.data() + count * 1;
        float* az = storage.data() + count * 2; float* aw = storage.data() + count * 3;
        float* bx = storage.data() + count * 4; float* by = storage.data() + count * 5;
        float* bz = storage.data() + count * 6; float* bw = storage.data() + count * 7;

        float* rx = results.data() + count * 0; float* ry = results.data() + count * 1;
        float* rz = results.data() + count * 2; float* rw = results.data() + count * 3;

        NuMath::SoAVec4Const viewA = { ax, ay, az, aw };
        NuMath::SoAVec4Const viewB = { bx, by, bz, bw };
        NuMath::SoAVec4 viewR = { rx, ry, rz, rw };

        for (auto _ : state)
        {
            func(viewR, viewA, viewB, count);
            benchmark::DoNotOptimize(results.data());
            benchmark::ClobberMemory();
        }
        ReportThroughput(state, count, 16 * 3);
    }

    template <typename SoAFunc>
    void BM_SoA_ScalarRet_Op(benchmark::State& state, SoAFunc func)
    {
        const size_t count = state.range(0);
        FastRNG rng;
        AlignedFloatBuffer storage(count * 8);
        AlignedFloatBuffer results(count);

        for (size_t i = 0; i < count * 8; ++i) storage[i] = rng.NextFloat();

        float* ax = storage.data();              float* ay = storage.data() + count;
        float* az = storage.data() + count * 2;  float* aw = storage.data() + count * 3;
        float* bx = storage.data() + count * 4;  float* by = storage.data() + count * 5;
        float* bz = storage.data() + count * 6;  float* bw = storage.data() + count * 7;

        NuMath::SoAVec4Const viewA = { ax, ay, az, aw };
        NuMath::SoAVec4Const viewB = { bx, by, bz, bw };

        for (auto _ : state) {
            func(results.data(), viewA, viewB, count);
            benchmark::DoNotOptimize(results.data());
            benchmark::ClobberMemory();
        }
        ReportThroughput(state, count, 36);
    }

    // =========================================================================
    // AoS <-> SoA Conversion (Overhead Isolation)
    // =========================================================================

    inline void BM_Vec4_AoS_to_SoA_Pack(benchmark::State& state)
    {
        const size_t count = state.range(0);
        FastRNG rng;
        std::vector<NuMath::Vec4Storage> aos(count);
        for (auto& v : aos) v = MakeTestValue<NuMath::Vec4Storage>(rng);

        AlignedFloatBuffer sx(count), sy(count), sz(count), sw(count);
        NuMath::SoAVec4 dst = { sx.data(), sy.data(), sz.data(), sw.data() };

        for (auto _ : state)
        {
            NuMath::Batch::SoA::Pack(dst, aos.data(), count);
            benchmark::ClobberMemory();
        }
        ReportThroughput(state, count, sizeof(NuMath::Vec4Storage) + 4 * sizeof(float));
    }

    inline void BM_Vec4_SoA_to_AoS_Unpack(benchmark::State& state)
    {
        const size_t count = state.range(0);
        FastRNG rng;
        AlignedFloatBuffer sx(count), sy(count), sz(count), sw(count);
        for (size_t i = 0; i < count; ++i) {
            sx[i] = rng.NextFloat(); sy[i] = rng.NextFloat();
            sz[i] = rng.NextFloat(); sw[i] = rng.NextFloat();
        }
        NuMath::SoAVec4Const src = { sx.data(), sy.data(), sz.data(), sw.data() };
        std::vector<NuMath::Vec4Storage> aos(count);

        for (auto _ : state)
        {
            NuMath::Batch::SoA::Unpack(aos.data(), src, count);
            benchmark::ClobberMemory();
        }
        ReportThroughput(state, count, sizeof(NuMath::Vec4Storage) + 4 * sizeof(float));
    }

    inline void BM_Vec4_EndToEnd_Pack_Math_Unpack(benchmark::State& state)
    {
        const size_t count = state.range(0);
        FastRNG rng;
        std::vector<NuMath::Vec4Storage> a(count), b(count), r(count);
        for (size_t i = 0; i < count; ++i) {
            a[i] = MakeTestValue<NuMath::Vec4Storage>(rng);
            b[i] = MakeTestValue<NuMath::Vec4Storage>(rng);
        }

        AlignedFloatBuffer ax(count), ay(count), az(count), aw(count);
        AlignedFloatBuffer bx(count), by(count), bz(count), bw(count);
        AlignedFloatBuffer rx(count), ry(count), rz(count), rw(count);

        NuMath::SoAVec4 soaA = { ax.data(), ay.data(), az.data(), aw.data() };
        NuMath::SoAVec4 soaB = { bx.data(), by.data(), bz.data(), bw.data() };
        NuMath::SoAVec4 soaR = { rx.data(), ry.data(), rz.data(), rw.data() };
        NuMath::SoAVec4Const constA = { ax.data(), ay.data(), az.data(), aw.data() };
        NuMath::SoAVec4Const constB = { bx.data(), by.data(), bz.data(), bw.data() };
        NuMath::SoAVec4Const constR = { rx.data(), ry.data(), rz.data(), rw.data() };

        for (auto _ : state)
        {
            NuMath::Batch::SoA::Pack(soaA, a.data(), count);
            NuMath::Batch::SoA::Pack(soaB, b.data(), count);
            NuMath::Batch::SoA::Add(soaR, constA, constB, count);
            NuMath::Batch::SoA::Unpack(r.data(), constR, count);
            benchmark::ClobberMemory();
        }
        ReportThroughput(state, count, sizeof(NuMath::Vec4Storage) * 3);
    }

    // =========================================================================
    // Batch (AoS) Benchmarks
    // =========================================================================
    template <typename StorageT, typename BatchFunc>
    void BM_Batch_Op(benchmark::State& state, BatchFunc func)
    {
        const size_t count = state.range(0);
        FastRNG rng;
        std::vector<StorageT> A(count), B(count), Result(count);
        for (size_t i = 0; i < count; ++i) {
            A[i] = MakeTestValue<StorageT>(rng);
            B[i] = MakeTestValue<StorageT>(rng);
        }

        for (auto _ : state) {
            func(Result.data(), A.data(), B.data(), count);
            benchmark::DoNotOptimize(Result.data());
            benchmark::ClobberMemory();
        }
        ReportThroughput(state, count, sizeof(StorageT) * 3);
    }

    template <typename StorageT, typename BatchFunc>
    void BM_Batch_Unary_Op(benchmark::State& state, BatchFunc func)
    {
        const size_t count = state.range(0);
        FastRNG rng;
        std::vector<StorageT> A(count), Result(count);
        for (size_t i = 0; i < count; ++i) {
            A[i] = MakeTestValue<StorageT>(rng);
        }

        for (auto _ : state) {
            func(Result.data(), A.data(), count);
            benchmark::DoNotOptimize(Result.data());
            benchmark::ClobberMemory();
        }
        ReportThroughput(state, count, sizeof(StorageT) * 2);
    }

    template <typename StorageT, typename BatchFunc>
    void BM_Batch_ScalarRet_Op(benchmark::State& state, BatchFunc func)
    {
        const size_t count = state.range(0);
        FastRNG rng;
        std::vector<StorageT> A(count), B(count);
        std::vector<float> Result(count);
        for (size_t i = 0; i < count; ++i) {
            A[i] = MakeTestValue<StorageT>(rng);
            B[i] = MakeTestValue<StorageT>(rng);
        }

        for (auto _ : state) {
            func(Result.data(), A.data(), B.data(), count);
            benchmark::DoNotOptimize(Result.data());
            benchmark::ClobberMemory();
        }
        ReportThroughput(state, count, sizeof(StorageT) * 2 + sizeof(float));
    }

    template <typename StorageT, typename BatchFunc>
    void BM_Batch_Unary_ScalarRet_Op(benchmark::State& state, BatchFunc func)
    {
        const size_t count = state.range(0);
        FastRNG rng;
        std::vector<StorageT> A(count);
        std::vector<float> Result(count);
        for (size_t i = 0; i < count; ++i) {
            A[i] = MakeTestValue<StorageT>(rng);
        }

        for (auto _ : state) {
            func(Result.data(), A.data(), count);
            benchmark::DoNotOptimize(Result.data());
            benchmark::ClobberMemory();
        }
        ReportThroughput(state, count, sizeof(StorageT) + sizeof(float));
    }


    // =========================================================================
    // Array (Iterative AoS) Benchmarks
    // =========================================================================
    template <typename T, typename Func>
    void BM_Array_BinaryOp(benchmark::State& state, Func func)
    {
        const size_t count = state.range(0);
        FastRNG rng;
        std::vector<T> A(count), B(count), R(count);
        for (size_t i = 0; i < count; ++i) { A[i] = MakeTestValue<T>(rng); B[i] = MakeTestValue<T>(rng); }

        for (auto _ : state) {
            for (size_t i = 0; i < count; ++i) {
                R[i] = func(A[i], B[i]);
            }
            benchmark::DoNotOptimize(R.data());
            benchmark::ClobberMemory();
        }
        ReportThroughput(state, count, sizeof(T) * 3);
    }

    template <typename T, typename Func>
    void BM_Array_ScalarRet_Op(benchmark::State& state, Func func)
    {
        const size_t count = state.range(0);
        FastRNG rng;
        std::vector<T> A(count), B(count);
        std::vector<float> R(count);
        for (size_t i = 0; i < count; ++i) { A[i] = MakeTestValue<T>(rng); B[i] = MakeTestValue<T>(rng); }

        for (auto _ : state) {
            for (size_t i = 0; i < count; ++i) {
                R[i] = func(A[i], B[i]);
            }
            benchmark::DoNotOptimize(R.data());
            benchmark::ClobberMemory();
        }
        ReportThroughput(state, count, sizeof(T) * 2 + sizeof(float));
    }

    template <typename T, typename Func>
    void BM_Array_Unary_ScalarRet_Op(benchmark::State& state, Func func)
    {
        const size_t count = state.range(0);
        FastRNG rng;
        std::vector<T> A(count);
        std::vector<float> R(count);
        for (size_t i = 0; i < count; ++i) { A[i] = MakeTestValue<T>(rng); }

        for (auto _ : state) {
            for (size_t i = 0; i < count; ++i) {
                R[i] = func(A[i]);
            }
            benchmark::DoNotOptimize(R.data());
            benchmark::ClobberMemory();
        }
        ReportThroughput(state, count, sizeof(T) + sizeof(float));
    }

    template <typename T, typename Func>
    void BM_Array_UnaryOp(benchmark::State& state, Func func)
    {
        const size_t count = state.range(0);
        FastRNG rng;

        std::vector<T> A(count), R(count);

        for (size_t i = 0; i < count; ++i) {
            A[i] = MakeTestValue<T>(rng);
        }

        for (auto _ : state) {
            for (size_t i = 0; i < count; ++i) {
                R[i] = func(A[i]);
            }
            benchmark::DoNotOptimize(R.data());
            benchmark::ClobberMemory();
        }

        ReportThroughput(state, count, sizeof(T) * 2);
    }

    // =========================================================================
    // Single / Scalar Benchmarks (Latency - LICM-proof)
    // =========================================================================
    template <typename T, typename Func>
    void BM_Single_BinaryOp(benchmark::State& state, Func func)
    {
        FastRNG rng;
        T a = MakeTestValue<T>(rng);
        T b = MakeTestValue<T>(rng);

        for (auto _ : state) {
            benchmark::DoNotOptimize(a);
            benchmark::DoNotOptimize(b);
            auto res = func(a, b);
            benchmark::DoNotOptimize(res);
        }
    }

    template <typename T, typename Func>
    void BM_Single_AssignOp(benchmark::State& state, Func func)
    {
        FastRNG rng;
        T a = MakeTestValue<T>(rng);
        T b = MakeTestValue<T>(rng);

        for (auto _ : state) {
            benchmark::DoNotOptimize(a);
            benchmark::DoNotOptimize(b);
            T tmp = a;
            func(tmp, b);
            benchmark::DoNotOptimize(tmp);
        }
    }

    template <typename T, typename Func>
    void BM_Single_UnaryOp(benchmark::State& state, Func func)
    {
        FastRNG rng;
        T a = MakeTestValue<T>(rng);

        for (auto _ : state) {
            benchmark::DoNotOptimize(a);
            auto res = func(a);
            benchmark::DoNotOptimize(res);
        }
    }

    template <typename T, typename Func>
    void BM_Single_ScalarOp(benchmark::State& state, Func func)
    {
        FastRNG rng;
        T a = MakeTestValue<T>(rng);
        float b = rng.NextFloat();

        for (auto _ : state) {
            benchmark::DoNotOptimize(a);
            benchmark::DoNotOptimize(b);
            auto res = func(a, b);
            benchmark::DoNotOptimize(res);
        }
    }

    template <typename T, typename Func>
    void BM_Single_ScalarAssignOp(benchmark::State& state, Func func)
    {
        FastRNG rng;
        T a = MakeTestValue<T>(rng);
        float b = rng.NextFloat();

        for (auto _ : state) {
            benchmark::DoNotOptimize(a);
            benchmark::DoNotOptimize(b);
            T tmp = a;
            func(tmp, b);
            benchmark::DoNotOptimize(tmp);
        }
    }


    template <typename TA, typename TB, typename Func>
    void BM_Array_MixedBinaryOp(benchmark::State& state, Func func)
    {
        const size_t count = state.range(0);
        FastRNG rng;
        std::vector<TA> A(count);
        std::vector<TB> B(count);
        using ResultT = decltype(func(std::declval<TA>(), std::declval<TB>()));
        std::vector<ResultT> R(count);

        for (size_t i = 0; i < count; ++i) { A[i] = MakeTestValue<TA>(rng); B[i] = MakeTestValue<TB>(rng); }

        for (auto _ : state) {
            for (size_t i = 0; i < count; ++i) {
                R[i] = func(A[i], B[i]);
            }
            benchmark::DoNotOptimize(R.data());
            benchmark::ClobberMemory();
        }
        ReportThroughput(state, count, sizeof(TA) + sizeof(TB) + sizeof(ResultT));
    }

    template <typename TA, typename TB, typename Func>
    void BM_Single_MixedBinaryOp(benchmark::State& state, Func func)
    {
        FastRNG rng;
        TA a = MakeTestValue<TA>(rng);
        TB b = MakeTestValue<TB>(rng);

        for (auto _ : state) {
            benchmark::DoNotOptimize(a);
            benchmark::DoNotOptimize(b);
            auto res = func(a, b);
            benchmark::DoNotOptimize(res);
        }
    }

} // namespace NuMath::Benchmarks
