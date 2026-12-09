// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Core/Common.hpp>
#include <NuMath/Core/Math/Arithmetic.hpp>

#include <concepts>

namespace NuMath
{
	/**
	 * @brief Performs linear interpolation.
	 */
	template<typename T>
	[[nodiscard]] NU_FORCEINLINE constexpr T Lerp(T a, T b, T alpha) noexcept
	{
		return a + (b - a) * alpha;
	}

	/**
	 * @brief Computes the interpolation factor.
	 */
	template<typename T>
	[[nodiscard]] NU_FORCEINLINE constexpr T InverseLerp(T a, T b, T value) noexcept
	{
		NU_MATH_ASSERT(a != b, "InverseLerp: input range must not be zero.");

		return (value - a) / (b - a);
	}

	/**
	 * @brief Remaps a value from one range to another.
	 */
	template<typename T>
	[[nodiscard]] NU_FORCEINLINE constexpr T Remap(T value, T inMin, T inMax, T outMin, T outMax) noexcept
	{
		return Lerp(outMin, outMax, InverseLerp(inMin, inMax, value));
	}

	/**
	 * @brief Performs Hermite interpolation.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE constexpr T SmoothStep(T edge0, T edge1, T value) noexcept
	{
		NU_MATH_ASSERT(edge0 != edge1, "SmoothStep: invalid range.");

		T t = Saturate((value - edge0) / (edge1 - edge0));

		return t * t *
			(static_cast<T>(3) -
				static_cast<T>(2) * t);
	}

	/**
	 * @brief Performs quintic interpolation.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE constexpr T SmootherStep(T edge0, T edge1, T value) noexcept
	{
		NU_MATH_ASSERT(edge0 != edge1, "SmootherStep: invalid range.");

		T t = Saturate((value - edge0) / (edge1 - edge0));

		return t * t * t *
			(t * (t * static_cast<T>(6)
				- static_cast<T>(15))
				+ static_cast<T>(10));
	}

	/**
	 * @brief Performs cubic interpolation.
	 */
	template<typename T>
	[[nodiscard]] NU_FORCEINLINE constexpr T CubicInterp(T p0, T p1, T p2, T p3, T alpha) noexcept
	{
		const T a0 = p3 - p2 - p0 + p1;
		const T a1 = p0 - p1 - a0;
		const T a2 = p2 - p0;
		const T a3 = p1;

		return ((a0 * alpha + a1) * alpha + a2) * alpha + a3;
	}

	/**
	 * @brief Performs Catmull-Rom interpolation.
	 */
	template<typename T>
	[[nodiscard]] NU_FORCEINLINE constexpr T CatmullRom(T p0, T p1, T p2, T p3, T alpha) noexcept
	{
		const T alpha2 = alpha * alpha;
		const T alpha3 = alpha2 * alpha;

		return static_cast<T>(0.5) *
			(
				(static_cast<T>(2) * p1) +
				(-p0 + p2) * alpha +
				(static_cast<T>(2) * p0
					- static_cast<T>(5) * p1
					+ static_cast<T>(4) * p2
					- p3) * alpha2 +
				(-p0
					+ static_cast<T>(3) * p1
					- static_cast<T>(3) * p2
					+ p3) * alpha3
				);
	}

	/**
	 * @brief Performs barycentric interpolation.
	 */
	template<typename T>
	[[nodiscard]] NU_FORCEINLINE constexpr T Barycentric(T a, T b, T c, T u, T v) noexcept
	{
		return a + u * (b - a) + v * (c - a);
	}

} // namespace NuMath
