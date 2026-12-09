// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#include <NuMath/NuMath.hpp>

#include <gtest/gtest.h>

#include <vector>

namespace NuMath::Tests
{
	TEST(BatchTest, VectorBatchAdd)
	{
		constexpr size_t N = 37;
		std::vector<Vec3Storage> a(N), b(N), r(N);

		for (size_t i = 0; i < N; ++i)
		{
			a[i] = Vec3Storage{ static_cast<float>(i), 1.0f, 2.0f };
			b[i] = Vec3Storage{ 2.0f, static_cast<float>(i), 3.0f };
		}

		Batch::Add(r.data(), a.data(), b.data(), N);

		for (size_t i = 0; i < N; ++i)
		{
			EXPECT_NEAR(r[i].x, a[i].x + b[i].x, 1e-4f);
			EXPECT_NEAR(r[i].y, a[i].y + b[i].y, 1e-4f);
			EXPECT_NEAR(r[i].z, a[i].z + b[i].z, 1e-4f);
		}
	}

} // namespace NuMath::Tests
