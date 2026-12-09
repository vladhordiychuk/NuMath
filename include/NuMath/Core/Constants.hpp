// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <limits>

#ifdef min
	#undef min
#endif
#ifdef max
	#undef max
#endif

namespace NuMath
{
	template <typename T>
	inline constexpr T NU_PI = static_cast<T>(3.14159265358979323846);

	template <typename T>
	inline constexpr T NU_TWO_PI  = NU_PI<T> * static_cast<T>(2);

	template <typename T>
	inline constexpr T NU_HALF_PI = NU_PI<T> * static_cast<T>(0.5);

	template <typename T>
	inline constexpr T NU_QUARTER_PI = NU_PI<T> * static_cast<T>(0.25);

	template <typename T>
	inline constexpr T NU_INV_PI = static_cast<T>(1) / NU_PI<T>;

	template<typename T>
	inline constexpr T NU_INV_TWO_PI = static_cast<T>(1) / NU_TWO_PI<T>;

	template <typename T>
	inline constexpr T NU_DEG_TO_RAD = NU_PI<T> / static_cast<T>(180);

	template <typename T>
	inline constexpr T NU_RAD_TO_DEG = static_cast<T>(180) / NU_PI<T>;

	template<typename T>
	inline constexpr T NU_E = static_cast<T>(2.7182818284590452353602874713527);

	template<typename T>
	inline constexpr T NU_SQRT2 = static_cast<T>(1.4142135623730950488);

	template<typename T>
	inline constexpr T NU_INV_SQRT2 = static_cast<T>(0.7071067811865475244);

	template<typename T>
	inline constexpr T NU_SQRT3 = static_cast<T>(1.7320508075688772935);

	template<typename T>
	inline constexpr T NU_INV_SQRT3 = static_cast<T>(0.5773502691896257645);

	template<typename T>
	inline constexpr T NU_SQRT5 = static_cast<T>(2.2360679774997896964);

	template<typename T>
	inline constexpr T NU_INV_SQRT5 = static_cast<T>(0.4472135954999579393);

	template <typename T>
	inline constexpr T NU_EPSILON = std::numeric_limits<T>::epsilon();

	template <typename T>
	inline constexpr T NU_DIVISION_EPSILON = static_cast<T>(1e-6);

	template <typename T>
	inline constexpr T NU_SLERP_LINEAR_THRESHOLD = static_cast<T>(0.9995);

	template <typename T>
	inline constexpr T NU_SRGB_GAMMA = static_cast<T>(2.2);

	template <typename T>
	inline constexpr T NU_MAX = std::numeric_limits<T>::max();

	template <typename T>
	inline constexpr T NU_MIN = std::numeric_limits<T>::lowest();

	template <typename T>
	inline constexpr T NU_POSITIVE_MIN = std::numeric_limits<T>::min();

	template <typename T>
	inline constexpr T NU_INF = std::numeric_limits<T>::infinity();

	template <typename T>
	inline constexpr T NU_NAN_VALUE = std::numeric_limits<T>::quiet_NaN();

	template <typename T>
	inline constexpr T NU_SMALL_NUMBER = static_cast<T>(1e-8);

	template <typename T>
	inline constexpr T NU_KINDA_SMALL_NUMBER = static_cast<T>(1e-4);

	template <typename T>
	inline constexpr T NU_ONE_SECOND = static_cast<T>(1.0);

	template <typename T>
	inline constexpr T NU_HALF_SECOND = static_cast<T>(0.5);

	template <typename T>
	inline constexpr T NU_MS_TO_SEC = static_cast<T>(0.001);

	template <typename T>
	inline constexpr T NU_SEC_TO_MS = static_cast<T>(1000.0);

	template<typename T>
	inline constexpr T NU_LN2 = static_cast<T>(0.6931471805599453094);

	template<typename T>
	inline constexpr T NU_LN10 = static_cast<T>(2.3025850929940456840);

	template<typename T>
	inline constexpr T NU_LOG2E = static_cast<T>(1.4426950408889634074);

	template<typename T>
	inline constexpr T NU_LOG10E = static_cast<T>(0.4342944819032518276);

} // namespace NuMath
