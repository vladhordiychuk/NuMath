// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Algebra/Matrix/MatrixAPI.hpp>
#include <NuMath/Algebra/Quaternion/Quaternion.hpp>
#include <NuMath/Algebra/Vector/Vector4.hpp>
#include <NuMath/Algebra/Vector/Vector3.hpp>
#include <NuMath/Core/Common.hpp>

#include <sstream>
#include <iomanip>

namespace NuMath
{
	/**
	 * @brief A 4x4 matrix aligned to a 16-byte boundary for SIMD operations.
	 *
	 * Stores data in a format optimized for MatrixAPI (likely row-major or
	 * column-major depending on the API implementation).
	 * Provides an interface for standard matrix operations.
	 */
	class alignas(16) Matrix4x4
	{
	public:
		/**
		 * @brief Default constructor.
		 *
		 * Initializes the matrix to an identity matrix.
		 */
		NU_FORCEINLINE Matrix4x4() noexcept
			: m_data(MatrixAPI::SetIdentityMatrix4x4())
		{
		}

		/**
		 * @brief Constructs a matrix from 16 scalar values.
		 *
		 * Assumes the values are provided in row-major order.
		 * (m00, m01, m02, m03, ...)
		 *
		 * @param m00 Element at row 0, column 0.
		 * @param m01 Element at row 0, column 1.
		 * @param m02 Element at row 0, column 2.
		 * @param m03 Element at row 0, column 3.
		 * @param m10 Element at row 1, column 0.
		 * @param m11 Element at row 1, column 1.
		 * @param m12 Element at row 1, column 2.
		 * @param m13 Element at row 1, column 3.
		 * @param m20 Element at row 2, column 0.
		 * @param m21 Element at row 2, column 1.
		 * @param m22 Element at row 2, column 2.
		 * @param m23 Element at row 2, column 3.
		 * @param m30 Element at row 3, column 0.
		 * @param m31 Element at row 3, column 1.
		 * @param m32 Element at row 3, column 2.
		 * @param m33 Element at row 3, column 3.
		 */
		NU_FORCEINLINE Matrix4x4(float m00, float m01, float m02, float m03,
								 float m10, float m11, float m12, float m13,
								 float m20, float m21, float m22, float m23,
								 float m30, float m31, float m32, float m33) noexcept
		{
			Vector4 row0(m00, m01, m02, m03);
			Vector4 row1(m10, m11, m12, m13);
			Vector4 row2(m20, m21, m22, m23);
			Vector4 row3(m30, m31, m32, m33);

			m_data = MatrixAPI::FromRows(row0.SimdData(), row1.SimdData(), row2.SimdData(), row3.SimdData());
		}

		/**
		 * @brief Constructs a matrix from four row vectors.
		 *
		 * @param row0 The first row (m00, m01, m02, m03).
		 * @param row1 The second row (m10, m11, m12, m13).
		 * @param row2 The third row (m20, m21, m22, m23).
		 * @param row3 The fourth row (m30, m31, m32, m33).
		 */
		NU_FORCEINLINE Matrix4x4(const Vector4& row0, const Vector4& row1, const Vector4& row2, const Vector4& row3) noexcept
			: m_data(MatrixAPI::FromRows(row0.SimdData(), row1.SimdData(), row2.SimdData(), row3.SimdData()))
		{
		}

		/**
		 * @brief Private constructor to create a matrix from the internal API type.
		 *
		 * @param simdData Data in MatrixAPI::NuMat4 format.
		 */
		NU_FORCEINLINE Matrix4x4(const MatrixAPI::NuMat4& simdData) noexcept
			: m_data(simdData)
		{
		}

		/**
		 * @brief Default copy constructor.
		 */
		NU_FORCEINLINE Matrix4x4(const Matrix4x4& /*other*/) noexcept = default;

		/**
		 * @brief Default move constructor.
		 */
		NU_FORCEINLINE Matrix4x4(Matrix4x4&& /*other*/) noexcept = default;

		/**
         * @brief Default copy assignment operator.
         */
		NU_FORCEINLINE Matrix4x4& operator=(const Matrix4x4& /*other*/) noexcept = default;

		/**
         * @brief Default move assignment operator.
         */
		NU_FORCEINLINE Matrix4x4& operator=(Matrix4x4&& /*other*/) noexcept = default;

		/**
		 * @brief Default destructor.
		 */
		~Matrix4x4() = default;

		/**
		 * @brief Returns an identity matrix.
		 *
		 * @return An identity matrix.
		 */
		[[nodiscard]] NU_FORCEINLINE  static Matrix4x4 Identity() noexcept
		{
			return Matrix4x4(MatrixAPI::SetIdentityMatrix4x4());
		}

