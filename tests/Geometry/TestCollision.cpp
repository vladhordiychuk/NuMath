// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#include <NuMath/NuMath.hpp>

#include <gtest/gtest.h>

namespace NuMath::Tests
{
	using namespace NuMath::Geometry;

	TEST(CollisionTest, RayAABBHitDirect)
	{
		AABB box(Vector3(-1.0f, -1.0f, 1.0f), Vector3(1.0f, 1.0f, 3.0f));
		Ray ray(Vector3(0.0f, 0.0f, -5.0f), Vector3(0.0f, 0.0f, 1.0f));

		float t = 0.0f;
		bool hit = IntersectRayAABB(ray, box, t);

		EXPECT_TRUE(hit);
		EXPECT_NEAR(t, 6.0f, 1e-4f);
	}

	TEST(CollisionTest, RayAABBMiss)
	{
		AABB box(Vector3(2.0f, 2.0f, 2.0f), Vector3(3.0f, 3.0f, 3.0f));
		Ray ray(Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 1.0f));

		float t = 0.0f;
		bool hit = IntersectRayAABB(ray, box, t);

		EXPECT_FALSE(hit);
	}

	TEST(CollisionTest, RayAABBAxisAlignedAndBoundarySafe)
	{
		AABB box(Vector3(0.0f, 0.0f, 0.0f), Vector3(2.0f, 2.0f, 2.0f));

		// Ray parallel to X and Y slabs, lying exactly on X=0 boundary (0 * inf NaN edge case)
		Ray onBoundary(Vector3(0.0f, 1.0f, -5.0f), Vector3(0.0f, 0.0f, 1.0f));
		float t = -1.0f;
		EXPECT_TRUE(IntersectRayAABB(onBoundary, box, t));
		EXPECT_NEAR(t, 5.0f, 1e-4f);

		// Axis-aligned ray strictly outside X slab must miss cleanly without div-by-zero assert
		Ray outsideParallel(Vector3(3.0f, 1.0f, -5.0f), Vector3(0.0f, 0.0f, 1.0f));
		EXPECT_FALSE(IntersectRayAABB(outsideParallel, box, t));

		// Ray originating inside the box hits at t = 0
		Ray inside(Vector3(1.0f, 1.0f, 1.0f), Vector3(0.0f, 1.0f, 0.0f));
		EXPECT_TRUE(IntersectRayAABB(inside, box, t));
		EXPECT_NEAR(t, 0.0f, 1e-4f);

		// Ray pointing away from the box must miss
		Ray behind(Vector3(1.0f, 1.0f, -5.0f), Vector3(0.0f, 0.0f, -1.0f));
		EXPECT_FALSE(IntersectRayAABB(behind, box, t));
	}

	TEST(CollisionTest, AABBOverlap)
	{
		AABB b1(Vector3(0.0f, 0.0f, 0.0f), Vector3(2.0f, 2.0f, 2.0f));
		AABB b2(Vector3(1.0f, 1.0f, 1.0f), Vector3(3.0f, 3.0f, 3.0f));
		AABB b3(Vector3(5.0f, 5.0f, 5.0f), Vector3(6.0f, 6.0f, 6.0f));

		EXPECT_TRUE(IntersectAABB(b1, b2));
		EXPECT_FALSE(IntersectAABB(b1, b3));
	}

	TEST(CollisionTest, AABBOperations)
	{
		AABB box(Vector3(-2.0f, -4.0f, -6.0f), Vector3(2.0f, 4.0f, 6.0f));

		Vector3 center = box.Center();
		EXPECT_NEAR(center.X(), 0.0f, 1e-5f);
		EXPECT_NEAR(center.Y(), 0.0f, 1e-5f);
		EXPECT_NEAR(center.Z(), 0.0f, 1e-5f);

		Vector3 extents = box.Extents();
		EXPECT_NEAR(extents.X(), 2.0f, 1e-5f);
		EXPECT_NEAR(extents.Y(), 4.0f, 1e-5f);
		EXPECT_NEAR(extents.Z(), 6.0f, 1e-5f);

		Vector3 size = box.Size();
		EXPECT_NEAR(size.X(), 4.0f, 1e-5f);
		EXPECT_NEAR(size.Y(), 8.0f, 1e-5f);
		EXPECT_NEAR(size.Z(), 12.0f, 1e-5f);

		EXPECT_TRUE(box.Contains(Vector3(0.0f, 0.0f, 0.0f)));
		EXPECT_TRUE(box.Contains(Vector3(2.0f, 4.0f, 6.0f)));
		EXPECT_FALSE(box.Contains(Vector3(2.1f, 0.0f, 0.0f)));

		box.Encapsulate(Vector3(5.0f, 0.0f, -10.0f));
		EXPECT_NEAR(box.Max().X(), 5.0f, 1e-5f);
		EXPECT_NEAR(box.Min().Z(), -10.0f, 1e-5f);
	}
} // namespace NuMath::Tests
