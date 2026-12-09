// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Core/Common.hpp>
#include <NuMath/Algebra/Vector/Vector3.hpp>
#include <NuMath/Geometry/Primitives/Ray.hpp>
#include <NuMath/Geometry/Primitives/AABB.hpp>

#include <algorithm>

namespace NuMath::Geometry
{
	/**
	 * @brief Tests intersection between a ray and an axis-aligned bounding box (AABB)
	 * using the SIMD-accelerated slab method.
	 *
	 * @param ray The ray.
	 * @param aabb The axis-aligned bounding box.
	 * @param[out] outT Distance along the ray to the nearest intersection point.
	 * @return true if the ray intersects the box, false otherwise.
	 */
	[[nodiscard]] NU_FORCEINLINE bool IntersectRayAABB(const Ray& ray, const AABB& aabb, float& outT) noexcept
	{
		const Vector3 rayOrigin = ray.Origin();
		const Vector3 rayDir = ray.Direction();
		const Vector3 boxMin = aabb.Min();
		const Vector3 boxMax = aabb.Max();

		const Vector3 invDir = 1.0f / rayDir;

		const Vector3 t1 = (boxMin - rayOrigin) * invDir;
		const Vector3 t2 = (boxMax - rayOrigin) * invDir;

		const Vector3 tMin = t1.Min(t2);
		const Vector3 tMax = t1.Max(t2);

		const float tNear = std::max({ tMin.X(), tMin.Y(), tMin.Z(), 0.0f });
		const float tFar  = std::min({ tMax.X(), tMax.Y(), tMax.Z() });

		if (tNear <= tFar)
		{
			outT = tNear;
			return true;
		}

		return false;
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
