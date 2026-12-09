// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#include <NuMath/Algebra/Matrix/Matrix3x3.hpp>
#include <NuMath/Algebra/Vector/Vector3.hpp>
#include <NuMath/Algebra/Quaternion/Quaternion.hpp>

#include <gtest/gtest.h>

namespace NuMath::Tests
{
	TEST(Matrix3x3Test, DefaultConstructorIsIdentity)
	{
		Matrix3x3 m;

		for (int r = 0; r < 3; ++r)
		{
			for (int c = 0; c < 3; ++c)
			{
				if (r == c)
					EXPECT_FLOAT_EQ(m(r, c), 1.0f);
				else
					EXPECT_FLOAT_EQ(m(r, c), 0.0f);
			}
		}
		EXPECT_TRUE(m.IsIdentity());
	}

	TEST(Matrix3x3Test, ScalarConstructorRowMajor)
	{
		Matrix3x3 m(
			1.0f, 2.0f, 3.0f,
			4.0f, 5.0f, 6.0f,
			7.0f, 8.0f, 9.0f
		);

		float val = 1.0f;
		for (int r = 0; r < 3; ++r)
		{
			for (int c = 0; c < 3; ++c)
			{
				EXPECT_FLOAT_EQ(m(r, c), val);
				val += 1.0f;
			}
		}
	}

	TEST(Matrix3x3Test, FromRowsAndFromColumns)
	{
		Vector3 r0(1.0f, 2.0f, 3.0f);
		Vector3 r1(4.0f, 5.0f, 6.0f);
		Vector3 r2(7.0f, 8.0f, 9.0f);

		Matrix3x3 fromRows = Matrix3x3::FromRows(r0, r1, r2);

		Vector3 c0(1.0f, 4.0f, 7.0f);
		Vector3 c1(2.0f, 5.0f, 8.0f);
		Vector3 c2(3.0f, 6.0f, 9.0f);

		Matrix3x3 fromCols = Matrix3x3::FromColumns(c0, c1, c2);

		EXPECT_TRUE(fromRows == fromCols);
	}

	TEST(Matrix3x3Test, AdditionAndSubtraction)
	{
		Matrix3x3 a(
			1.0f, 2.0f, 3.0f,
			4.0f, 5.0f, 6.0f,
			7.0f, 8.0f, 9.0f
		);
		Matrix3x3 b(
			9.0f, 8.0f, 7.0f,
			6.0f, 5.0f, 4.0f,
			3.0f, 2.0f, 1.0f
		);

		Matrix3x3 sum = a + b;

		for (int r = 0; r < 3; ++r)
		{
			for (int c = 0; c < 3; ++c)
			{
				EXPECT_FLOAT_EQ(sum(r, c), 10.0f);
			}
		}

		Matrix3x3 diff = a - a;

		for (int r = 0; r < 3; ++r)
		{
			for (int c = 0; c < 3; ++c)
			{
				EXPECT_FLOAT_EQ(diff(r, c), 0.0f);
			}
		}
	}

	TEST(Matrix3x3Test, MatrixVectorMultiplication)
	{
		Matrix3x3 scale = Matrix3x3::CreateScale(Vector3(2.0f, 3.0f, 4.0f));
		Vector3 v(1.0f, 2.0f, 3.0f);

		Vector3 result = scale * v;

		EXPECT_FLOAT_EQ(result.X(), 2.0f);
		EXPECT_FLOAT_EQ(result.Y(), 6.0f);
		EXPECT_FLOAT_EQ(result.Z(), 12.0f);
	}

	TEST(Matrix3x3Test, MatrixMultiplicationWithIdentity)
	{
		Matrix3x3 m(
			1.0f, 2.0f, 3.0f,
			4.0f, 5.0f, 6.0f,
			7.0f, 8.0f, 9.0f
		);

		Matrix3x3 identity = Matrix3x3::Identity();

		Matrix3x3 res = m * identity;

		EXPECT_TRUE(res == m);
	}

	TEST(Matrix3x3Test, Transpose)
	{
		Matrix3x3 m(
			1.0f, 2.0f, 3.0f,
			4.0f, 5.0f, 6.0f,
			7.0f, 8.0f, 9.0f
		);

		Matrix3x3 t = m.Transpose();
		EXPECT_FLOAT_EQ(t(0, 1), 4.0f);
		EXPECT_FLOAT_EQ(t(1, 0), 2.0f);
		EXPECT_FLOAT_EQ(t(0, 2), 7.0f);
		EXPECT_FLOAT_EQ(t(2, 0), 3.0f);

		EXPECT_TRUE(t.Transpose() == m);
	}

	TEST(Matrix3x3Test, DeterminantAndInverse)
	{
		Matrix3x3 m(
			1.0f, 0.0f, 2.0f,
			2.0f, -1.0f, 3.0f,
			4.0f, 1.0f, 8.0f
		);

		float det = m.Determinant();
		EXPECT_NEAR(det, 1.0f, 1e-4f);

		Matrix3x3 inv = m.Inverse();
		Matrix3x3 identity = m * inv;

		EXPECT_TRUE(identity.NearEqual(Matrix3x3::Identity(), 1e-4f));
	}

	TEST(Matrix3x3Test, CreateRotationFromQuaternion)
	{
		Quaternion q = Quaternion::FromAxisAngle(Vector3::UnitZ(), 1.5707963f);
		Matrix3x3 rot = Matrix3x3::CreateRotation(q);

		Vector3 v(1.0f, 0.0f, 0.0f);
		Vector3 rotated = rot * v;

		EXPECT_NEAR(rotated.X(), 0.0f, 1e-4f);
		EXPECT_NEAR(rotated.Y(), 1.0f, 1e-4f);
		EXPECT_NEAR(rotated.Z(), 0.0f, 1e-4f);
	}

} // namespace NuMath::Tests