		/**
		 * @brief Creates a matrix from four row vectors.
		 *
		 * @param row0 The first row.
		 * @param row1 The second row.
		 * @param row2 The third row.
		 * @param row3 The fourth row.
		 *
		 * @return A new matrix.
		 */
		[[nodiscard]] NU_FORCEINLINE static Matrix4x4 FromRows(const Vector4& row0, const Vector4& row1,
															   const Vector4& row2, const Vector4& row3) noexcept
		{
			return Matrix4x4(MatrixAPI::FromRows(row0.SimdData(), row1.SimdData(), row2.SimdData(), row3.SimdData()));
		}

		/**
		 * @brief Creates a matrix from four column vectors.
		 *
		 * @param col0 The first column.
		 * @param col1 The second column.
		 * @param col2 The third column.
		 * @param col3 The fourth column.
		 *
		 * @return A new matrix.
		 */
		[[nodiscard]] NU_FORCEINLINE static Matrix4x4 FromColumns(const Vector4& col0, const Vector4& col1,
																  const Vector4& col2, const Vector4& col3) noexcept
		{
			return Matrix4x4(MatrixAPI::FromColumns(col0.SimdData(), col1.SimdData(), col2.SimdData(), col3.SimdData()));
		}

		/**
		 * @brief Multiplies this matrix by another matrix.
		 *
		 * @param other The right-hand side matrix.
		 *
		 * @return The result of the multiplication (this * other).
		 */
		[[nodiscard]] NU_FORCEINLINE Matrix4x4 operator*(const Matrix4x4& other) const noexcept
		{
			return Matrix4x4(MatrixAPI::Mul(m_data, other.m_data));
		}

		/**
		 * @brief Multiplies this matrix by a 4D vector.
		 *
		 * @param other The vector to transform.
		 *
		 * @return The transformed vector.
		 */
		[[nodiscard]] NU_FORCEINLINE Vector4 operator*(const Vector4& other) const noexcept
		{
			return Vector4(MatrixAPI::Mul(m_data, other.SimdData()));
		}

		/**
		 * @brief Performs component-wise addition of two matrices.
		 *
		 * @param other The matrix to add.
		 *
		 * @return The result of the addition.
		 */
		[[nodiscard]] NU_FORCEINLINE Matrix4x4 operator+(const Matrix4x4& other) const noexcept
		{
			return Matrix4x4(MatrixAPI::Add(m_data, other.m_data));
		}

		/**
		 * @brief Performs component-wise subtraction of two matrices.
		 *
		 * @param other The matrix to subtract.
		 *
		 * @return The result of the subtraction.
		 */
		[[nodiscard]] NU_FORCEINLINE Matrix4x4 operator-(const Matrix4x4& other) const noexcept
		{
			return Matrix4x4(MatrixAPI::Sub(m_data, other.m_data));
		}

		/**
		 * @brief Multiplies this matrix by another matrix and assigns the result.
		 *
		 * @param other The right-hand side matrix.
		 *
		 * @return A reference to this matrix.
		 */
		NU_FORCEINLINE Matrix4x4& operator*=(const Matrix4x4& other) noexcept
		{
			m_data = MatrixAPI::Mul(m_data, other.m_data);
			return *this;
		}

		/**
		 * @brief Performs component-wise addition and assigns the result.
		 *
		 * @param other The matrix to add.
		 *
		 * @return A reference to this matrix.
		 */
		NU_FORCEINLINE Matrix4x4& operator+=(const Matrix4x4& other) noexcept
		{
			m_data = MatrixAPI::Add(m_data, other.m_data);
			return *this;
		}

		/**
		 * @brief Performs component-wise subtraction and assigns the result.
		 *
		 * @param other The matrix to subtract.
		 *
		 * @return A reference to this matrix.
		 */
		NU_FORCEINLINE Matrix4x4& operator-=(const Matrix4x4& other) noexcept
		{
			m_data = MatrixAPI::Sub(m_data, other.m_data);
			return *this;
		}

		/**
         * @brief Equality comparison operator.
		 *
         * Checks if all components of this matrix are exactly equal
         * to the components of another matrix.
		 *
         * @param other The matrix to compare against.
		 *
         * @return true if all components are identical, false otherwise.
         */
		[[nodiscard]] NU_FORCEINLINE bool operator==(const Matrix4x4& other) const noexcept
		{
			return MatrixAPI::Equal(m_data, other.m_data);
		}

		/**
		 * @brief Checks whether two 4x4 matrices are equal within the given epsilon.
		 */
		[[nodiscard]] NU_FORCEINLINE bool NearEqual(const Matrix4x4& other, float epsilon = NU_EPSILON<float>) const noexcept
		{
			return MatrixAPI::NearEqual(m_data, other.m_data, epsilon);
		}

