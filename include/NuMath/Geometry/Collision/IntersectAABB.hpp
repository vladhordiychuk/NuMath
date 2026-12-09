// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#pragma once

#include <NuMath/Core/Common.hpp>
#include <NuMath/Core/Constants.hpp>
#include <NuMath/Algebra/Vector/Vector3.hpp>
#include <NuMath/Geometry/Primitives/Ray.hpp>
#include <NuMath/Geometry/Primitives/AABB.hpp>

#include <algorithm>
#include <cmath>
#include <limits>

namespace NuMath::Geometry
{
	/**
	 * @brief Tests intersection between a ray and an axis-aligned bounding box (AABB)
	 * using a NaN-safe, zero-direction-safe slab method.
	 *
	 * Handles axis-aligned rays (zero direction components), rays lying on slab
	 * boundaries, and rays originating inside the box (returning `outT = 0.0f`).
	 *
	 * @param ray The ray.
	 * @param aabb The axis-aligned bounding box.
	 * @param[out] outT Distance along the ray to the nearest intersection point.
	 * @return true if the ray intersects the box, false otherwise.
	 */
	[[nodiscard]] NU_FORCEINLINE bool IntersectRayAABB(const Ray& ray, const AABB& aabb, float& outT) noexcept
	{
		const Vector3 rayOrigin = ray.Origin();
		const Vector3 rayDir    = ray.Direction();
		const Vector3 boxMin    = aabb.Min();
		const Vector3 boxMax    = aabb.Max();

		const float origin[3] = { rayOrigin.X(), rayOrigin.Y(), rayOrigin.Z() };
		const float dir[3]    = { rayDir.X(),    rayDir.Y(),    rayDir.Z()    };
		const float bMin[3]   = { boxMin.X(),    boxMin.Y(),    boxMin.Z()    };
		const float bMax[3]   = { boxMax.X(),    boxMax.Y(),    boxMax.Z()    };

		float tNear = 0.0f;
		float tFar  = std::numeric_limits<float>::infinity();

		for (int axis = 0; axis < 3; ++axis)
		{
			if (std::abs(dir[axis]) < NU_DIVISION_EPSILON<float>)
			{
				if (origin[axis] < bMin[axis] || origin[axis] > bMax[axis])
				{
					return false;
				}
			}
			else
			{
				const float invD = 1.0f / dir[axis];
				float t1 = (bMin[axis] - origin[axis]) * invD;
				float t2 = (bMax[axis] - origin[axis]) * invD;

				if (t1 > t2)
				{
					std::swap(t1, t2);
				}

				tNear = std::max(tNear, t1);
				tFar  = std::min(tFar, t2);

				if (tNear > tFar)
				{
					return false;
				}
			}
		}

		outT = tNear;
		return true;
	}

	/**
	 * @brief Boolean overlap test between two AABBs.
	 */
	[[nodiscard]] NU_FORCEINLINE bool IntersectAABB(const AABB& a, const AABB& b) noexcept
	{
		const Vector3& aMin = a.Min();
		const Vector3& aMax = a.Max();
		const Vector3& bMin = b.Min();
		const Vector3& bMax = b.Max();

		return (aMin.X() <= bMax.X() && aMax.X() >= bMin.X()) &&
		       (aMin.Y() <= bMax.Y() && aMax.Y() >= bMin.Y()) &&
		       (aMin.Z() <= bMax.Z() && aMax.Z() >= bMin.Z());
	}

} // namespace NuMath::Geometry
