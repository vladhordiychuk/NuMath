// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#include <NuMath/Algebra/Matrix/Matrix2x2.hpp>
#include <NuMath/Algebra/Vector/Vector2.hpp>

#include <gtest/gtest.h>

namespace NuMath::Tests
{
	TEST(Matrix2x2Test, DefaultConstructorIsIdentity)
	{
		Matrix2x2 m;

		EXPECT_FLOAT_EQ(m(0, 0), 1.0f);
		EXPECT_FLOAT_EQ(m(0, 1), 0.0f);
		EXPECT_FLOAT_EQ(m(1, 0), 0.0f);
		EXPECT_FLOAT_EQ(m(1, 1), 1.0f);
		EXPECT_TRUE(m.IsIdentity());
	}

	TEST(Matrix2x2Test, ScalarConstructorRowMajor)
	{
		Matrix2x2 m(1.0f, 2.0f,
		            3.0f, 4.0f);

		EXPECT_FLOAT_EQ(m(0, 0), 1.0f);
		EXPECT_FLOAT_EQ(m(0, 1), 2.0f);
		EXPECT_FLOAT_EQ(m(1, 0), 3.0f);
		EXPECT_FLOAT_EQ(m(1, 1), 4.0f);
	}

	TEST(Matrix2x2Test, FromRowsAndFromColumns)
	{
		Vector2 r0(1.0f, 2.0f);
		Vector2 r1(3.0f, 4.0f);

		Matrix2x2 fromRows = Matrix2x2::FromRows(r0, r1);
		EXPECT_FLOAT_EQ(fromRows(0, 0), 1.0f);
		EXPECT_FLOAT_EQ(fromRows(0, 1), 2.0f);
		EXPECT_FLOAT_EQ(fromRows(1, 0), 3.0f);
		EXPECT_FLOAT_EQ(fromRows(1, 1), 4.0f);

		Vector2 c0(1.0f, 3.0f);
		Vector2 c1(2.0f, 4.0f);

		Matrix2x2 fromCols = Matrix2x2::FromColumns(c0, c1);
		EXPECT_TRUE(fromRows == fromCols);
	}

	TEST(Matrix2x2Test, AdditionAndSubtraction)
	{
		Matrix2x2 a(1.0f, 2.0f,
		            3.0f, 4.0f);
		Matrix2x2 b(5.0f, 6.0f,
		            7.0f, 8.0f);

		Matrix2x2 sum = a + b;
		EXPECT_FLOAT_EQ(sum(0, 0), 6.0f);
		EXPECT_FLOAT_EQ(sum(0, 1), 8.0f);
		EXPECT_FLOAT_EQ(sum(1, 0), 10.0f);
		EXPECT_FLOAT_EQ(sum(1, 1), 12.0f);

		Matrix2x2 diff = b - a;
		EXPECT_FLOAT_EQ(diff(0, 0), 4.0f);
		EXPECT_FLOAT_EQ(diff(0, 1), 4.0f);
		EXPECT_FLOAT_EQ(diff(1, 0), 4.0f);
		EXPECT_FLOAT_EQ(diff(1, 1), 4.0f);

		a += b;
		EXPECT_TRUE(a == sum);

		a -= b;
		EXPECT_FLOAT_EQ(a(0, 0), 1.0f);
		EXPECT_FLOAT_EQ(a(0, 1), 2.0f);
		EXPECT_FLOAT_EQ(a(1, 0), 3.0f);
		EXPECT_FLOAT_EQ(a(1, 1), 4.0f);
	}

	TEST(Matrix2x2Test, MatrixMultiplication)
	{
		Matrix2x2 a(1.0f, 2.0f,
		            3.0f, 4.0f);
		Matrix2x2 b(2.0f, 0.0f,
		            1.0f, 2.0f);

		Matrix2x2 c = a * b;
		EXPECT_FLOAT_EQ(c(0, 0), 4.0f);
		EXPECT_FLOAT_EQ(c(0, 1), 4.0f);
		EXPECT_FLOAT_EQ(c(1, 0), 10.0f);
		EXPECT_FLOAT_EQ(c(1, 1), 8.0f);

		Matrix2x2 id = Matrix2x2::Identity();
		EXPECT_TRUE(a * id == a);
		EXPECT_TRUE(id * a == a);
	}

	TEST(Matrix2x2Test, VectorMultiplication)
	{
		Matrix2x2 a(1.0f, 2.0f,
		            3.0f, 4.0f);
		Vector2 v(2.0f, 3.0f);

		Vector2 res = a * v;
		EXPECT_FLOAT_EQ(res.X(), 8.0f);
		EXPECT_FLOAT_EQ(res.Y(), 18.0f);
	}