		/**
         * @brief Inequality comparison operator.
		 *
         * Checks if at least one component of this matrix differs
         * from the components of another matrix.
		 *
         * @param other The matrix to compare against.
		 *
         * @return true if the matrices are not identical, false otherwise.
         */
		[[nodiscard]] NU_FORCEINLINE bool operator!=(const Matrix4x4& other) const noexcept
		{
			return !(*this == other);
		}

		/**
		 * @brief Returns the transpose of this matrix.
		 *
		 * @return The transposed matrix.
		 */
		[[nodiscard]] NU_FORCEINLINE Matrix4x4 Transpose() const noexcept
		{
			return Matrix4x4(MatrixAPI::Transpose(m_data));
		}

		/**
		 * @brief Calculates the determinant of this matrix.
		 *
		 * @return The determinant value.
		 */
		[[nodiscard]] NU_FORCEINLINE float Determinant() const noexcept
		{
			return MatrixAPI::Determinant(m_data);
		}

		/**
		 * @brief Calculates the inverse of this matrix.
		 *
		 * @return The inverse matrix. Result is undefined if the determinant is zero.
		 */
		[[nodiscard]] NU_FORCEINLINE Matrix4x4 Inverse() const noexcept
		{
			return Matrix4x4(MatrixAPI::Inverse(m_data));
		}

		/**
		 * @brief Creates a translation matrix.
		 *
		 * @param translation The translation vector.
		 *
		 * @return A translation matrix.
		 */
		[[nodiscard]] NU_FORCEINLINE static Matrix4x4 CreateTranslation(const Vector3& translation) noexcept
		{
			return Matrix4x4(MatrixAPI::CreateTranslation(translation.SimdData()));
		}

		/**
		 * @brief Creates a rotation matrix from a quaternion.
		 *
		 * @param rotation The rotation quaternion.
		 *
		 * @return A rotation matrix.
		 */
		[[nodiscard]] NU_FORCEINLINE static Matrix4x4 CreateRotation(const Quaternion& rotation) noexcept
		{
			return Matrix4x4(MatrixAPI::CreateRotation4x4(rotation.SimdData()));
		}

		/**
		 * @brief Creates a scale matrix.
		 *
		 * @param scale The scaling vector (X, Y, Z).
		 *
		 * @return A scale matrix.
		 */
		[[nodiscard]] NU_FORCEINLINE static Matrix4x4 CreateScale(const Vector3& scale) noexcept
		{
			return Matrix4x4(MatrixAPI::CreateScale4x4(scale.SimdData()));
		}

		/**
		 * @brief Creates a look-at view matrix.
		 *
		 * @param eye The position of the camera.
		 * @param target The point the camera is looking at.
		 * @param up The up vector of the camera (usually {0, 1, 0}).
		 *
		 * @return A view matrix.
		 */
		[[nodiscard]] NU_FORCEINLINE static Matrix4x4 CreateLookAt(const Vector3& eye, const Vector3& target, const Vector3& up) noexcept
		{
			return Matrix4x4(MatrixAPI::CreateLookAt(eye.SimdData(), target.SimdData(), up.SimdData()));
		}

		/**
		 * @brief Creates a perspective projection matrix.
		 *
		 * @param fovY Field of view in the Y direction (in radians).
		 * @param aspect Aspect ratio (width / height).
		 * @param nearZ Distance to the near clipping plane.
		 * @param farZ Distance to the far clipping plane.
		 *
		 * @return A perspective projection matrix.
		 */
		[[nodiscard]] NU_FORCEINLINE static Matrix4x4 CreatePerspective(float fovY, float aspect, float nearZ, float farZ) noexcept
		{
			return Matrix4x4(MatrixAPI::CreatePerspective(fovY, aspect, nearZ, farZ));
		}

		/**
		 * @brief Creates an orthographic projection matrix.
		 *
		 * @param left The left bound of the view volume.
		 * @param right The right bound of the view volume.
		 * @param bottom The bottom bound of the view volume.
		 * @param top The top bound of the view volume.
		 * @param nearZ Distance to the near clipping plane.
		 * @param farZ Distance to the far clipping plane.
		 *
		 * @return An orthographic projection matrix.
		 */
		[[nodiscard]] NU_FORCEINLINE static Matrix4x4 CreateOrthographic(float left, float right, float bottom,
																		 float top, float nearZ, float farZ) noexcept
		{
			return Matrix4x4(MatrixAPI::CreateOrthographic(left, right, bottom, top, nearZ, farZ));
		}

