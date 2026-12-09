// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#include <NuMath/NuMath.hpp>

#include <gtest/gtest.h>

#include <vector>

namespace NuMath::Tests
{
	TEST(BatchTest, QuaternionBatchRotate)
	{
		constexpr size_t N = 19;
		std::vector<Vec3Storage> v(N), r(N);

		Quaternion q = Quaternion::FromAxisAngle(Vector3::UnitZ(), NU_HALF_PI<float>);
		QuatStorage qs = q.ToStorage();

		for (size_t i = 0; i < N; ++i)
		{
			v[i] = Vec3Storage{ 1.0f, 0.0f, 0.0f };
		}

		Batch::RotateVectors(r.data(), qs, v.data(), N);

		for (size_t i = 0; i < N; ++i)
		{
			EXPECT_NEAR(r[i].x, 0.0f, 1e-4f);
			EXPECT_NEAR(r[i].y, 1.0f, 1e-4f);
			EXPECT_NEAR(r[i].z, 0.0f, 1e-4f);
		}
	}

} // namespace NuMath::Tests
