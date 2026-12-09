// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#include <NuMath/NuMath.hpp>

#include <gtest/gtest.h>

#include <vector>

namespace NuMath::Tests
{
	TEST(BatchTest, TransformBatchPoints)
	{
		constexpr size_t N = 11;
		std::vector<Vec3Storage> pts(N), r(N);

		Transform t(Vector3(10.0f, 20.0f, 30.0f), Quaternion::Identity(), Vector3(2.0f, 2.0f, 2.0f));

		for (size_t i = 0; i < N; ++i)
		{
			pts[i] = Vec3Storage{ static_cast<float>(i), 1.0f, 0.0f };
		}

		Batch::TransformPoints(r.data(), t, pts.data(), N);

		for (size_t i = 0; i < N; ++i)
		{
			EXPECT_NEAR(r[i].x, pts[i].x * 2.0f + 10.0f, 1e-4f);
			EXPECT_NEAR(r[i].y, pts[i].y * 2.0f + 20.0f, 1e-4f);
			EXPECT_NEAR(r[i].z, pts[i].z * 2.0f + 30.0f, 1e-4f);
		}
	}

} // namespace NuMath::Tests
