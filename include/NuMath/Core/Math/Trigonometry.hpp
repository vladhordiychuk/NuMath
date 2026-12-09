// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Core/Common.hpp>

#include <cmath>
#include <concepts>

namespace NuMath
{
	/**
	 * @brief Computes the sine of an angle in radians.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Sin(T angle) noexcept
	{
		return std::sin(angle);
	}

	/**
	 * @brief Computes the cosine of an angle in radians.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Cos(T angle) noexcept
	{
		return std::cos(angle);
	}

	/**
	 * @brief Computes the tangent of an angle in radians.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Tan(T angle) noexcept
	{
		return std::tan(angle);
	}

	/**
	 * @brief Computes the arc sine.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T ASin(T value) noexcept
	{
		NU_MATH_ASSERT(value >= static_cast<T>(-1) && value <= static_cast<T>(1), "ASin: input must be in [-1,1].");

		return std::asin(value);
	}

	/**
	 * @brief Computes the arc cosine.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T ACos(T value) noexcept
	{
		NU_MATH_ASSERT(value >= static_cast<T>(-1) && value <= static_cast<T>(1), "ACos: input must be in [-1,1].");

		return std::acos(value);
	}

	/**
	 * @brief Computes the arc tangent.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T ATan(T value) noexcept
	{
		return std::atan(value);
	}

	/**
	 * @brief Computes atan2(y,x).
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T ATan2(T y, T x) noexcept
	{
		return std::atan2(y, x);
	}

	/**
	 * @brief Computes both sine and cosine simultaneously.
	 */
	template<std::floating_point T>
	NU_FORCEINLINE void SinCos(T angle, T& outSin, T& outCos) noexcept
	{
		outSin = std::sin(angle);
		outCos = std::cos(angle);
	}

	/**
	 * @brief Computes the hyperbolic sine.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Sinh(T value) noexcept
	{
		return std::sinh(value);
	}

	/**
	 * @brief Computes the hyperbolic cosine.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Cosh(T value) noexcept
	{
		return std::cosh(value);
	}

	/**
	 * @brief Computes the hyperbolic tangent.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Tanh(T value) noexcept
	{
		return std::tanh(value);
	}

	/**
	 * @brief Computes the inverse hyperbolic sine.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T ASinh(T value) noexcept
	{
		return std::asinh(value);
	}

	/**
	 * @brief Computes the inverse hyperbolic cosine.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T ACosh(T value) noexcept
	{
		NU_MATH_ASSERT(value >= static_cast<T>(1), "ACosh: input must be >= 1.");

		return std::acosh(value);
	}

	/**
	 * @brief Computes the inverse hyperbolic tangent.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T ATanh(T value) noexcept
	{
		NU_MATH_ASSERT(value > static_cast<T>(-1) && value < static_cast<T>(1), "ATanh: input must be in (-1,1).");

		return std::atanh(value);
	}

} // namespace NuMath
