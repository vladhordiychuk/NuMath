// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Detail/SIMD/SimdBackend.hpp>
#include <NuMath/Core/StorageTypes.hpp>
#include <NuMath/Core/Math/Math.hpp>

namespace NuMath::MatrixAPI
{
	using Impl = NuMath::Simd::MathBackend;

	// =============================================
	// Type definitions
	// =============================================

	/**
	 *
	 */
	using NuMat4 = Impl::NuMat4;

	/**
	 *
	 */
	using NuMat3 = Impl::NuMat3;

	/**
	 *
	 */
	using NuMat2 = Impl::NuMat2;

	/**
	 *
	 */
	using NuVec4 = Impl::NuVec4;

	// =============================================
	// NuMat4
	// =============================================

	/**
	 * @brief Create Identity Matrix.
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat4 NU_VECTORCALL SetIdentityMatrix4x4() noexcept
	{
		return Impl::SetIdentityMatrix4x4();
	}

	/**
	 * @brief Load from Mat4Storage.
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat4 NU_VECTORCALL Load(const Mat4Storage& mat) noexcept
	{
		return Impl::Load(mat);
	}

	/**
	 * @brief Store to Mat4Storage.
	 */
	NU_FORCEINLINE void NU_VECTORCALL Store(Mat4Storage& dst, NuMat4 mat) noexcept
	{
		Impl::Store(dst, mat);
	}

	/**
	 * @brief Stream to Mat4Storage using non-temporal writes.
	 */
	NU_FORCEINLINE void NU_VECTORCALL Stream(Mat4Storage& dst, NuMat4 mat) noexcept
	{
		Impl::Stream(dst, mat);
	}

	/**
	 * @brief Memory fence for non-temporal streaming stores.
	 */
	NU_FORCEINLINE void NU_VECTORCALL SFence() noexcept
	{
		Impl::SFence();
	}

	/**
	 *
	 */
	NU_FORCEINLINE void NU_VECTORCALL SetColumn(NuMat4& m, int col, NuVec4 v) noexcept
	{
		Impl::SetColumn(m, col, v);
	}

