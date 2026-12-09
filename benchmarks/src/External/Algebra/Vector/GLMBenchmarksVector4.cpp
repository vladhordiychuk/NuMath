// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#include <NuBenchmarks/External/Algebra/Vector/GLMBenchmarksVector4.hpp>
#include <NuBenchmarks/Utils/BenchmarksConfig.hpp>
#include <glm/gtc/type_ptr.hpp>

namespace NuMath::Benchmarks
{
    void RegisterVector4Benchmarks_GLM()
    {
#if ENABLE_VECTOR_BENCHMARKS
#if ENABLE_SOA_BENCHMARKS
        REGISTER_SOA_BENCHMARK_NAMED(GLM, Add,
            [](auto r, auto a, auto b, size_t count) {
                for (size_t d = 0; d < 4; ++d) {
                    const float* pa = a.streams[d];
                    const float* pb = b.streams[d];
                    float* pr = r.streams[d];
                    size_t i = 0;
                    for (; i + 4 <= count; i += 4) {
                        glm::vec4 va = glm::make_vec4(pa + i);
                        glm::vec4 vb = glm::make_vec4(pb + i);
                        glm::vec4 vr = va + vb;
                        *reinterpret_cast<glm::vec4*>(pr + i) = vr;
                    }
                    for (; i < count; ++i) pr[i] = pa[i] + pb[i];
                }
            });

        REGISTER_SOA_BENCHMARK_NAMED(GLM, Sub,
            [](auto r, auto a, auto b, size_t count) {
                for (size_t d = 0; d < 4; ++d) {
                    const float* pa = a.streams[d];
                    const float* pb = b.streams[d];
                    float* pr = r.streams[d];
                    size_t i = 0;
                    for (; i + 4 <= count; i += 4) {
                        glm::vec4 va = glm::make_vec4(pa + i);
                        glm::vec4 vb = glm::make_vec4(pb + i);
                        glm::vec4 vr = va - vb;
                        *reinterpret_cast<glm::vec4*>(pr + i) = vr;
                    }
                    for (; i < count; ++i) pr[i] = pa[i] - pb[i];
                }
            });

        REGISTER_SOA_BENCHMARK_NAMED(GLM, Mul,
            [](auto r, auto a, auto b, size_t count) {
                for (size_t d = 0; d < 4; ++d) {
                    const float* pa = a.streams[d];
                    const float* pb = b.streams[d];
                    float* pr = r.streams[d];
                    size_t i = 0;
                    for (; i + 4 <= count; i += 4) {
                        glm::vec4 va = glm::make_vec4(pa + i);
                        glm::vec4 vb = glm::make_vec4(pb + i);
                        glm::vec4 vr = va * vb;
                        *reinterpret_cast<glm::vec4*>(pr + i) = vr;
                    }
                    for (; i < count; ++i) pr[i] = pa[i] * pb[i];
                }
            });

        REGISTER_SOA_SCALAR_BENCHMARK_NAMED(GLM, Dot,
            [](float* r, auto a, auto b, size_t count) {
                size_t i = 0;
                for (; i + 4 <= count; i += 4) {
                    glm::vec4 sum(0.0f);
                    for (size_t d = 0; d < 4; ++d) {
                        glm::vec4 va = glm::make_vec4(a.streams[d] + i);
                        glm::vec4 vb = glm::make_vec4(b.streams[d] + i);
                        sum += va * vb;
                    }
                    *reinterpret_cast<glm::vec4*>(r + i) = sum;
                }
                for (; i < count; ++i) {
                    float s = 0.0f;
                    for (size_t d = 0; d < 4; ++d) s += a.streams[d][i] * b.streams[d][i];
                    r[i] = s;
                }
            });
#endif

#if ENABLE_ARRAY_BENCHMARKS
        REGISTER_ARRAY_SCALAR_BENCHMARK(glm::vec4, Dot, BM_Array_ScalarRet_Op,
            [](const auto& a, const auto& b) { return glm::dot(a, b); });

        REGISTER_ARRAY_BENCHMARK(glm::vec4, Add, BM_Array_BinaryOp, [](auto& a, auto& b) { return a + b; });
        REGISTER_ARRAY_BENCHMARK(glm::vec4, Sub, BM_Array_BinaryOp, [](auto& a, auto& b) { return a - b; });
        REGISTER_ARRAY_BENCHMARK(glm::vec4, Mul, BM_Array_BinaryOp, [](auto& a, auto& b) { return a * b; });
        REGISTER_ARRAY_BENCHMARK(glm::vec4, Div, BM_Array_BinaryOp, [](auto& a, auto& b) { return a / b; });
        REGISTER_ARRAY_BENCHMARK(glm::vec4, Normalize, BM_Array_UnaryOp,
            [](auto& a) { return glm::normalize(a); });

        REGISTER_ARRAY_BENCHMARK(glm::vec4, HeavyMath, BM_Array_BinaryOp, [](const glm::vec4& a, const glm::vec4& b)
            {
                glm::vec4 bNorm = glm::normalize(b);
                glm::vec4 sum = a + bNorm;
                float dot = glm::dot(a, b);
                return sum * dot;
            });
#endif

#if ENABLE_SINGLE_BENCHMARKS
        REGISTER_SINGLE_BENCHMARK(glm::vec4, Add, BM_Single_BinaryOp, [](auto& a, auto& b) { return a + b; });
        REGISTER_SINGLE_BENCHMARK(glm::vec4, Sub, BM_Single_BinaryOp, [](auto& a, auto& b) { return a - b; });
        REGISTER_SINGLE_BENCHMARK(glm::vec4, Mul, BM_Single_BinaryOp, [](auto& a, auto& b) { return a * b; });

        REGISTER_SINGLE_BENCHMARK(glm::vec4, Dot, BM_Single_BinaryOp, [](auto& a, auto& b) { return glm::dot(a, b); });
        REGISTER_SINGLE_BENCHMARK(glm::vec4, Distance, BM_Single_BinaryOp, [](auto& a, auto& b) { return glm::distance(a, b); });

        REGISTER_SINGLE_BENCHMARK(glm::vec4, AddAssign, BM_Single_AssignOp, [](auto& a, const auto& b) { return a += b; });
        REGISTER_SINGLE_BENCHMARK(glm::vec4, SubAssign, BM_Single_AssignOp, [](auto& a, const auto& b) { return a -= b; });
        REGISTER_SINGLE_BENCHMARK(glm::vec4, MulAssign, BM_Single_AssignOp, [](auto& a, const auto& b) { return a *= b; });

        REGISTER_SINGLE_BENCHMARK(glm::vec4, ScalarMul, BM_Single_ScalarOp, [](auto& a, float b) { return a * b; });
        REGISTER_SINGLE_BENCHMARK(glm::vec4, Div, BM_Single_ScalarOp, [](auto& a, float b) { return a / b; });

        REGISTER_SINGLE_BENCHMARK(glm::vec4, ScalarMulAssign, BM_Single_ScalarAssignOp, [](auto& a, float b) { return a *= b; });
        REGISTER_SINGLE_BENCHMARK(glm::vec4, DivAssign, BM_Single_ScalarAssignOp, [](auto& a, float b) { return a /= b; });

        REGISTER_SINGLE_BENCHMARK(glm::vec4, Length, BM_Single_UnaryOp, [](auto& a) { return glm::length(a); });
        REGISTER_SINGLE_BENCHMARK(glm::vec4, Normalize, BM_Single_UnaryOp, [](auto& a) { return glm::normalize(a); });
#endif
#endif
    }
}