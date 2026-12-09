// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Algebra/Quaternion/QuaternionAPI.hpp>
#include <NuMath/Algebra/Vector/Vector4.hpp>
#include <NuMath/Algebra/Vector/Vector3.hpp>
#include <NuMath/Algebra/Vector/Vector2.hpp>
#include <NuMath/Core/Common.hpp>

namespace NuMath
{
	/**
	 * @brief 3D rotation quaternion (x, y, z, w) with SIMD support.
	 *
	 *
	 */
	class alignas(16) Quaternion
	{
	public:
		/**
		 * @brief Constructs an identity quaternion (0, 0, 0, 1).
		 *
		 */
		NU_FORCEINLINE Quaternion() noexcept
			: m_data(QuaternionAPI::Identity())
		{
		}

		/**
		 * @brief Constructs a quaternion from explicit (x, y, z, w) components.
		 *
		 */
		NU_FORCEINLINE Quaternion(float x, float y, float z, float w) noexcept
			: m_data(QuaternionAPI::Set(x, y, z, w))
		{
		}

		/**
		 * @brief Constructs a quaternion directly from a 4D vector (x, y, z, w).
		 *
		 */
		NU_FORCEINLINE explicit Quaternion(const Vector4& vec) noexcept
			: m_data(vec.SimdData())
		{
		}

		/**
		 * @brief Constructs a pure quaternion (x, y, z, 0) from a 3D vector.
		 *
		 */
		NU_FORCEINLINE explicit Quaternion(const Vector3& vec) noexcept
			: m_data(QuaternionAPI::Set(vec.X(), vec.Y(), vec.Z(), 0.0f))
		{
		}

		/**
		 * @brief Constructs a quaternion (x, y, 0, 0) from a 2D vector.
		 *
		 */
		NU_FORCEINLINE explicit Quaternion(const Vector2& vec) noexcept
			: m_data(QuaternionAPI::Set(vec.X(), vec.Y(), 0.0f, 0.0f))
		{
		}

		/**
		 * @brief Default copy constructor.
		 */
		NU_FORCEINLINE Quaternion(const Quaternion& /*other*/) noexcept = default;

		/**
		 * @brief Default move constructor.
		 */
		NU_FORCEINLINE Quaternion(Quaternion&& /*other*/) noexcept = default;

		/**
		 * @brief Default copy assignment operator.
		 */
		NU_FORCEINLINE Quaternion& operator=(const Quaternion& /*other*/) noexcept = default;

		/**
		 * @brief Default move assignment operator.
		 */
		NU_FORCEINLINE Quaternion& operator=(Quaternion&& /*other*/) noexcept = default;

		/**
		 * @brief Default destructor.
		 */
		~Quaternion() = default;

		/**
		 * @brief Constructs a quaternion directly from a SIMD register value.
		 */
		NU_FORCEINLINE explicit Quaternion(QuaternionAPI::NuQuat vec) noexcept
			: m_data(vec)
		{
		}

		/**
		 * @brief Returns the X component.
		 */
		[[nodiscard]] NU_FORCEINLINE float X() const noexcept
		{
			return QuaternionAPI::GetX(m_data);
		}

		/**
		 * @brief Returns the Y component.
		 */
		[[nodiscard]] NU_FORCEINLINE float Y() const noexcept
		{
			return QuaternionAPI::GetY(m_data);
		}

		/**
		 * @brief Returns the Z component.
		 */
		[[nodiscard]] NU_FORCEINLINE float Z() const noexcept
		{
			return QuaternionAPI::GetZ(m_data);
		}

		/**
		 * @brief Returns the W (scalar) component.
		 */
		[[nodiscard]] NU_FORCEINLINE float W() const noexcept
		{
			return QuaternionAPI::GetW(m_data);
		}

		/**
		 * @brief Sets the X component.
		 */
		NU_FORCEINLINE void SetX(float x) noexcept
		{
			m_data = QuaternionAPI::SetX(m_data, x);
		}

		/**
		 * @brief Sets the Y component.
		 */
		NU_FORCEINLINE void SetY(float y) noexcept
		{
			m_data = QuaternionAPI::SetY(m_data, y);
		}

		/**
		 * @brief Sets the Z component.
		 */
		NU_FORCEINLINE void SetZ(float z) noexcept
		{
			m_data = QuaternionAPI::SetZ(m_data, z);
		}

