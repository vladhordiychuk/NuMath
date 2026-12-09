// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Algebra/Vector/Vector3.hpp>
#include <NuMath/Core/Common.hpp>

namespace NuMath
{
	/**
	 * @brief 3D Axis-Aligned Bounding Box (AABB) defined by minimum and maximum corner points.
	 */
	class alignas(16) AABB
	{
	public:
		/**
		 * @brief Constructs an empty (inverted) AABB with min = +inf and max = -inf.
		 *
		 * Ready for incremental expansion via Encapsulate().
		 */
		NU_FORCEINLINE AABB() noexcept
			: m_min(Vector3(NU_INF<float>, NU_INF<float>, NU_INF<float>))
			, m_max(Vector3(-NU_INF<float>, -NU_INF<float>, -NU_INF<float>))
		{
		}

		/**
		 * @brief Constructs an AABB from minimum and maximum corner points.
		 *
		 * @param min Minimum corner (smallest X, Y, Z coordinates).
		 * @param max Maximum corner (largest X, Y, Z coordinates).
		 */
		NU_FORCEINLINE AABB(const Vector3& min, const Vector3& max) noexcept
			: m_min(min)
			, m_max(max)
		{
		}

		/// Default copy constructor.
		NU_FORCEINLINE AABB(const AABB& /*other*/) noexcept = default;
		/// Default move constructor.
		NU_FORCEINLINE AABB(AABB&& /*other*/) noexcept = default;
		/// Default copy assignment operator.
		NU_FORCEINLINE AABB& operator=(const AABB& /*other*/) noexcept = default;
		/// Default move assignment operator.
		NU_FORCEINLINE AABB& operator=(AABB&& /*other*/) noexcept = default;
		NU_FORCEINLINE ~AABB() noexcept = default;

		// =============================================
		// Accessors
		// =============================================

		/// Returns the minimum corner point.
		[[nodiscard]] NU_FORCEINLINE const Vector3& Min() const noexcept
		{
			return m_min;
		}

		/// Returns the maximum corner point.
		[[nodiscard]] NU_FORCEINLINE const Vector3& Max() const noexcept
		{
			return m_max;
		}

		/// Sets the minimum corner point.
		NU_FORCEINLINE void SetMin(const Vector3& min) noexcept
		{
			m_min = min;
		}

		/// Sets the maximum corner point.
		NU_FORCEINLINE void SetMax(const Vector3& max) noexcept
		{
			m_max = max;
		}

		/// Returns the center point of the box.
		[[nodiscard]] NU_FORCEINLINE Vector3 Center() const noexcept
		{
			return (m_min + m_max) * 0.5f;
		}

		/// Returns the half-size (extents) along each axis.
		[[nodiscard]] NU_FORCEINLINE Vector3 Extents() const noexcept
		{
			return (m_max - m_min) * 0.5f;
		}

		/// Returns the full dimensions (max - min) along each axis.
		[[nodiscard]] NU_FORCEINLINE Vector3 Size() const noexcept
		{
			return m_max - m_min;
		}

		/**
		 * @brief Expands the bounding box to include the given point.
		 *
		 * @param point 3D point to encapsulate.
		 */
		NU_FORCEINLINE void Encapsulate(const Vector3& point) noexcept
		{
			m_min = m_min.Min(point);
			m_max = m_max.Max(point);
		}

		/**
		 * @brief Expands the bounding box to include another AABB.
		 *
		 * @param other Bounding box to encapsulate.
		 */
		NU_FORCEINLINE void Encapsulate(const AABB& other) noexcept
		{
			m_min = m_min.Min(other.m_min);
			m_max = m_max.Max(other.m_max);
		}

		/**
		 * @brief Checks whether the given point lies inside or on the boundary of this AABB.
		 *
		 * @param point 3D point to test.
		 * @return true if the point is contained, false otherwise.
		 */
		[[nodiscard]] NU_FORCEINLINE bool Contains(const Vector3& point) const noexcept
		{
			return (point.X() >= m_min.X() && point.X() <= m_max.X()) &&
			       (point.Y() >= m_min.Y() && point.Y() <= m_max.Y()) &&
			       (point.Z() >= m_min.Z() && point.Z() <= m_max.Z());
		}

		/**
		 * @brief Checks whether another AABB is completely contained within this AABB.
		 *
		 * @param other Bounding box to test.
		 * @return true if other lies entirely inside this AABB, false otherwise.
		 */
		[[nodiscard]] NU_FORCEINLINE bool Contains(const AABB& other) const noexcept
		{
			return (other.m_min.X() >= m_min.X() && other.m_max.X() <= m_max.X()) &&
			       (other.m_min.Y() >= m_min.Y() && other.m_max.Y() <= m_max.Y()) &&
			       (other.m_min.Z() >= m_min.Z() && other.m_max.Z() <= m_max.Z());
		}

	private:
		Vector3 m_min;
		Vector3 m_max;

	}; // class AABB

} // namespace NuMath
