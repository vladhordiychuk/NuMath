// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Detail/SIMD/SimdBackend.hpp>
#include <NuMath/Algebra/Vector/VectorAPI.hpp>

namespace NuMath::QuaternionAPI
{
	using Impl = Simd::MathBackend;

	using NuQuat = Impl::NuVec4;

	using NuVec4 = Impl::NuVec4;

	// =============================================
	// Basic operations (reuse from VectorAPI)
	// =============================================

	using VectorAPI::Load;
	using VectorAPI::Store;

	[[nodiscard]] NU_FORCEINLINE NuQuat NU_VECTORCALL Load(const QuatStorage& q) noexcept
	{
		return VectorAPI::Load(reinterpret_cast<const Vec4Storage&>(q));
	}

	NU_FORCEINLINE void NU_VECTORCALL Store(QuatStorage& dst, NuQuat q) noexcept
	{
		VectorAPI::Store(reinterpret_cast<Vec4Storage&>(dst), q);
	}

	using VectorAPI::Set;
	using VectorAPI::SetAll;
	using VectorAPI::Add;
	using VectorAPI::Sub;
	using VectorAPI::Div4;
	using VectorAPI::Lerp;
	using VectorAPI::Min;
	using VectorAPI::Max;
	using VectorAPI::GetX;
	using VectorAPI::GetY;
	using VectorAPI::GetZ;
	using VectorAPI::GetW;
	using VectorAPI::SetX;
	using VectorAPI::SetY;
	using VectorAPI::SetZ;
	using VectorAPI::SetW;
	using VectorAPI::Equal;
	using VectorAPI::NearEqual;
	using VectorAPI::Length4;
	using VectorAPI::Normalize4;
	using VectorAPI::Dot4;

	// =============================================
	// Quaternion-specific operations
	// =============================================

	/**
	 * @brief Returns the identity quaternion (0, 0, 0, 1).
	 */
	[[nodiscard]] NU_FORCEINLINE NuQuat NU_VECTORCALL Identity() noexcept
	{
		return Impl::QuatIdentity();
	}

	/**
	 * @brief Computes the conjugate (-x, -y, -z, w) of a quaternion.
	 */
	[[nodiscard]] NU_FORCEINLINE NuQuat NU_VECTORCALL Conjugate(NuQuat q) noexcept
	{
		return Impl::QuatConjugate(q);
	}

	/**
	 * @brief Computes the multiplicative inverse of a quaternion.
	 */
	[[nodiscard]] NU_FORCEINLINE NuQuat NU_VECTORCALL Inverse(NuQuat q) noexcept
	{
		return Impl::QuatInverse(q);
	}

	/**
	 * @brief Computes the Hamilton product of two quaternions (a * b).
	 */
	[[nodiscard]] NU_FORCEINLINE NuQuat NU_VECTORCALL Mul(NuQuat a, NuQuat b) noexcept
	{
		return Impl::QuatMul(a, b);
	}

	/**
	 * @brief Scales all components of a quaternion by a scalar value.
	 */
	[[nodiscard]] NU_FORCEINLINE NuQuat NU_VECTORCALL Mul(NuQuat a, float scalar) noexcept
	{
		return Impl::Mul(a, Impl::SetAll(scalar));
	}

	/**
	 * @brief Rotates a 3D vector by a unit quaternion.
	 */
	[[nodiscard]] NU_FORCEINLINE NuQuat NU_VECTORCALL RotateVector(NuQuat q, NuVec4 v) noexcept
	{
		return Impl::QuatRotateVector(q, v);
	}

	/**
	 * @brief Creates a rotation quaternion from an axis vector and angle in radians.
	 */
	[[nodiscard]] NU_FORCEINLINE NuQuat NU_VECTORCALL FromAxisAngle(NuQuat axis, float angleRadians) noexcept
	{
		return Impl::QuatFromAxisAngle(axis, angleRadians);
	}

	/**
	 * @brief Creates a rotation quaternion from Euler angles (pitch, yaw, roll in radians).
	 */
	[[nodiscard]] NU_FORCEINLINE NuQuat NU_VECTORCALL FromEuler(float pitch, float yaw, float roll) noexcept
	{
		return Impl::QuatFromEuler(pitch, yaw, roll);
	}

	/**
	 * @brief Performs spherical linear interpolation (SLERP) between two quaternions.
	 */
	[[nodiscard]] NU_FORCEINLINE NuQuat NU_VECTORCALL Slerp(NuQuat a, NuQuat b, float t) noexcept
	{
		return Impl::Slerp(a, b, t);
	}

} // namespace NuMath::QuaternionAPI