		/**
		 * @brief Sets the W (scalar) component.
		 */
		NU_FORCEINLINE void SetW(float w) noexcept
		{
			m_data = QuaternionAPI::SetW(m_data, w);
		}

		/**
		 * @brief Returns a pointer to the underlying float components (x, y, z, w).
		 */
		[[nodiscard]] NU_FORCEINLINE const float* Data() const noexcept
		{
			return reinterpret_cast<const float*>(&m_data);
		}

		/**
		 * @brief Returns a const reference to the underlying SIMD register.
		 */
		[[nodiscard]] const NU_FORCEINLINE QuaternionAPI::NuQuat& SimdData() const noexcept
		{
			return m_data;
		}

		/**
		 * @brief Component-wise addition of two quaternions.
		 */
		[[nodiscard]] NU_FORCEINLINE Quaternion operator+(Quaternion other) const noexcept
		{
			return Quaternion(QuaternionAPI::Add(m_data, other.m_data));
		}

		/**
		 * @brief Component-wise subtraction of two quaternions.
		 */
		[[nodiscard]] NU_FORCEINLINE Quaternion operator-(Quaternion other) const noexcept
		{
			return Quaternion(QuaternionAPI::Sub(m_data, other.m_data));
		}

		/**
		 * @brief Computes the Hamilton product of two quaternions.
		 */
		[[nodiscard]] NU_FORCEINLINE Quaternion operator*(Quaternion other) const noexcept
		{
			return Quaternion(QuaternionAPI::Mul(m_data, other.m_data));
		}

		/**
		 * @brief Component-wise division of two quaternions.
		 */
		[[nodiscard]] NU_FORCEINLINE Quaternion operator/(Quaternion other) const noexcept
		{
			return Quaternion(QuaternionAPI::Div4(m_data, other.m_data));
		}

		/**
		 * @brief Scales all components by a scalar.
		 */
		[[nodiscard]] NU_FORCEINLINE Quaternion operator*(float scalar) const noexcept
		{
			return Quaternion(QuaternionAPI::Mul(m_data, QuaternionAPI::SetAll(scalar)));
		}

		/**
		 * @brief Divides all components by a scalar.
		 */
		[[nodiscard]] NU_FORCEINLINE Quaternion operator/(float scalar) const noexcept
		{
			return Quaternion(QuaternionAPI::Div4(m_data, QuaternionAPI::SetAll(scalar)));
		}

		/**
		 * @brief Adds another quaternion in-place.
		 */
		NU_FORCEINLINE Quaternion& operator+=(Quaternion other) noexcept
		{
			m_data = QuaternionAPI::Add(m_data, other.m_data);
			return *this;
		}

		/**
		 * @brief Subtracts another quaternion in-place.
		 */
		NU_FORCEINLINE Quaternion& operator-=(Quaternion other) noexcept
		{
			m_data = QuaternionAPI::Sub(m_data, other.m_data);
			return *this;
		}

		/**
		 * @brief Multiplies by another quaternion (Hamilton product) in-place.
		 */
		NU_FORCEINLINE Quaternion& operator*=(Quaternion other) noexcept
		{
			m_data = QuaternionAPI::Mul(m_data, other.m_data);
			return *this;
		}

		/**
		 * @brief Divides component-wise by another quaternion in-place.
		 */
		NU_FORCEINLINE Quaternion& operator/=(Quaternion other) noexcept
		{
			m_data = QuaternionAPI::Div4(m_data, other.m_data);
			return *this;
		}

		/**
		 * @brief Scales all components by a scalar in-place.
		 */
		NU_FORCEINLINE Quaternion& operator*=(float scalar) noexcept
		{
			m_data = QuaternionAPI::Mul(m_data, QuaternionAPI::SetAll(scalar));
			return *this;
		}

		/**
		 * @brief Divides all components by a scalar in-place.
		 */
		NU_FORCEINLINE Quaternion& operator/=(float scalar) noexcept
		{
			m_data = QuaternionAPI::Div4(m_data, QuaternionAPI::SetAll(scalar));
			return *this;
		}

		/**
		 * @brief Checks whether two quaternions are equal within NU_EPSILON.
		 */
		[[nodiscard]] NU_FORCEINLINE bool operator==(Quaternion other) const noexcept
		{
			return QuaternionAPI::Equal(m_data, other.m_data);
		}

