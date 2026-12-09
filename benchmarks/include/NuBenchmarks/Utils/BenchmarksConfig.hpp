// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <benchmark/benchmark.h>

#ifndef ENABLE_VECTOR_BENCHMARKS
    #define ENABLE_VECTOR_BENCHMARKS 1
#endif 

#ifndef ENABLE_MATRIX_BENCHMARKS
    #define ENABLE_MATRIX_BENCHMARKS 1
#endif

#ifndef ENABLE_QUATERNION_BENCHMARKS
    #define ENABLE_QUATERNION_BENCHMARKS 1
#endif 

#ifndef ENABLE_TRANSFORM_BENCHMARKS
    #define ENABLE_TRANSFORM_BENCHMARKS 1
#endif 

#ifndef BENCH_ARRAY_COUNT
    #define BENCH_ARRAY_COUNT 10000
#endif

#ifndef ENABLE_BATCH_BENCHMARKS
    #define ENABLE_BATCH_BENCHMARKS 1
#endif

#ifndef ENABLE_ARRAY_BENCHMARKS
    #define ENABLE_ARRAY_BENCHMARKS 1
#endif

#ifndef ENABLE_SOA_BENCHMARKS
    #define ENABLE_SOA_BENCHMARKS 1
#endif

#ifndef ENABLE_SINGLE_BENCHMARKS
    #define ENABLE_SINGLE_BENCHMARKS 1
#endif

#define IN_TIME_STR "1.0s"

#define BENCH_START 1024
#define BENCH_END   4000000

#define REGISTER_BATCH_BENCHMARK(StorageType, Name, ...) \
    benchmark::RegisterBenchmark(#StorageType "_Batch_" #Name, \
        [](benchmark::State& state){ NuMath::Benchmarks::BM_Batch_Op<StorageType>(state, __VA_ARGS__); }) \
        ->Range(BENCH_START, BENCH_END)

#define REGISTER_BATCH_UNARY_BENCHMARK(StorageType, Name, ...) \
    benchmark::RegisterBenchmark(#StorageType "_Batch_" #Name, \
        [](benchmark::State& state){ NuMath::Benchmarks::BM_Batch_Unary_Op<StorageType>(state, __VA_ARGS__); }) \
        ->Range(BENCH_START, BENCH_END)

#define REGISTER_BATCH_SCALAR_BENCHMARK(StorageType, Name, ...) \
    benchmark::RegisterBenchmark(#StorageType "_Batch_" #Name, \
        [](benchmark::State& state){ NuMath::Benchmarks::BM_Batch_ScalarRet_Op<StorageType>(state, __VA_ARGS__); }) \
        ->Range(BENCH_START, BENCH_END)

#define REGISTER_BATCH_UNARY_SCALAR_BENCHMARK(StorageType, Name, ...) \
    benchmark::RegisterBenchmark(#StorageType "_Batch_" #Name, \
        [](benchmark::State& state){ NuMath::Benchmarks::BM_Batch_Unary_ScalarRet_Op<StorageType>(state, __VA_ARGS__); }) \
        ->Range(BENCH_START, BENCH_END)


#define REGISTER_SOA_BENCHMARK_NAMED(Prefix, Name, ...) \
    benchmark::RegisterBenchmark(#Prefix "_SoA_" #Name, \
        [](benchmark::State& state){ NuMath::Benchmarks::BM_SoA_Op(state, __VA_ARGS__); }) \
        ->Range(BENCH_START, BENCH_END)

#define REGISTER_SOA_SCALAR_BENCHMARK_NAMED(Prefix, Name, ...) \
    benchmark::RegisterBenchmark(#Prefix "_SoA_" #Name, \
        [](benchmark::State& state){ NuMath::Benchmarks::BM_SoA_ScalarRet_Op(state, __VA_ARGS__); }) \
        ->Range(BENCH_START, BENCH_END)

#define REGISTER_SOA_BENCHMARK(Name, ...) REGISTER_SOA_BENCHMARK_NAMED(Nu, Name, __VA_ARGS__)
#define REGISTER_SOA_SCALAR_BENCHMARK(Name, ...) REGISTER_SOA_SCALAR_BENCHMARK_NAMED(Nu, Name, __VA_ARGS__)

#define REGISTER_ARRAY_BENCHMARK(Type, Name, BenchFunc, ...) \
    benchmark::RegisterBenchmark(#Type "_Array_" #Name, \
        [](benchmark::State& state){ NuMath::Benchmarks::BenchFunc<Type>(state, __VA_ARGS__); }) \
        ->Range(BENCH_START, BENCH_END)

#define REGISTER_ARRAY_SCALAR_BENCHMARK(Type, Name, BenchFunc, ...) \
    benchmark::RegisterBenchmark(#Type "_Array_" #Name, \
        [](benchmark::State& state){ NuMath::Benchmarks::BenchFunc<Type>(state, __VA_ARGS__); }) \
        ->Range(BENCH_START, BENCH_END)

#define REGISTER_ARRAY_UNARY_SCALAR_BENCHMARK(Type, Name, ...) \
    benchmark::RegisterBenchmark(#Type "_Array_" #Name, \
        [](benchmark::State& state){ NuMath::Benchmarks::BM_Array_Unary_ScalarRet_Op<Type>(state, __VA_ARGS__); }) \
        ->Range(BENCH_START, BENCH_END)

#define REGISTER_SINGLE_BENCHMARK(Type, Name, BenchFunc, ...) \
    benchmark::RegisterBenchmark(#Type "_Single_" #Name, \
        [](benchmark::State& state){ NuMath::Benchmarks::BenchFunc<Type>(state, __VA_ARGS__); })

#define REGISTER_ARRAY_MIXED_BENCHMARK(TypeA, TypeB, Name, ...) \
    benchmark::RegisterBenchmark(#TypeA "_" #TypeB "_Array_" #Name, \
        [](benchmark::State& state){ NuMath::Benchmarks::BM_Array_MixedBinaryOp<TypeA, TypeB>(state, __VA_ARGS__); }) \
        ->Range(BENCH_START, BENCH_END)

#define REGISTER_SINGLE_MIXED_BENCHMARK(TypeA, TypeB, Name, ...) \
    benchmark::RegisterBenchmark(#TypeA "_" #TypeB "_Single_" #Name, \
        [](benchmark::State& state){ NuMath::Benchmarks::BM_Single_MixedBinaryOp<TypeA, TypeB>(state, __VA_ARGS__); })
