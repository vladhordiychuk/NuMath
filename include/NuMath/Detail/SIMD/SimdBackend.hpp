// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#pragma once

#include <NuMath/Core/Common.hpp>

#include <concepts>

// ============================================================
// INCLUDES
// ============================================================

#if defined(NU_MATH_FORCE_SCALAR)
	#include <NuMath/Detail/SIMD/SimdSCALAR.hpp>
#elif NU_USE_NEON
	#include <NuMath/Detail/SIMD/SimdNEON.hpp>
#elif NU_USE_SSE
	#include <NuMath/Detail/SIMD/SimdSSE.hpp>
#else
	#include <NuMath/Detail/SIMD/SimdSCALAR.hpp>
#endif

#if !defined(NU_MATH_FORCE_SCALAR) && NU_USE_AVX
	#include <NuMath/Detail/SIMD/SimdAVX.hpp>
#endif

namespace NuMath::Simd
{
	// ============================================================
	// MATH BACKEND (AoS - Array of Structures)
	// ============================================================

#if defined(NU_MATH_FORCE_SCALAR)
	using MathBackend = NuMath::Detail::SCALAR_Traits;
#elif NU_USE_NEON
	using MathBackend = NuMath::Detail::NEON_Traits;
#elif NU_USE_SSE
	using MathBackend = NuMath::Detail::SSE_Traits;
#else
	using MathBackend = NuMath::Detail::SCALAR_Traits;
#endif

	// ============================================================
	// BATCH BACKEND (SoA - Structure of Arrays)
	// ============================================================

#if defined(NU_MATH_FORCE_SCALAR)
	using BatchBackend = NuMath::Detail::SCALAR_Traits;
#elif NU_USE_AVX
	using BatchBackend = NuMath::Detail::AVX_Traits;
#elif NU_USE_NEON
	using BatchBackend = NuMath::Detail::NEON_Traits;
#elif NU_USE_SSE
	using BatchBackend = NuMath::Detail::SSE_Traits;
#else
	using BatchBackend = NuMath::Detail::SCALAR_Traits;
#endif

	template <typename B>
	concept BatchBackendConcept = requires(const float* cptr, float* ptr, typename B::Register a, typename B::Register b, typename B::Register c, float s)
	{
		typename B::Register;
		{ B::Width } -> std::convertible_to<int>;
		{ B::Load(cptr) } -> std::same_as<typename B::Register>;
		{ B::Store(ptr, a) } -> std::same_as<void>;
		{ B::Stream(ptr, a) } -> std::same_as<void>;
		{ B::SFence() } -> std::same_as<void>;
		{ B::SetZero() } -> std::same_as<typename B::Register>;
		{ B::SetAll(s) } -> std::same_as<typename B::Register>;
		{ B::Add(a, b) } -> std::same_as<typename B::Register>;
		{ B::Sub(a, b) } -> std::same_as<typename B::Register>;
		{ B::Mul(a, b) } -> std::same_as<typename B::Register>;
		{ B::Div(a, b) } -> std::same_as<typename B::Register>;
		{ B::Neg(a) } -> std::same_as<typename B::Register>;
		{ B::Fmadd(a, b, c) } -> std::same_as<typename B::Register>;
	};

	static_assert(BatchBackendConcept<BatchBackend>, "Selected BatchBackend does not satisfy BatchBackendConcept!");} // namespace NuMath::Simd
