// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Core/Common.hpp>
#include <NuMath/Core/Constants.hpp>

#include <cmath>
#include <concepts>

namespace NuMath
{
	/**
	 * @brief Checks whether a floating-point value is finite.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE constexpr bool IsFinite(T value) noexcept
	{
		return std::isfinite(value);
	}

	/**
	 * @brief Checks whether a floating-point value is NaN.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE constexpr bool IsNaN(T value) noexcept
	{
		return std::isnan(value);
	}

	/**
	 * @brief Checks whether a floating-point value is infinite.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE constexpr bool IsInfinite(T value) noexcept
	{
		return std::isinf(value);
	}

	/**
	 * @brief Checks whether two floating-point values are nearly equal.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE constexpr bool IsNearlyEqual(T a, T b, T epsilon = NU_KINDA_SMALL_NUMBER<T>) noexcept
	{
		return Abs(a - b) <= epsilon;
	}

	/**
	 * @brief Checks whether a floating-point value is nearly zero.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE constexpr bool IsNearlyZero(T value, T epsilon = NU_KINDA_SMALL_NUMBER<T>) noexcept
	{
		return Abs(value) <= epsilon;
	}

	/**
	 * @brief Checks whether a floating-point value is normalized.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE bool IsNormalized(T value) noexcept
	{
		return std::fpclassify(value) == FP_NORMAL;
	}

	/**
	 * @brief Checks whether a floating-point value is denormalized.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE bool IsDenormal(T value) noexcept
	{
		return std::fpclassify(value) == FP_SUBNORMAL;
	}

	/**
	 * @brief Checks whether a floating-point value is exactly zero.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE constexpr bool IsZero(T value) noexcept
	{
		return value == static_cast<T>(0);
	}

	/**
	 * @brief Returns the next representable floating-point value toward +∞.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T NextAfter(T value) noexcept
	{
		return std::nextafter(value, NU_INF<T>);
	}

	/**
	 * @brief Returns the previous representable floating-point value toward -∞.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T PreviousAfter(T value) noexcept
	{
		return std::nextafter(value, -NU_INF<T>);
	}

	/**
	 * @brief Computes the unbiased exponent of a floating-point value.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE int Exponent(T value) noexcept
	{
		int exponent = 0;
		std::frexp(value, &exponent);
		return exponent;
	}

	/**
	 * @brief Computes the mantissa of a floating-point value.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Mantissa(T value) noexcept
	{
		int exponent = 0;
		return std::frexp(value, &exponent);
	}

	/**
	 * @brief Decomposes a floating-point value into integer and fractional parts.
	 */
	template<std::floating_point T>
	NU_FORCEINLINE T ModF(T value, T& integerPart) noexcept
	{
		return std::modf(value, &integerPart);
	}

} // namespace NuMath
