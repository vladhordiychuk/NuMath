// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Detail/SIMD/SimdBackend.hpp>

namespace NuMath::TransformAPI
{
	/**
	 * @brief Transform storage structure.
	 */
	using Impl = Simd::MathBackend;

	/**
	 * @brief Backend SIMD representation of a 3D transform (position, rotation, scale).
	 */
	using NuTransform = Impl::NuTransform;

	/**
	 * @brief Returns the identity transform (zero position, identity rotation, unit scale).
	 */
	[[nodiscard]] NU_FORCEINLINE NuTransform NU_VECTORCALL Identity() noexcept
	{
		return Impl::TransformIdentity();
	}

	/**
	 * @brief Creates a transform from position, rotation quaternion, and scale vectors.
	 */
	[[nodiscard]] NU_FORCEINLINE NuTransform NU_VECTORCALL Create(Impl::NuVec4 position, Impl::NuVec4 rotation, Impl::NuVec4 scale) noexcept
	{
		return Impl::TransformCreate(position, rotation, scale);
	}

	/**
	 * @brief Sets the translation component of the transform.
	 */
	NU_FORCEINLINE void NU_VECTORCALL SetPosition(NuTransform& t, Impl::NuVec4 position) noexcept
	{
		Impl::TransformSetPosition(t, position);
	}

	/**
	 * @brief Sets the rotation quaternion of the transform.
	 */
	NU_FORCEINLINE void NU_VECTORCALL SetRotation(NuTransform& t, Impl::NuVec4 rotation) noexcept
	{
		Impl::TransformSetRotation(t, rotation);
	}

	/**
	 * @brief Sets the scale component of the transform.
	 */
	NU_FORCEINLINE void NU_VECTORCALL SetScale(NuTransform& t, Impl::NuVec4 scale) noexcept
	{
		Impl::TransformSetScale(t, scale);
	}

	/**
	 * @brief Returns the translation component of the transform.
	 */
	[[nodiscard]] NU_FORCEINLINE Impl::NuVec4 NU_VECTORCALL GetPosition(NuTransform t) noexcept
	{
		return Impl::TransformGetPosition(t);
	}

	/**
	 * @brief Returns the rotation quaternion of the transform.
	 */
	[[nodiscard]] NU_FORCEINLINE Impl::NuVec4 NU_VECTORCALL GetRotation(NuTransform t) noexcept
	{
		return Impl::TransformGetRotation(t);
	}

	/**
	 * @brief Returns the scale component of the transform.
	 */
	[[nodiscard]] NU_FORCEINLINE Impl::NuVec4 NU_VECTORCALL GetScale(NuTransform t) noexcept
	{
		return Impl::TransformGetScale(t);
	}

	/**
	 * @brief Converts the transform into a 4x4 TRS transformation matrix.
	 */
	[[nodiscard]] NU_FORCEINLINE Impl::NuMat4 NU_VECTORCALL ToMatrix(NuTransform t) noexcept
	{
		return Impl::TransformToMatrix(t);
	}

	/**
	 * @brief Converts the transform into its inverse 4x4 transformation matrix.
	 */
	[[nodiscard]] NU_FORCEINLINE Impl::NuMat4 NU_VECTORCALL ToInverseMatrix(NuTransform t) noexcept
	{
		return Impl::TransformToInverseMatrix(t);
	}

	/**
	 * @brief Computes the inverse of the given transform.
	 */
	[[nodiscard]] NU_FORCEINLINE NuTransform NU_VECTORCALL Inverse(NuTransform t) noexcept
	{
		return Impl::TransformInverse(t);
	}

	/**
	 * @brief Combines a parent transform with a child transform (parent * child).
	 */
	[[nodiscard]] NU_FORCEINLINE NuTransform NU_VECTORCALL Combine(NuTransform parent, NuTransform child) noexcept
	{
		return Impl::TransformCombine(parent, child);
	}

	/**
	 * @brief Transforms a 3D point (applies scale, rotation, and translation).
	 */
	[[nodiscard]] NU_FORCEINLINE Impl::NuVec4 NU_VECTORCALL TransformPoint(NuTransform t, Impl::NuVec4 point) noexcept
	{
		return Impl::TransformPoint(t, point);
	}

	/**
	 * @brief Transforms a 3D direction vector (applies scale and rotation, ignoring translation).
	 */
	[[nodiscard]] NU_FORCEINLINE Impl::NuVec4 NU_VECTORCALL TransformDirection(NuTransform t, Impl::NuVec4 direction) noexcept
	{
		return Impl::TransformDirection(t, direction);
	}

	/**
	 * @brief Returns the local forward basis vector of the transform.
	 */
	[[nodiscard]] NU_FORCEINLINE Impl::NuVec4 NU_VECTORCALL GetForward(NuTransform t) noexcept
	{
		return Impl::TransformGetForward(t);
	}

	/**
	 * @brief Returns the local up basis vector of the transform.
	 */
	[[nodiscard]] NU_FORCEINLINE Impl::NuVec4 NU_VECTORCALL GetUp(NuTransform t) noexcept
	{
		return Impl::TransformGetUp(t);
	}

	/**
	 * @brief Returns the local right basis vector of the transform.
	 */
	[[nodiscard]] NU_FORCEINLINE Impl::NuVec4 NU_VECTORCALL GetRight(NuTransform t) noexcept
	{
		return Impl::TransformGetRight(t);
	}

	/**
	 * @brief Linearly interpolates position/scale and spherically interpolates rotation between two transforms.
	 */
	[[nodiscard]] NU_FORCEINLINE NuTransform NU_VECTORCALL Lerp(NuTransform a, NuTransform b, float t) noexcept
	{
		return Impl::TransformLerp(a, b, t);
	}

	/**
	 * @brief Creates a pure translation transform.
	 */
	[[nodiscard]] NU_FORCEINLINE NuTransform NU_VECTORCALL Translation(Impl::NuVec4 position) noexcept
	{
		return Impl::TransformTranslation(position);
	}

	/**
	 * @brief Creates a pure rotation transform from a quaternion.
	 */
	[[nodiscard]] NU_FORCEINLINE NuTransform NU_VECTORCALL Rotation(Impl::NuVec4 rotation) noexcept
	{
		return Impl::TransformRotation(rotation);
	}

	/**
	 * @brief Creates a pure scale transform.
	 */
	[[nodiscard]] NU_FORCEINLINE NuTransform NU_VECTORCALL Scale(Impl::NuVec4 scale) noexcept
	{
		return Impl::TransformScale(scale);
	}

	/**
	 * @brief Checks whether two transforms are equal within NU_EPSILON.
	 */
	[[nodiscard]] NU_FORCEINLINE bool NU_VECTORCALL Equal(NuTransform a, NuTransform b) noexcept
	{
		return Impl::TransformEqual(a, b);
	}

} // namespace NuMath::TransformAPI
