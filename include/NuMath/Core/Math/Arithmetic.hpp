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
	 * @brief Computes the absolute value.
	 *
	 * @param value Input value.
	 * @return Absolute value.
	 */
	template<typename T>
	[[nodiscard]] NU_FORCEINLINE constexpr T Abs(T value) noexcept
	{
		return std::abs(value);
	}

	/**
	 * @brief Returns the smaller of two values.
	 */
	template<typename T>
	[[nodiscard]] NU_FORCEINLINE constexpr T Min(T a, T b) noexcept
	{
		return (a < b) ? a : b;
	}

	/**
	 * @brief Returns the larger of two values.
	 */
	template<typename T>
	[[nodiscard]] NU_FORCEINLINE constexpr T Max(T a, T b) noexcept
	{
		return (a > b) ? a : b;
	}

	/**
	 * @brief Restricts a value to the specified range.
	 */
	template<typename T>
	[[nodiscard]] NU_FORCEINLINE constexpr T Clamp(T value, T minValue, T maxValue) noexcept
	{
		NU_MATH_ASSERT(minValue <= maxValue, "Clamp: minimum value must not exceed maximum value.");

		return (value < minValue)
			   ? minValue
			   : ((value > maxValue) ? maxValue : value);
	}

	/**
	 * @brief Restricts a floating-point value to the range [0, 1].
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE constexpr T Saturate(T value) noexcept
	{
		return Clamp(value, static_cast<T>(0), static_cast<T>(1));
	}

	/**
	 * @brief Squares a value.
	 */
	template<typename T>
	[[nodiscard]] NU_FORCEINLINE constexpr T Square(T value) noexcept
	{
		return value * value;
	}

	/**
	 * @brief Cubes a value.
	 */
	template<typename T>
	[[nodiscard]] NU_FORCEINLINE constexpr T Cube(T value) noexcept
	{
		return value * value * value;
	}

	/**
	 * @brief Returns the sign of a value.
	 *
	 * @return -1, 0 or +1.
	 */
	template<typename T>
	[[nodiscard]] NU_FORCEINLINE constexpr int Sign(T value) noexcept
	{
		return (T(0) < value) - (value < T(0));
	}

	/**
	 * @brief Computes the square root.
	 *
	 * @param value Input value.
	 * @return Square root of the input.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Sqrt(T value) noexcept
	{
		NU_MATH_ASSERT(value >= static_cast<T>(0), "Sqrt: negative input.");

		return std::sqrt(value);
	}

	/**
	 * @brief Raises a value to the specified power.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Pow(T base, T exponent) noexcept
	{
		return std::pow(base, exponent);
	}

	/**
	 * @brief Computes e raised to the specified exponent.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Exp(T value) noexcept
	{
		return std::exp(value);
	}

	/**
	 * @brief Computes the natural logarithm.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Log(T value) noexcept
	{
		NU_MATH_ASSERT(value > static_cast<T>(0), "Log: input must be positive.");

		return std::log(value);
	}

	/**
	 * @brief Computes the base-2 logarithm.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Log2(T value) noexcept
	{
		NU_MATH_ASSERT(value > static_cast<T>(0), "Log2: input must be positive.");

		return std::log2(value);
	}

	/**
	 * @brief Computes the base-10 logarithm.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Log10(T value) noexcept
	{
		NU_MATH_ASSERT(value > static_cast<T>(0), "Log10: input must be positive.");

		return std::log10(value);
	}

	/**
	 * @brief Rounds a value downward.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Floor(T value) noexcept
	{
		return std::floor(value);
	}

	/**
	 * @brief Rounds a value upward.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Ceil(T value) noexcept
	{
		return std::ceil(value);
	}

	/**
	 * @brief Rounds a value to the nearest integer.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Round(T value) noexcept
	{
		return std::round(value);
	}

	/**
	 * @brief Removes the fractional part.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Trunc(T value) noexcept
	{
		return std::trunc(value);
	}

	/**
	 * @brief Returns the fractional part of a value.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Frac(T value) noexcept
	{
		return value - Floor(value);
	}

	/**
	 * @brief Computes the floating-point remainder.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T FMod(T x, T y) noexcept
	{
		NU_MATH_ASSERT(y != static_cast<T>(0), "FMod: divisor must not be zero.");

		return std::fmod(x, y);
	}

	/**
	 * @brief Returns a value with the magnitude of x and the sign of sign.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T CopySign(T x, T sign) noexcept
	{
		return std::copysign(x, sign);
	}

	/**
	 * @brief Computes the reciprocal of a value.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Reciprocal(T value) noexcept
	{
		NU_MATH_ASSERT(value != static_cast<T>(0), "Reciprocal: division by zero.");

		return static_cast<T>(1) / value;
	}

	/**
	 * @brief Computes the reciprocal square root.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T ReciprocalSqrt(T value) noexcept
	{
		NU_MATH_ASSERT(value > static_cast<T>(0), "ReciprocalSqrt: input must be positive.");

		return static_cast<T>(1) / std::sqrt(value);
	}

	/**
	 * @brief Returns the distance between two scalar values.
	 */
	template<typename T>
	[[nodiscard]] NU_FORCEINLINE constexpr T Distance(T a, T b) noexcept
	{
		return Abs(a - b);
	}

	/**
	 * @brief Computes the average of two values.
	 */
	template<typename T>
	[[nodiscard]] NU_FORCEINLINE constexpr T Average(T a, T b) noexcept
	{
		return (a + b) / static_cast<T>(2);
	}

	/**
	 * @brief Snaps a value to the nearest increment.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Snap(T value, T step) noexcept
	{
		NU_MATH_ASSERT(step > static_cast<T>(0), "Snap: step must be greater than zero.");

		return Round(value / step) * step;
	}

	/**
	 * @brief Computes a positive modulo.
	 *
	 * Unlike std::fmod(), the returned value is always in the range [0, divisor).
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Modulo(T value, T divisor) noexcept
	{
		NU_MATH_ASSERT(divisor != static_cast<T>(0), "Modulo: divisor must not be zero.");

		T result = std::fmod(value, divisor);

		if (result < static_cast<T>(0))
		{
			result += divisor;
		}

		return result;
	}

	/**
	 * @brief Wraps a value into the range [minValue, maxValue).
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T Wrap(T value, T minValue, T maxValue) noexcept
	{
		NU_MATH_ASSERT(minValue < maxValue, "Wrap: invalid range.");

		const T range = maxValue - minValue;

		return Modulo(value - minValue, range) + minValue;
	}

	/**
	 * @brief Selects one of two values based on a condition.
	 */
	template<typename T>
	[[nodiscard]] NU_FORCEINLINE constexpr T Select(bool condition, const T& trueValue, const T& falseValue) noexcept
	{
		return condition ? trueValue : falseValue;
	}

	/**
	 * @brief Returns true if the integer is even.
	 */
	template<std::integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr bool IsEven(T value) noexcept
	{
		return (value & static_cast<T>(1)) == static_cast<T>(0);
	}

	/**
	 * @brief Returns true if the integer is odd.
	 */
	template<std::integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr bool IsOdd(T value) noexcept
	{
		return (value & static_cast<T>(1)) != static_cast<T>(0);
	}

	/**
	 * @brief Returns true if value is a multiple of divisor.
	 */
	template<std::integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr bool IsMultipleOf(T value, T divisor) noexcept
	{
		NU_MATH_ASSERT(divisor != static_cast<T>(0), "IsMultipleOf: divisor must not be zero.");

		return (value % divisor) == static_cast<T>(0);
	}

	/**
	 * @brief Returns true if value is divisible by divisor.
	 */
	template<std::integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr bool IsDivisibleBy(T value, T divisor) noexcept
	{
		return IsMultipleOf(value, divisor);
	}

} // namespace NuMath
