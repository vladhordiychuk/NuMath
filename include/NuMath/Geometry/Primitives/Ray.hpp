// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Algebra/Vector/Vector3.hpp>
#include <NuMath/Core/Common.hpp>
#include <NuMath/Core/Constants.hpp>
#include <NuMath/Core/Math/Math.hpp>

namespace NuMath
{
	/**
	 * @brief A ray defined by an origin point and a normalized direction.
	 *
	 * The direction is always kept normalized: the constructor and
	 * SetDirection() both validate and normalize the input vector.
	 */
	class alignas(16) Ray
	{
	public:
		/**
		 * @brief Creates a default ray at the origin, pointing along +Z.
		 */
		NU_FORCEINLINE Ray() noexcept
			: m_origin(Vector3::Zero()), m_direction(Vector3::UnitZ())
		{
		}

		/**
		 * @brief Creates a ray from an origin and a direction.
		 *
		 * @param origin The ray's starting point.
		 * @param direction The ray's direction. Does not need to be
		 * pre-normalized; it is normalized internally. Must not be zero.
		 */
		NU_FORCEINLINE Ray(const Vector3& origin, const Vector3& direction) noexcept
			: m_origin(origin), m_direction(ValidateAndNormalize(direction))
		{
		}

		/// Default copy constructor.
		NU_FORCEINLINE Ray(const Ray& /*other*/) noexcept = default;
		/// Default move constructor.
		NU_FORCEINLINE Ray(Ray&& /*other*/) noexcept = default;
		/// Default copy assignment operator.
		NU_FORCEINLINE Ray& operator=(const Ray& /*other*/) noexcept = default;
		/// Default move assignment operator.
		NU_FORCEINLINE Ray& operator=(Ray&& /*other*/) noexcept = default;
		NU_FORCEINLINE ~Ray() noexcept = default;

		/**
		 * @brief Returns the ray's origin point.
		 */
		[[nodiscard]] NU_FORCEINLINE const Vector3& Origin() const noexcept
		{
			return m_origin;
		}

		/**
		 * @brief Returns the ray's (always normalized) direction.
		 */
		[[nodiscard]] NU_FORCEINLINE const Vector3& Direction() const noexcept
		{
			return m_direction;
		}

		/**
		 * @brief Sets the ray's origin.
		 */
		NU_FORCEINLINE void SetOrigin(const Vector3& origin) noexcept
		{
			m_origin = origin;
		}

		/**
		 * @brief Sets the ray's direction. Normalized internally. Must not be zero.
		 */
		NU_FORCEINLINE void SetDirection(const Vector3& direction) noexcept
		{
			m_direction = ValidateAndNormalize(direction);
		}

		/**
		 * @brief Returns the point at parameter t along the ray: origin + direction * t.
		 */
		[[nodiscard]] NU_FORCEINLINE Vector3 PointAt(float t) const noexcept
		{
			return m_origin + m_direction * t;
		}

		/**
		 * @brief Returns the parameter t (clamped to >= 0, since a ray has no
		 * negative side) of the closest point on the ray to the given point.
		 */
		[[nodiscard]] NU_FORCEINLINE float ClosestParameter(const Vector3& point) const noexcept
		{
			return Max<float>(0.0f, (point - m_origin).Dot(m_direction));
		}

		/**
		 * @brief Returns the closest point on the ray to the given point.
		 */
		[[nodiscard]] NU_FORCEINLINE Vector3 ClosestPoint(const Vector3& point) const noexcept
		{
			return PointAt(ClosestParameter(point));
		}

		/**
		 * @brief Squared distance from the ray to a point. Prefer this over
		 * Distance() when only comparing distances (avoids a sqrt).
		 */
		[[nodiscard]] NU_FORCEINLINE float DistanceSquared(const Vector3& point) const noexcept
		{
			return (point - ClosestPoint(point)).LengthSquared();
		}

		/**
		 * @brief Distance from the ray to a point.
		 */
		[[nodiscard]] NU_FORCEINLINE float Distance(const Vector3& point) const noexcept
		{
			return Sqrt(DistanceSquared(point));
		}

		/**
		 * @brief Exact equality comparison (origin and direction).
		 */
		[[nodiscard]] NU_FORCEINLINE bool operator==(const Ray& other) const noexcept
		{
			return m_origin == other.m_origin && m_direction == other.m_direction;
		}

		/// Checks whether two rays are not equal.
		[[nodiscard]] NU_FORCEINLINE bool operator!=(const Ray& other) const noexcept
		{
			return !(*this == other);
		}

		/**
		 * @brief Approximate equality with epsilon tolerance.
		 */
		[[nodiscard]] NU_FORCEINLINE bool NearEqual(const Ray& other, float epsilon = NU_EPSILON<float>) const noexcept
		{
			return m_origin.NearEqual(other.m_origin, epsilon) &&
				m_direction.NearEqual(other.m_direction, epsilon);
		}

		/**
		 * @brief Constructs a ray from two points, pointing from `from` toward `to`.
		 */
		[[nodiscard]] static NU_FORCEINLINE Ray FromPoints(const Vector3& from, const Vector3& to) noexcept
		{
			return Ray(from, to - from);
		}

	private:
		/**
		 * @brief Validates that a direction is non-zero (asserts otherwise)
		 * and returns its normalized form. Runs the check before
		 * normalizing so the assertion message is Ray-specific instead of
		 * surfacing Vector3::Normalize()'s generic internal assert.
		 */
		[[nodiscard]] static NU_FORCEINLINE Vector3 ValidateAndNormalize(const Vector3& direction) noexcept
		{
			NU_MATH_ASSERT(direction.LengthSquared() > NU_SMALL_NUMBER<float>, "Ray direction cannot be zero");
			return direction.Normalize();
		}

		Vector3 m_origin;
		Vector3 m_direction;

	}; // class Rays

} // namespace NuMath
