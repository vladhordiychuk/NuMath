// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#include <NuBenchmarks/External/Algebra/Vector/RTMBenchmarksVector4.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>

namespace NuMath::Benchmarks

{
    void RegisterVector4Benchmarks_RTM()
    {
#if ENABLE_VECTOR_BENCHMARKS
#if ENABLE_SOA_BENCHMARKS
        REGISTER_SOA_BENCHMARK_NAMED(RTM, Add,
            [](auto r, auto a, auto b, size_t count) {
                for (size_t d = 0; d < 4; ++d) {
                    const float* pa = a.streams[d];
                    const float* pb = b.streams[d];
                    float* pr = r.streams[d];
                    size_t i = 0;
                    for (; i + 4 <= count; i += 4) {
                        rtm::vector4f va = rtm::vector_load(pa + i);
                        rtm::vector4f vb = rtm::vector_load(pb + i);
                        rtm::vector4f vr = rtm::vector_add(va, vb);
                        rtm::vector_store(vr, pr + i);
                    }
                    for (; i < count; ++i) pr[i] = pa[i] + pb[i];
                }
            });

        REGISTER_SOA_BENCHMARK_NAMED(RTM, Sub,
            [](auto r, auto a, auto b, size_t count) {
                for (size_t d = 0; d < 4; ++d) {
                    const float* pa = a.streams[d];
                    const float* pb = b.streams[d];
                    float* pr = r.streams[d];
                    size_t i = 0;
                    for (; i + 4 <= count; i += 4) {
                        rtm::vector4f va = rtm::vector_load(pa + i);
                        rtm::vector4f vb = rtm::vector_load(pb + i);
                        rtm::vector4f vr = rtm::vector_sub(va, vb);
                        rtm::vector_store(vr, pr + i);
                    }
                    for (; i < count; ++i) pr[i] = pa[i] - pb[i];
                }
            });

        REGISTER_SOA_BENCHMARK_NAMED(RTM, Mul,
            [](auto r, auto a, auto b, size_t count) {
                for (size_t d = 0; d < 4; ++d) {
                    const float* pa = a.streams[d];
                    const float* pb = b.streams[d];
                    float* pr = r.streams[d];
                    size_t i = 0;
                    for (; i + 4 <= count; i += 4) {
                        rtm::vector4f va = rtm::vector_load(pa + i);
                        rtm::vector4f vb = rtm::vector_load(pb + i);
                        rtm::vector4f vr = rtm::vector_mul(va, vb);
                        rtm::vector_store(vr, pr + i);
                    }
                    for (; i < count; ++i) pr[i] = pa[i] * pb[i];
                }
            });

        REGISTER_SOA_SCALAR_BENCHMARK_NAMED(RTM, Dot,
            [](float* r, auto a, auto b, size_t count) {
                size_t i = 0;
                for (; i + 4 <= count; i += 4) {
                    rtm::vector4f sum = rtm::vector_zero();
                    for (size_t d = 0; d < 4; ++d) {
                        rtm::vector4f va = rtm::vector_load(a.streams[d] + i);
                        rtm::vector4f vb = rtm::vector_load(b.streams[d] + i);
                        sum = rtm::vector_mul_add(va, vb, sum);
                    }
                    rtm::vector_store(sum, r + i);
                }
                for (; i < count; ++i) {
                    float s = 0.0f;
                    for (size_t d = 0; d < 4; ++d) s += a.streams[d][i] * b.streams[d][i];
                    r[i] = s;
                }
            });
#endif

#if ENABLE_ARRAY_BENCHMARKS
        // Native SIMD register/array operations (Pure SIMD, no float4f load/store overhead)
        REGISTER_ARRAY_BENCHMARK(rtm::vector4f, Add, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return rtm::vector_add(a, b); });