	TEST(Matrix2x2Test, Transpose)
	{
		Matrix2x2 a(1.0f, 2.0f,
		            3.0f, 4.0f);

		Matrix2x2 t = a.Transpose();
		EXPECT_FLOAT_EQ(t(0, 0), 1.0f);
		EXPECT_FLOAT_EQ(t(0, 1), 3.0f);
		EXPECT_FLOAT_EQ(t(1, 0), 2.0f);
		EXPECT_FLOAT_EQ(t(1, 1), 4.0f);

		EXPECT_TRUE(t.Transpose() == a);
	}

	TEST(Matrix2x2Test, Determinant)
	{
		Matrix2x2 a(1.0f, 2.0f,
		            3.0f, 4.0f);
		EXPECT_FLOAT_EQ(a.Determinant(), -2.0f);

		Matrix2x2 id = Matrix2x2::Identity();
		EXPECT_FLOAT_EQ(id.Determinant(), 1.0f);
	}

	TEST(Matrix2x2Test, Inverse)
	{
		Matrix2x2 a(4.0f, 7.0f,
		            2.0f, 6.0f);

		Matrix2x2 inv = a.Inverse();
		Matrix2x2 product = a * inv;
		Matrix2x2 id = Matrix2x2::Identity();

		EXPECT_TRUE(product.NearEqual(id, 1e-5f));
	}

	TEST(Matrix2x2Test, RotationAndScale)
	{
		float angle = 3.14159265f / 2.0f;
		Matrix2x2 rot = Matrix2x2::CreateRotation(angle);

		Vector2 v(1.0f, 0.0f);
		Vector2 rotated = rot * v;

		EXPECT_NEAR(rotated.X(), 0.0f, 1e-5f);
		EXPECT_NEAR(rotated.Y(), 1.0f, 1e-5f);

		Matrix2x2 scale = Matrix2x2::CreateScale(Vector2(2.0f, 3.0f));
		Vector2 scaled = scale * Vector2(4.0f, 5.0f);

		EXPECT_FLOAT_EQ(scaled.X(), 8.0f);
		EXPECT_FLOAT_EQ(scaled.Y(), 15.0f);
	}

	TEST(Matrix2x2Test, RowColumnAccess)
	{
		Matrix2x2 m(1.0f, 2.0f,
		            3.0f, 4.0f);

		Vector2 col0 = m.GetColumn(0);
		Vector2 col1 = m.GetColumn(1);
		EXPECT_FLOAT_EQ(col0.X(), 1.0f);
		EXPECT_FLOAT_EQ(col0.Y(), 3.0f);
		EXPECT_FLOAT_EQ(col1.X(), 2.0f);
		EXPECT_FLOAT_EQ(col1.Y(), 4.0f);

		Vector2 row0 = m.GetRow(0);
		Vector2 row1 = m.GetRow(1);
		EXPECT_FLOAT_EQ(row0.X(), 1.0f);
		EXPECT_FLOAT_EQ(row0.Y(), 2.0f);
		EXPECT_FLOAT_EQ(row1.X(), 3.0f);
		EXPECT_FLOAT_EQ(row1.Y(), 4.0f);

		m.SetColumn(0, Vector2(10.0f, 30.0f));
		EXPECT_FLOAT_EQ(m(0, 0), 10.0f);
		EXPECT_FLOAT_EQ(m(1, 0), 30.0f);

		m.SetRow(1, Vector2(70.0f, 80.0f));
		EXPECT_FLOAT_EQ(m(1, 0), 70.0f);
		EXPECT_FLOAT_EQ(m(1, 1), 80.0f);
	}

	TEST(Matrix2x2Test, ElementReferenceAccess)
	{
		Matrix2x2 m;
		m(0, 1) = 42.0f;
		EXPECT_FLOAT_EQ(m(0, 1), 42.0f);
	}

	TEST(Matrix2x2Test, SizeAndAlignment)
	{
#if defined(NU_MATH_FORCE_SCALAR)
		static_assert(sizeof(Matrix2x2) == 32, "Scalar Matrix2x2 must be 32 bytes (two NuVec4 columns)");
		EXPECT_EQ(sizeof(Matrix2x2), 32u);
#else
		static_assert(sizeof(Matrix2x2) == 16, "Matrix2x2 must be exactly 16 bytes (one SIMD register)");
		EXPECT_EQ(sizeof(Matrix2x2), 16u);
#endif
		static_assert(alignof(Matrix2x2) == 16, "Matrix2x2 alignment must be 16 bytes");
	}

} // namespace NuMath::Tests