		/// Checks whether two quaternions are equal within the given epsilon.
		[[nodiscard]] NU_FORCEINLINE bool NearEqual(Quaternion other, float epsilon = NU_EPSILON<float>) const noexcept
		{
			return QuaternionAPI::NearEqual(m_data, other.m_data, epsilon);
		}

		/**
		 * @brief Checks whether two quaternions are not equal.
		 */
		[[nodiscard]] NU_FORCEINLINE bool operator!=(const Quaternion& other) const noexcept
		{
			return !(*this == other);
		}

		/**
		 * @brief Returns the component at the given index (0=x, 1=y, 2=z, 3=w).
		 */
		[[nodiscard]] NU_FORCEINLINE float operator[](int index) const noexcept
		{
			NU_MATH_ASSERT(index >= 0 && index < 4, "Quaternion index out of bounds! Valid range: 0..3");
			return reinterpret_cast<const float*>(&m_data)[index];
		}

		/**
		 * @brief Returns the Euclidean norm (magnitude) of the quaternion.
		 */
		[[nodiscard]] NU_FORCEINLINE float Length() const noexcept
		{
			return QuaternionAPI::Length4(m_data);
		}

		/**
		 * @brief Returns the squared magnitude of the quaternion.
		 */
		[[nodiscard]] NU_FORCEINLINE float LengthSquared() const noexcept
		{
			return QuaternionAPI::Dot4(m_data, m_data);
		}

		/**
		 * @brief Returns a unit-length normalized copy of this quaternion.
		 */
		[[nodiscard]] NU_FORCEINLINE Quaternion Normalize() const noexcept
		{
			return Quaternion(QuaternionAPI::Normalize4(m_data));
		}

		/**
		 * @brief Returns the multiplicative inverse of this quaternion.
		 */
		[[nodiscard]] NU_FORCEINLINE Quaternion Inverse() const noexcept
		{
			return Quaternion(QuaternionAPI::Inverse(m_data));
		}

		/**
		 * @brief Returns the 4D dot product with another quaternion.
		 */
		[[nodiscard]] NU_FORCEINLINE float Dot(Quaternion other) const noexcept
		{
			return QuaternionAPI::Dot4(m_data, other.m_data);
		}

		/**
		 * @brief Rotates a 3D vector by this unit quaternion.
		 */
		[[nodiscard]] NU_FORCEINLINE Vector3 RotateVector(Vector3 vec) const noexcept
		{
			return Vector3(QuaternionAPI::RotateVector(m_data, vec.SimdData()));
		}

		/**
		 * @brief Returns the identity quaternion (0, 0, 0, 1).
		 */
		[[nodiscard]] static NU_FORCEINLINE Quaternion Identity() noexcept
		{
			return Quaternion(QuaternionAPI::Identity());
		}

		/**
		 * @brief Creates a rotation quaternion from an axis vector and angle in radians.
		 */
		[[nodiscard]] static NU_FORCEINLINE Quaternion FromAxisAngle(Vector3 vec, float angleRadians) noexcept
		{
			return Quaternion(QuaternionAPI::FromAxisAngle(vec.SimdData(), angleRadians));
		}

		/**
		 * @brief Creates a rotation quaternion from Euler angles (pitch, yaw, roll in radians).
		 */
		[[nodiscard]] static NU_FORCEINLINE Quaternion FromEuler(float pitchRadians, float yawRadians, float rollRadians) noexcept
		{
			return Quaternion(QuaternionAPI::FromEuler(pitchRadians, yawRadians, rollRadians));
		}

		/**
		 * @brief Packs the quaternion into a compact 16-byte QuatStorage.
		 */
		[[nodiscard]] NU_FORCEINLINE QuatStorage ToStorage() const noexcept
		{
			QuatStorage storage;
			QuaternionAPI::Store(storage, m_data);
			return storage;
		}

		/// Performs spherical linear interpolation (SLERP) between two quaternions.
		[[nodiscard]] static NU_FORCEINLINE Quaternion Slerp(Quaternion a, Quaternion b, float t) noexcept
		{
			return Quaternion(QuaternionAPI::Slerp(a.m_data, b.m_data, t));
		}

	private:
		/**
		 * @brief Internal data storage.
		 */
		QuaternionAPI::NuQuat m_data;

	}; // class Quaternion

} // namespace NuMath