        REGISTER_ARRAY_BENCHMARK(rtm::vector4f, Sub, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return rtm::vector_sub(a, b); });

        REGISTER_ARRAY_BENCHMARK(rtm::vector4f, Mul, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return rtm::vector_mul(a, b); });

        REGISTER_ARRAY_BENCHMARK(rtm::vector4f, Div, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) { return rtm::vector_div(a, b); });

        REGISTER_ARRAY_SCALAR_BENCHMARK(rtm::vector4f, Dot, BM_Array_ScalarRet_Op,
            [](const auto& a, const auto& b) { return static_cast<float>(rtm::vector_dot(a, b)); });

        REGISTER_ARRAY_BENCHMARK(rtm::vector4f, Normalize, BM_Array_UnaryOp,
            [](const auto& a) { return rtm::vector_normalize(a); });

        REGISTER_ARRAY_BENCHMARK(rtm::vector4f, HeavyMath, BM_Array_BinaryOp,
            [](const auto& a, const auto& b) {
                rtm::vector4f bNorm = rtm::vector_normalize(b);
                rtm::vector4f sum = rtm::vector_add(a, bNorm);
                rtm::vector4f dotVec = rtm::vector_dot_as_vector(a, b);
                return rtm::vector_mul(sum, dotVec);
            });

        REGISTER_ARRAY_SCALAR_BENCHMARK(RTMVector4, Dot, BM_Array_ScalarRet_Op,
            [](const auto& a, const auto& b) {
                rtm::vector4f va = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&a));
                rtm::vector4f vb = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&b));
                return static_cast<float>(rtm::vector_dot(va, vb));
            });

        REGISTER_ARRAY_BENCHMARK(RTMVector4, Add, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f va = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&a));
            rtm::vector4f vb = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&b));
            rtm::vector4f res = rtm::vector_add(va, vb);
            RTMVector4 out;
            rtm::vector_store(res, reinterpret_cast<rtm::float4f*>(&out));
            return out;
        });

        REGISTER_ARRAY_BENCHMARK(RTMVector4, Sub, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f va = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&a));
            rtm::vector4f vb = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&b));
            rtm::vector4f res = rtm::vector_sub(va, vb);
            RTMVector4 out;
            rtm::vector_store(res, reinterpret_cast<rtm::float4f*>(&out));
            return out;
        });

        REGISTER_ARRAY_BENCHMARK(RTMVector4, Mul, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f va = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&a));
            rtm::vector4f vb = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&b));
            rtm::vector4f res = rtm::vector_mul(va, vb);
            RTMVector4 out;
            rtm::vector_store(res, reinterpret_cast<rtm::float4f*>(&out));
            return out;
        });

        REGISTER_ARRAY_BENCHMARK(RTMVector4, Div, BM_Array_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f va = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&a));
            rtm::vector4f vb = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&b));
            rtm::vector4f res = rtm::vector_div(va, vb);
            RTMVector4 out;
            rtm::vector_store(res, reinterpret_cast<rtm::float4f*>(&out));
            return out;
        });

        REGISTER_ARRAY_BENCHMARK(RTMVector4, Normalize, BM_Array_UnaryOp, [](const auto& a) {
            rtm::vector4f va = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&a));
            rtm::vector4f res = rtm::vector_normalize(va);
            RTMVector4 out;
            rtm::vector_store(res, reinterpret_cast<rtm::float4f*>(&out));
            return out;
        });

        REGISTER_ARRAY_BENCHMARK(RTMVector4, HeavyMath, BM_Array_BinaryOp, [](const RTMVector4& a, const RTMVector4& b) {
            rtm::vector4f va = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&a));
            rtm::vector4f vb = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&b));
            rtm::vector4f bNorm = rtm::vector_normalize(vb);
            rtm::vector4f sum = rtm::vector_add(va, bNorm);
            rtm::vector4f dotVec = rtm::vector_dot_as_vector(va, vb);
            rtm::vector4f res = rtm::vector_mul(sum, dotVec);
            RTMVector4 out;
            rtm::vector_store(res, reinterpret_cast<rtm::float4f*>(&out));
            return out;
        });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(RTMVector4, Add, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f res = rtm::vector_add(
                rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&a)),
                rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&b))
            );
            RTMVector4 out;
            rtm::vector_store(res, reinterpret_cast<rtm::float4f*>(&out));
            return out;
        });

        REGISTER_SINGLE_BENCHMARK(RTMVector4, Sub, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f res = rtm::vector_sub(
                rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&a)),
                rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&b))
            );
            RTMVector4 out;
            rtm::vector_store(res, reinterpret_cast<rtm::float4f*>(&out));
            return out;
        });

        REGISTER_SINGLE_BENCHMARK(RTMVector4, Mul, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f res = rtm::vector_mul(
                rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&a)),
                rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&b))
            );
            RTMVector4 out;
            rtm::vector_store(res, reinterpret_cast<rtm::float4f*>(&out));
            return out;
        });

        REGISTER_SINGLE_BENCHMARK(RTMVector4, Dot, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f va = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&a));
            rtm::vector4f vb = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&b));
            return static_cast<float>(rtm::vector_dot(va, vb));
        });

        REGISTER_SINGLE_BENCHMARK(RTMVector4, Distance, BM_Single_BinaryOp, [](const auto& a, const auto& b) {
            rtm::vector4f va = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&a));
            rtm::vector4f vb = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&b));
            rtm::vector4f diff = rtm::vector_sub(va, vb);
            return static_cast<float>(rtm::vector_length(diff));
        });

        REGISTER_SINGLE_BENCHMARK(RTMVector4, Length, BM_Single_UnaryOp, [](const auto& a) {
            rtm::vector4f va = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&a));
            return static_cast<float>(rtm::vector_length(va));
        });

        REGISTER_SINGLE_BENCHMARK(RTMVector4, Normalize, BM_Single_UnaryOp, [](const auto& a) {
            rtm::vector4f va = rtm::vector_load(reinterpret_cast<const rtm::float4f*>(&a));
            rtm::vector4f res = rtm::vector_normalize(va);
            RTMVector4 out;
            rtm::vector_store(res, reinterpret_cast<rtm::float4f*>(&out));
            return out;
        });

        // Native SIMD single operations (Pure SIMD, no float4f load/store overhead)
        REGISTER_SINGLE_BENCHMARK(rtm::vector4f, Add, BM_Single_BinaryOp,
            [](const auto& a, const auto& b) { return rtm::vector_add(a, b); });

        REGISTER_SINGLE_BENCHMARK(rtm::vector4f, Sub, BM_Single_BinaryOp,
            [](const auto& a, const auto& b) { return rtm::vector_sub(a, b); });

        REGISTER_SINGLE_BENCHMARK(rtm::vector4f, Mul, BM_Single_BinaryOp,
            [](const auto& a, const auto& b) { return rtm::vector_mul(a, b); });

        REGISTER_SINGLE_BENCHMARK(rtm::vector4f, Dot, BM_Single_BinaryOp,
            [](const auto& a, const auto& b) { return static_cast<float>(rtm::vector_dot(a, b)); });

        REGISTER_SINGLE_BENCHMARK(rtm::vector4f, Normalize, BM_Single_UnaryOp,
            [](const auto& a) { return rtm::vector_normalize(a); });

        REGISTER_SINGLE_BENCHMARK(rtm::vector4f, Length, BM_Single_UnaryOp,
            [](const auto& a) { return static_cast<float>(rtm::vector_length(a)); });
#endif
#endif
    }
}