	/**
	 *
	 */
	NU_FORCEINLINE void NU_VECTORCALL SetRow(NuMat4& m, int row, NuVec4 v) noexcept
	{
		Impl::SetRow(m, row, v);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat4 NU_VECTORCALL Transpose(NuMat4 mat) noexcept
	{
		return Impl::Transpose(mat);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat4 NU_VECTORCALL Add(NuMat4 a, NuMat4 b) noexcept
	{
		return Impl::Add(a, b);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat4 NU_VECTORCALL Sub(NuMat4 a, NuMat4 b) noexcept
	{
		return Impl::Sub(a, b);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat4 NU_VECTORCALL Mul(NuMat4 a, const NuMat4& b) noexcept
	{
		return Impl::Mul(a, b);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuVec4 NU_VECTORCALL Mul(NuMat4 a, NuVec4 b) noexcept
	{
		return Impl::Mul(a, b);
	}
	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat4 NU_VECTORCALL FromRows(NuVec4 r0, NuVec4 r1, NuVec4 r2, NuVec4 r3) noexcept
	{
		return Impl::FromRows(r0, r1, r2, r3);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat4 NU_VECTORCALL FromColumns(NuVec4 c0, NuVec4 c1, NuVec4 c2, NuVec4 c3) noexcept
	{
		return Impl::FromColumns(c0, c1, c2, c3);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE float NU_VECTORCALL Determinant(NuMat4 m) noexcept
	{
		return Impl::Determinant(m);
	}


	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat4 NU_VECTORCALL Inverse(NuMat4 m) noexcept
	{
		return Impl::Inverse(m);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat4 NU_VECTORCALL CreateTranslation(NuVec4 v) noexcept
	{
		return Impl::CreateTranslation(v);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat4 NU_VECTORCALL CreateScale4x4(NuVec4 scale) noexcept
	{
		return Impl::CreateScale4x4(scale);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat4 NU_VECTORCALL CreateRotation4x4(NuVec4 quat) noexcept
	{
		return Impl::CreateRotation4x4(quat);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat4 NU_VECTORCALL CreateLookAt(NuVec4 eye, NuVec4 target, NuVec4 up) noexcept
	{
		return Impl::CreateLookAt(eye, target, up);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat4 NU_VECTORCALL CreatePerspective(float fovY, float aspect, float nearZ, float farZ) noexcept
	{
		return Impl::CreatePerspective(fovY, aspect, nearZ, farZ);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat4 NU_VECTORCALL CreateOrthographic(float left, float right, float bottom, float top, float nearZ, float farZ) noexcept
	{
		return Impl::CreateOrthographic(left, right, bottom, top, nearZ, farZ);
	}

	/**
	 * @brief Decomposes transformation matrix into translation, rotation and scale.
	 */
	NU_FORCEINLINE void NU_VECTORCALL Decompose(NuMat4 m, NuVec4& translation, NuVec4& rotation, NuVec4& scale) noexcept
	{
		Impl::Decompose(m, translation, rotation, scale);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE bool NU_VECTORCALL IsIdentity(NuMat4 m, float epsilon = NU_EPSILON<float>) noexcept
	{
		return Impl::IsIdentity(m, epsilon);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE bool NU_VECTORCALL Equal(NuMat4 a, NuMat4 b) noexcept
	{
		return Impl::Equal(a, b);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE bool NU_VECTORCALL NearEqual(NuMat4 a, NuMat4 b, float epsilon = NU_EPSILON<float>) noexcept
	{
		return Impl::NearEqual(a, b, epsilon);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuVec4 NU_VECTORCALL GetColumn(NuMat4 m, int index) noexcept
	{
		return Impl::GetColumn(m, index);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuVec4 NU_VECTORCALL GetRow(NuMat4 m, int index) noexcept
	{
		return Impl::GetRow(m, index);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE float NU_VECTORCALL Access(const NuMat4& m, int row, int col) noexcept
	{
		return Impl::Access(m, row, col);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE float& NU_VECTORCALL Access(NuMat4& m, int row, int col) noexcept
	{
		return Impl::Access(m, row, col);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE const float* NU_VECTORCALL Data(const NuMat4& m) noexcept
	{
		return Impl::Data(m);
	}

	// =============================================
	// Matrix3x3
	// =============================================

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat3 NU_VECTORCALL SetIdentityMatrix3x3() noexcept
	{
		return Impl::SetIdentityMatrix3x3();
	}

	/**
	 * @brief Load from Mat3Storage.
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat3 NU_VECTORCALL Load(const Mat3Storage& mat) noexcept
	{
		return Impl::Load(mat);
	}

	/**
	 * @brief Store to Mat3Storage.
	 */
	NU_FORCEINLINE void NU_VECTORCALL Store(Mat3Storage& dst, NuMat3 mat) noexcept
	{
		Impl::Store(dst, mat);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat3 NU_VECTORCALL Add(NuMat3 a, NuMat3 b) noexcept
	{
		return Impl::Add(a, b);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat3 NU_VECTORCALL Sub(NuMat3 a, NuMat3 b) noexcept
	{
		return Impl::Sub(a, b);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat3 NU_VECTORCALL Mul(NuMat3 a, NuMat3 b) noexcept
	{
		return Impl::Mul(a, b);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuVec4 NU_VECTORCALL Mul(NuMat3 a, NuVec4 v) noexcept
	{
		return Impl::Mul(a, v);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat3 NU_VECTORCALL Transpose(NuMat3 m) noexcept
	{
		return Impl::Transpose(m);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat3 NU_VECTORCALL FromRows(NuVec4 r0, NuVec4 r1, NuVec4 r2) noexcept
	{
		return Impl::FromRows(r0, r1, r2);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat3 NU_VECTORCALL FromColumns(NuVec4 c0, NuVec4 c1, NuVec4 c2) noexcept
	{
		return Impl::FromColumns(c0, c1, c2);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE float NU_VECTORCALL Determinant(NuMat3 m) noexcept
	{
		return Impl::Determinant(m);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat3 NU_VECTORCALL Inverse(NuMat3 m) noexcept
	{
		return Impl::Inverse(m);
	}

	/**
	 * @brief Creates a 3x3 rotation matrix from a unit quaternion.
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat3 NU_VECTORCALL CreateRotation3x3(NuVec4 quat) noexcept
	{
		return Impl::CreateRotation3x3(quat);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat3 NU_VECTORCALL CreateScale3x3(NuVec4 scale) noexcept
	{
		return Impl::CreateScale3x3(scale);
	}

	/**
	 * @brief Checks whether two 3x3 matrices are equal within NU_EPSILON.
	 */
	[[nodiscard]] NU_FORCEINLINE bool NU_VECTORCALL Equal(NuMat3 a, NuMat3 b) noexcept
	{
		return Impl::Equal(a, b);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE bool NU_VECTORCALL NearEqual(NuMat3 a, NuMat3 b, float epsilon = NU_EPSILON<float>) noexcept
	{
		return Impl::NearEqual(a, b, epsilon);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE bool NU_VECTORCALL IsIdentity(NuMat3 m, float epsilon = NU_EPSILON<float>) noexcept
	{
		return Impl::IsIdentity(m, epsilon);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuVec4 NU_VECTORCALL GetColumn(NuMat3 m, int index) noexcept
	{
		return Impl::GetColumn(m, index);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuVec4 NU_VECTORCALL GetRow(NuMat3 m, int index) noexcept
	{
		return Impl::GetRow(m, index);
	}

	/**
	 *
	 */
	NU_FORCEINLINE void NU_VECTORCALL SetColumn(NuMat3& m, int index, NuVec4 v) noexcept
	{
		Impl::SetColumn(m, index, v);
	}

	/**
	 *
	 */
	NU_FORCEINLINE void NU_VECTORCALL SetRow(NuMat3& m, int index, NuVec4 v) noexcept
	{
		Impl::SetRow(m, index, v);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE float NU_VECTORCALL Access(const NuMat3& m, int row, int col) noexcept
	{
		return Impl::Access(m, row, col);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE float& NU_VECTORCALL Access(NuMat3& m, int row, int col) noexcept
	{
		return Impl::Access(m, row, col);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE const float* NU_VECTORCALL Data(const NuMat3& m) noexcept
	{
		return Impl::Data(m);
	}

	// =============================================
	// Matrix2x2
	// =============================================

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat2 NU_VECTORCALL SetIdentityMatrix2x2() noexcept
	{
		return Impl::SetIdentityMatrix2x2();
	}

	/**
	 * @brief Load from Mat2Storage.
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat2 NU_VECTORCALL Load(const Mat2Storage& mat) noexcept
	{
		return Impl::Load(mat);
	}

	/**
	 * @brief Store to Mat2Storage.
	 */
	NU_FORCEINLINE void NU_VECTORCALL Store(Mat2Storage& dst, NuMat2 mat) noexcept
	{
		Impl::Store(dst, mat);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat2 NU_VECTORCALL Add(NuMat2 a, NuMat2 b) noexcept
	{
		return Impl::Add(a, b);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat2 NU_VECTORCALL Sub(NuMat2 a, NuMat2 b) noexcept
	{
		return Impl::Sub(a, b);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat2 NU_VECTORCALL Mul(NuMat2 a, NuMat2 b) noexcept
	{
		return Impl::Mul(a, b);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuVec4 NU_VECTORCALL Mul(NuMat2 a, NuVec4 v) noexcept
	{
		return Impl::Mul(a, v);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat2 NU_VECTORCALL Transpose(NuMat2 m) noexcept
	{
		return Impl::Transpose(m);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat2 NU_VECTORCALL FromRows(NuVec4 r0, NuVec4 r1) noexcept
	{
		return Impl::FromRows(r0, r1);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat2 NU_VECTORCALL FromColumns(NuVec4 c0, NuVec4 c1) noexcept
	{
		return Impl::FromColumns(c0, c1);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE float NU_VECTORCALL Determinant(NuMat2 m) noexcept
	{
		return Impl::Determinant(m);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat2 NU_VECTORCALL Inverse(NuMat2 m) noexcept
	{
		return Impl::Inverse(m);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat2 NU_VECTORCALL CreateRotation2x2(float angleRadians) noexcept
	{
		return Impl::CreateRotation2x2(angleRadians);
	}

	/**
	 * @brief Creates a 2x2 scale matrix from a scale vector.
	 */
	[[nodiscard]] NU_FORCEINLINE NuMat2 NU_VECTORCALL CreateScale2x2(NuVec4 scale) noexcept
	{
		return Impl::CreateScale2x2(scale);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE bool NU_VECTORCALL Equal(NuMat2 a, NuMat2 b) noexcept
	{
		return Impl::Equal(a, b);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE bool NU_VECTORCALL NearEqual(NuMat2 a, NuMat2 b, float epsilon = NU_EPSILON<float>) noexcept
	{
		return Impl::NearEqual(a, b, epsilon);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE bool NU_VECTORCALL IsIdentity(NuMat2 m, float epsilon = NU_EPSILON<float>) noexcept
	{
		return Impl::IsIdentity(m, epsilon);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuVec4 NU_VECTORCALL GetColumn(NuMat2 m, int index) noexcept
	{
		return Impl::GetColumn(m, index);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE NuVec4 NU_VECTORCALL GetRow(NuMat2 m, int index) noexcept
	{
		return Impl::GetRow(m, index);
	}

	/**
	 *
	 */
	NU_FORCEINLINE void NU_VECTORCALL SetColumn(NuMat2& m, int index, NuVec4 v) noexcept
	{
		Impl::SetColumn(m, index, v);
	}

	/**
	 *
	 */
	NU_FORCEINLINE void NU_VECTORCALL SetRow(NuMat2& m, int index, NuVec4 v) noexcept
	{
		Impl::SetRow(m, index, v);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE float NU_VECTORCALL Access(const NuMat2& m, int row, int col) noexcept
	{
		return Impl::Access(m, row, col);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE float& NU_VECTORCALL Access(NuMat2& m, int row, int col) noexcept
	{
		return Impl::Access(m, row, col);
	}

	/**
	 *
	 */
	[[nodiscard]] NU_FORCEINLINE const float* NU_VECTORCALL Data(const NuMat2& m) noexcept
	{
		return Impl::Data(m);
	}

} // namespace NuMath::MatrixAPI
