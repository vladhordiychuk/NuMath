// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Core/Common.hpp>
#include <NuMath/Core/StorageTypes.hpp>
#include <NuMath/Algebra/Transform/Transform.hpp>
#include <NuMath/Algebra/Transform/TransformAPI.hpp>
#include <NuMath/Algebra/Vector/VectorAPI.hpp>
#include <NuMath/Batch/Common/BatchLoop.hpp>

namespace NuMath::Batch
{
	/**
	 * @brief Transforms an array of 3D points by a single uniform Transform.
	 */
	NU_FORCEINLINE void TransformPoints(Vec3Storage* NU_RESTRICT r, const Transform& t, const Vec3Storage* NU_RESTRICT pts, size_t count) noexcept
	{
		if (count == 0) return;
		const auto tSimd = t.SimdData();
		size_t i = 0;
		for (; i + 3 < count; i += 4)
		{
			auto p0 = VectorAPI::Load(pts[i]);
			VectorAPI::Store(r[i], TransformAPI::TransformPoint(tSimd, p0));

			auto p1 = VectorAPI::Load(pts[i + 1]);
			VectorAPI::Store(r[i + 1], TransformAPI::TransformPoint(tSimd, p1));

			auto p2 = VectorAPI::Load(pts[i + 2]);
			VectorAPI::Store(r[i + 2], TransformAPI::TransformPoint(tSimd, p2));

			auto p3 = VectorAPI::Load(pts[i + 3]);
			VectorAPI::Store(r[i + 3], TransformAPI::TransformPoint(tSimd, p3));
		}
		for (; i < count; ++i)
		{
			auto pi = VectorAPI::Load(pts[i]);
			VectorAPI::Store(r[i], TransformAPI::TransformPoint(tSimd, pi));
		}
	}

	/**
	 * @brief Transforms an array of 3D directions (ignoring position translation) by a single Transform.
	 */
	NU_FORCEINLINE void TransformDirections(Vec3Storage* NU_RESTRICT r, const Transform& t, const Vec3Storage* NU_RESTRICT dirs, size_t count) noexcept
	{
		if (count == 0) return;
		const auto tSimd = t.SimdData();
		size_t i = 0;
		for (; i + 3 < count; i += 4)
		{
			auto d0 = VectorAPI::Load(dirs[i]);
			VectorAPI::Store(r[i], TransformAPI::TransformDirection(tSimd, d0));

			auto d1 = VectorAPI::Load(dirs[i + 1]);
			VectorAPI::Store(r[i + 1], TransformAPI::TransformDirection(tSimd, d1));

			auto d2 = VectorAPI::Load(dirs[i + 2]);
			VectorAPI::Store(r[i + 2], TransformAPI::TransformDirection(tSimd, d2));

			auto d3 = VectorAPI::Load(dirs[i + 3]);
			VectorAPI::Store(r[i + 3], TransformAPI::TransformDirection(tSimd, d3));
		}
		for (; i < count; ++i)
		{
			auto di = VectorAPI::Load(dirs[i]);
			VectorAPI::Store(r[i], TransformAPI::TransformDirection(tSimd, di));
		}
	}

	/**
	 * @brief Combines an array of parent transforms with an array of child transforms (parent * child).
	 */
	NU_FORCEINLINE void CombineTransforms(Transform* NU_RESTRICT r, const Transform* NU_RESTRICT parents, const Transform* NU_RESTRICT children, size_t count) noexcept
	{
		if (count == 0) return;
		size_t i = 0;
		for (; i + 3 < count; i += 4)
		{
			r[i] = Transform(TransformAPI::Combine(parents[i].SimdData(), children[i].SimdData()));
			r[i + 1] = Transform(TransformAPI::Combine(parents[i + 1].SimdData(), children[i + 1].SimdData()));
			r[i + 2] = Transform(TransformAPI::Combine(parents[i + 2].SimdData(), children[i + 2].SimdData()));
			r[i + 3] = Transform(TransformAPI::Combine(parents[i + 3].SimdData(), children[i + 3].SimdData()));
		}
		for (; i < count; ++i)
		{
			r[i] = Transform(TransformAPI::Combine(parents[i].SimdData(), children[i].SimdData()));
		}
	}
} // namespace NuMath::Batch

