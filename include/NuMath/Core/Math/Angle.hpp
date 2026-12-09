// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Core/Common.hpp>
#include <NuMath/Core/Constants.hpp>
#include <NuMath/Core/Math/Arithmetic.hpp>
#include <NuMath/Core/Math/FloatingPoint.hpp>

#include <concepts>

namespace NuMath
{
	/**
	 * @brief Converts degrees to radians.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE constexpr T DegreesToRadians(T degrees) noexcept
	{
		return degrees * NU_DEG_TO_RAD<T>;
	}

	/**
	 * @brief Converts radians to degrees.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE constexpr T RadiansToDegrees(T radians) noexcept
	{
		return radians * NU_RAD_TO_DEG<T>;
	}

	/**
	 * @brief Wraps an angle in degrees to the range [0, 360).
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T WrapDegrees(T angle) noexcept
	{
		return Wrap(angle, static_cast<T>(0), static_cast<T>(360));
	}

	/**
	 * @brief Wraps an angle in radians to the range [0, 2π).
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T WrapRadians(T angle) noexcept
	{
		return Wrap(angle, static_cast<T>(0), NU_TWO_PI<T>);
	}

	/**
	 * @brief Normalizes an angle in degrees to [-180, 180).
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T NormalizeDegrees(T angle) noexcept
	{
		angle = WrapDegrees(angle);

		if (angle >= static_cast<T>(180))
		{
			angle -= static_cast<T>(360);
		}

		return angle;
	}

	/**
	 * @brief Normalizes an angle in radians to [-π, π).
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T NormalizeRadians(T angle) noexcept
	{
		angle = WrapRadians(angle);

		if (angle >= NU_PI<T>)
		{
			angle -= NU_TWO_PI<T>;
		}

		return angle;
	}

	/**
	 * @brief Returns the shortest signed angular distance in degrees.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T DeltaDegrees(T from, T to) noexcept
	{
		return NormalizeDegrees(to - from);
	}

	/**
	 * @brief Returns the shortest signed angular distance in radians.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T DeltaRadians(T from, T to) noexcept
	{
		return NormalizeRadians(to - from);
	}

	/**
	 * @brief Linearly interpolates between two angles in degrees
	 *        using the shortest rotation path.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T LerpDegrees(T from, T to, T alpha) noexcept
	{
		return NormalizeDegrees(from + DeltaDegrees(from, to) * alpha);
	}

	/**
	 * @brief Linearly interpolates between two angles in radians
	 *        using the shortest rotation path.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE T LerpRadians(T from, T to, T alpha) noexcept
	{
		return NormalizeRadians(from + DeltaRadians(from, to) * alpha);
	}

	/**
	 * @brief Checks whether two angles in degrees are nearly equal.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE bool IsNearlyEqualDegrees(T a, T b, T epsilon = NU_KINDA_SMALL_NUMBER<T>) noexcept
	{
		return IsNearlyZero(DeltaDegrees(a, b), epsilon);
	}

	/**
	 * @brief Checks whether two angles in radians are nearly equal.
	 */
	template<std::floating_point T>
	[[nodiscard]] NU_FORCEINLINE bool IsNearlyEqualRadians(T a, T b, T epsilon = NU_KINDA_SMALL_NUMBER<T>) noexcept
	{
		return IsNearlyZero(DeltaRadians(a, b), epsilon);
	}

} // namespace NuMath