		/**
		 * @brief Decomposes the transformation matrix into its components.
		 *
		 * @param[out] translation The translation vector.
		 * @param[out] rotation The rotation quaternion.
		 * @param[out] scale The scale vector.
		 */
		NU_FORCEINLINE void Decompose(Vector3& translation, Vector4& rotation, Vector3& scale) const noexcept
		{
			MatrixAPI::NuVec4 t, r, s;
			MatrixAPI::Decompose(m_data, t, r, s);

			translation = Vector3(t);
			rotation = Vector4(r);
			scale = Vector3(s);
		}

		/// Decomposes this TRS matrix into translation, rotation quaternion, and scale.
		NU_FORCEINLINE void Decompose(Vector3& translation, Quaternion& rotation, Vector3& scale) const noexcept
		{
			MatrixAPI::NuVec4 t, r, s;
			MatrixAPI::Decompose(m_data, t, r, s);

			translation = Vector3(t);
			rotation = Quaternion(r);
			scale = Vector3(s);
		}

		/**
		 * @brief Gets a specified column of the matrix as a Vector4.
		 *
		 * @param index The column index (0-3).
		 *
		 * @return A Vector4 representing the column.
		 */
		[[nodiscard]] NU_FORCEINLINE Vector4 GetColumn(int index) const noexcept
		{
			return Vector4(MatrixAPI::GetColumn(m_data, index));
		}

		/**
		 * @brief Gets a specified row of the matrix as a Vector4.
		 *
		 * @param index The row index (0-3).
		 *
		 * @return A Vector4 representing the row.
		 */
		[[nodiscard]] NU_FORCEINLINE Vector4 GetRow(int index) const noexcept
		{
			return Vector4(MatrixAPI::GetRow(m_data, index));
		}

		/**
		 * @brief Sets the values of a specific column.
		 *
		 * Efficient way to update a column using SIMD registers
		 * instead of setting individual scalar components.
		 *
		 * @param index The index of the column to set (0-3).
		 * @param column The vector containing the new values for the column.
		 */
		NU_FORCEINLINE void SetColumn(int index, const Vector4& column) noexcept
		{
			MatrixAPI::SetColumn(m_data, index, column.SimdData());
		}

		/**
		 * @brief Sets the values of a specific row.
		 *
		 * Efficient way to update a row using SIMD registers.
		 *
		 * @param index The index of the row to set (0-3).
		 * @param row The vector containing the new values for the row.
		 */
		NU_FORCEINLINE void SetRow(int index, const Vector4& row) noexcept
		{
			MatrixAPI::SetRow(m_data, index, row.SimdData());
		}

		/**
		 * @brief Returns a pointer to the matrix's data (16 floats).
		 *
		 * @return A const pointer to the first element.
		 */
		[[nodiscard]] NU_FORCEINLINE const float* Data() const noexcept
		{
			return reinterpret_cast<const float*>(&m_data);
		}

		/**
		 * @brief Returns a pointer to the matrix's data (16 floats).
		 */
		[[nodiscard]] NU_FORCEINLINE float* Data() noexcept
		{
			return reinterpret_cast<float*>(&m_data);
		}

		/**
		 * @brief Returns a const reference to the underlying SIMD matrix data.
		 */
		[[nodiscard]] NU_FORCEINLINE const MatrixAPI::NuMat4& SimdData() const noexcept
		{
			return m_data;
		}

		/**
		 * @brief Returns a mutable reference to the underlying SIMD matrix data.
		 */
		[[nodiscard]] NU_FORCEINLINE MatrixAPI::NuMat4& SimdData() noexcept
		{
			return m_data;
		}

		/**
		 * @brief Accesses an element of the matrix using row and column indices.
		 *
		 * @param row The row index (0-3).
		 * @param col The column index (0-3).
		 *
		 * @return The value of the element.
		 */
		[[nodiscard]] NU_FORCEINLINE float operator()(int row, int col) const noexcept
		{
			return MatrixAPI::Access(m_data, row, col);
		}

		/**
		 * @brief Accesses an element of the matrix using row and column indices for read/write.
		 *
		 * @param row The row index (0-3).
		 * @param col The column index (0-3).
		 *
		 * @return A reference to the element at the specified location.
		 */
		[[nodiscard]] NU_FORCEINLINE float& operator()(int row, int col) noexcept
		{
			return MatrixAPI::Access(m_data, row, col);
		}

		/**
		 * @brief Checks if the matrix is an identity matrix (within an epsilon).
		 *
		 * @param epsilon The tolerance for floating-point comparison.
		 *
		 * @return true if the matrix is identity, false otherwise.
		 */
		[[nodiscard]] NU_FORCEINLINE bool IsIdentity(float epsilon = NU_EPSILON<float>) const noexcept
		{
			return MatrixAPI::IsIdentity(m_data, epsilon);
		}

	private:
		/**
		 * @brief Internal data storage.
		 */
		MatrixAPI::NuMat4 m_data;

	}; // class Matrix4x4

} // namespace NuMath
