// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#include <NuMath/Algebra/Matrix/Matrix4x4.hpp>
#include <NuMath/Algebra/Vector/Vector4.hpp>
#include <NuMath/Algebra/Quaternion/Quaternion.hpp>

#include <gtest/gtest.h>

namespace NuMath::Tests
{
	TEST(Matrix4x4Test, DefaultConstructorIsIdentity)
	{
		Matrix4x4 m;

		for (int r = 0; r < 4; ++r)
		{
			for (int c = 0; c < 4; ++c)
			{
				if (r == c)
				{
					EXPECT_FLOAT_EQ(m(r, c), 1.0f);
				}
				else
				{
					EXPECT_FLOAT_EQ(m(r, c), 0.0f);
				}
			}
		}
		EXPECT_TRUE(m.IsIdentity());
	}

	TEST(Matrix4x4Test, ScalarConstructorRowMajor)
	{
		Matrix4x4 m(
			1.0f,  2.0f,  3.0f,  4.0f,
			5.0f,  6.0f,  7.0f,  8.0f,
			9.0f,  10.0f, 11.0f, 12.0f,
			13.0f, 14.0f, 15.0f, 16.0f
		);

		float val = 1.0f;
		for (int r = 0; r < 4; ++r)
		{
			for (int c = 0; c < 4; ++c)
			{
				EXPECT_FLOAT_EQ(m(r, c), val);
				val += 1.0f;
			}
		}
	}

	TEST(Matrix4x4Test, FromRowsAndFromColumns)
	{
		Vector4 r0(1.0f, 2.0f, 3.0f, 4.0f);
		Vector4 r1(5.0f, 6.0f, 7.0f, 8.0f);
		Vector4 r2(9.0f, 10.0f, 11.0f, 12.0f);
		Vector4 r3(13.0f, 14.0f, 15.0f, 16.0f);

		Matrix4x4 fromRows = Matrix4x4::FromRows(r0, r1, r2, r3);

		Vector4 c0(1.0f, 5.0f, 9.0f, 13.0f);
		Vector4 c1(2.0f, 6.0f, 10.0f, 14.0f);
		Vector4 c2(3.0f, 7.0f, 11.0f, 15.0f);
		Vector4 c3(4.0f, 8.0f, 12.0f, 16.0f);

		Matrix4x4 fromCols = Matrix4x4::FromColumns(c0, c1, c2, c3);

		for (int r = 0; r < 4; ++r)
		{
			for (int c = 0; c < 4; ++c)
			{
				EXPECT_FLOAT_EQ(fromRows(r, c), fromCols(r, c));
			}
		}
	}

	TEST(Matrix4x4Test, MultiplicationIdentity)
	{
		Matrix4x4 a(
			1.0f,  2.0f,  3.0f,  4.0f,
			5.0f,  6.0f,  7.0f,  8.0f,
			9.0f,  10.0f, 11.0f, 12.0f,
			13.0f, 14.0f, 15.0f, 16.0f
		);
		Matrix4x4 ident;

		Matrix4x4 r1 = a * ident;
		Matrix4x4 r2 = ident * a;

		for (int r = 0; r < 4; ++r)
		{
			for (int c = 0; c < 4; ++c)
			{
				EXPECT_FLOAT_EQ(r1(r, c), a(r, c));
				EXPECT_FLOAT_EQ(r2(r, c), a(r, c));
			}
		}
	}

	TEST(Matrix4x4Test, MultiplicationGeneral)
	{
		Matrix4x4 a(
			1.0f, 2.0f, 3.0f, 4.0f,
			5.0f, 6.0f, 7.0f, 8.0f,
			2.0f, 1.0f, 0.0f, 3.0f,
			4.0f, 3.0f, 2.0f, 1.0f
		);

		Matrix4x4 b(
			2.0f, 0.0f, 1.0f, 3.0f,
			1.0f, 4.0f, 2.0f, 0.0f,
			3.0f, 2.0f, 1.0f, 4.0f,
			0.0f, 1.0f, 3.0f, 2.0f
		);

		Matrix4x4 res = a * b;

		// Row 0 of a * cols of b:
		// [0][0] = 1*2 + 2*1 + 3*3 + 4*0 = 2 + 2 + 9 + 0 = 13
		// [0][1] = 1*0 + 2*4 + 3*2 + 4*1 = 0 + 8 + 6 + 4 = 18
		// [0][2] = 1*1 + 2*2 + 3*1 + 4*3 = 1 + 4 + 3 + 12 = 20
		// [0][3] = 1*3 + 2*0 + 3*4 + 4*2 = 3 + 0 + 12 + 8 = 23
		EXPECT_FLOAT_EQ(res(0, 0), 13.0f);
		EXPECT_FLOAT_EQ(res(0, 1), 18.0f);
		EXPECT_FLOAT_EQ(res(0, 2), 20.0f);
		EXPECT_FLOAT_EQ(res(0, 3), 23.0f);

		// Row 1 of a * cols of b:
		// [1][0] = 5*2 + 6*1 + 7*3 + 8*0 = 10 + 6 + 21 + 0 = 37
		// [1][1] = 5*0 + 6*4 + 7*2 + 8*1 = 0 + 24 + 14 + 8 = 46
		// [1][2] = 5*1 + 6*2 + 7*1 + 8*3 = 5 + 12 + 7 + 24 = 48
		// [1][3] = 5*3 + 6*0 + 7*4 + 8*2 = 15 + 0 + 28 + 16 = 59
		EXPECT_FLOAT_EQ(res(1, 0), 37.0f);
		EXPECT_FLOAT_EQ(res(1, 1), 46.0f);
		EXPECT_FLOAT_EQ(res(1, 2), 48.0f);
		EXPECT_FLOAT_EQ(res(1, 3), 59.0f);
	}

	TEST(Matrix4x4Test, VectorMultiplication)
	{
		Matrix4x4 a(
			1.0f, 2.0f, 3.0f, 4.0f,
			5.0f, 6.0f, 7.0f, 8.0f,
			9.0f, 1.0f, 2.0f, 0.0f,
			0.0f, 0.0f, 0.0f, 1.0f
		);
		Vector4 v(2.0f, 3.0f, 4.0f, 1.0f);

		Vector4 res = a * v;
		// 1*2 + 2*3 + 3*4 + 4*1 = 2 + 6 + 12 + 4 = 24
		// 5*2 + 6*3 + 7*4 + 8*1 = 10 + 18 + 28 + 8 = 64
		// 9*2 + 1*3 + 2*4 + 0*1 = 18 + 3 + 8 + 0 = 29
		// 0*2 + 0*3 + 0*4 + 1*1 = 1
		EXPECT_FLOAT_EQ(res.X(), 24.0f);
		EXPECT_FLOAT_EQ(res.Y(), 64.0f);
		EXPECT_FLOAT_EQ(res.Z(), 29.0f);
		EXPECT_FLOAT_EQ(res.W(), 1.0f);
	}

	TEST(Matrix4x4Test, Transpose)
	{
		Matrix4x4 m(
			1.0f,  2.0f,  3.0f,  4.0f,
			5.0f,  6.0f,  7.0f,  8.0f,
			9.0f,  10.0f, 11.0f, 12.0f,
			13.0f, 14.0f, 15.0f, 16.0f
		);

		Matrix4x4 t = m.Transpose();

		for (int r = 0; r < 4; ++r)
		{
			for (int c = 0; c < 4; ++c)
			{
				EXPECT_FLOAT_EQ(t(r, c), m(c, r));
			}
		}
	}

	TEST(Matrix4x4Test, Determinant)
	{
		Matrix4x4 ident;
		EXPECT_FLOAT_EQ(ident.Determinant(), 1.0f);

		Matrix4x4 diag(
			2.0f, 0.0f, 0.0f, 0.0f,
			0.0f, 3.0f, 0.0f, 0.0f,
			0.0f, 0.0f, 4.0f, 0.0f,
			0.0f, 0.0f, 0.0f, 5.0f
		);
		EXPECT_FLOAT_EQ(diag.Determinant(), 120.0f);

		Matrix4x4 a(
			3.0f, 2.0f, 0.0f, 1.0f,
			4.0f, 0.0f, 1.0f, 2.0f,
			3.0f, 0.0f, 2.0f, 1.0f,
			9.0f, 2.0f, 3.0f, 1.0f
		);
		// Let's compute determinant of a:
		// Expand along col 1 (which has 2.0, 0, 0, 2.0):
		// -2 * det([4,1,2],[3,2,1],[9,3,1]) + 2 * det([3,0,1],[4,1,2],[3,2,1])
		// det1 = 4*(2-3) - 1*(3-9) + 2*(9-18) = -4 + 6 - 18 = -16.
		// det2 = 3*(1-4) - 0 + 1*(8-3) = -9 + 5 = -4.
		// det(a) = -2*(-16) + 2*(-4) = 32 - 8 = 24.
		EXPECT_NEAR(a.Determinant(), 24.0f, 1e-4f);
	}

	TEST(Matrix4x4Test, Inverse)
	{
		Matrix4x4 a(
			2.0f, 0.0f, 0.0f, 0.0f,
			0.0f, 4.0f, 0.0f, 0.0f,
			0.0f, 0.0f, 5.0f, 0.0f,
			10.0f, 20.0f, 30.0f, 1.0f
		);

		Matrix4x4 inv = a.Inverse();
		Matrix4x4 prod = a * inv;

		for (int r = 0; r < 4; ++r)
		{
			for (int c = 0; c < 4; ++c)
			{
				float expected = (r == c) ? 1.0f : 0.0f;
				EXPECT_NEAR(prod(r, c), expected, 1e-4f);
			}
		}

		Matrix4x4 b(
			1.0f, 3.0f, 2.0f, 4.0f,
			2.0f, 1.0f, 0.0f, 1.0f,
			0.0f, 2.0f, 1.0f, 3.0f,
			1.0f, 0.0f, 2.0f, 1.0f
		);
		Matrix4x4 invB = b.Inverse();
		Matrix4x4 prodB = b * invB;

		for (int r = 0; r < 4; ++r)
		{
			for (int c = 0; c < 4; ++c)
			{
				float expected = (r == c) ? 1.0f : 0.0f;
				EXPECT_NEAR(prodB(r, c), expected, 1e-4f);
			}
		}
	}

	TEST(Matrix4x4Test, Decompose)
	{
		// Test 1: Identity Matrix
		{
			Matrix4x4 id;
			Vector3 t, s;
			Vector4 r;
			id.Decompose(t, r, s);
			EXPECT_NEAR(t.X(), 0.0f, 1e-5f);
			EXPECT_NEAR(t.Y(), 0.0f, 1e-5f);
			EXPECT_NEAR(t.Z(), 0.0f, 1e-5f);
			EXPECT_NEAR(s.X(), 1.0f, 1e-5f);
			EXPECT_NEAR(s.Y(), 1.0f, 1e-5f);
			EXPECT_NEAR(s.Z(), 1.0f, 1e-5f);
			EXPECT_NEAR(std::abs(r.W()), 1.0f, 1e-5f);
		}

		// Test 2: Pure Translation
		{
			Matrix4x4 m = Matrix4x4::CreateTranslation(Vector3(12.0f, -7.5f, 42.0f));
			Vector3 t, s;
			Vector4 r;
			m.Decompose(t, r, s);
			EXPECT_NEAR(t.X(), 12.0f, 1e-5f);
			EXPECT_NEAR(t.Y(), -7.5f, 1e-5f);
			EXPECT_NEAR(t.Z(), 42.0f, 1e-5f);
			EXPECT_NEAR(s.X(), 1.0f, 1e-5f);
			EXPECT_NEAR(s.Y(), 1.0f, 1e-5f);
			EXPECT_NEAR(s.Z(), 1.0f, 1e-5f);
			EXPECT_NEAR(std::abs(r.W()), 1.0f, 1e-5f);
		}

		// Test 3: Pure Scale
		{
			Matrix4x4 m = Matrix4x4::CreateScale(Vector3(2.0f, 3.5f, 0.5f));
			Vector3 t, s;
			Vector4 r;
			m.Decompose(t, r, s);
			EXPECT_NEAR(t.X(), 0.0f, 1e-5f);
			EXPECT_NEAR(t.Y(), 0.0f, 1e-5f);
			EXPECT_NEAR(t.Z(), 0.0f, 1e-5f);
			EXPECT_NEAR(s.X(), 2.0f, 1e-5f);
			EXPECT_NEAR(s.Y(), 3.5f, 1e-5f);
			EXPECT_NEAR(s.Z(), 0.5f, 1e-5f);
			EXPECT_NEAR(std::abs(r.W()), 1.0f, 1e-5f);
		}

		// Test 4: Pure Rotation (90 deg around Z)
		{
			Quaternion q = Quaternion::FromAxisAngle(Vector3(0.0f, 0.0f, 1.0f), 1.5707963f);
			Matrix4x4 m = Matrix4x4::CreateRotation(q);
			Vector3 t, s;
			Vector4 r;
			m.Decompose(t, r, s);
			EXPECT_NEAR(t.X(), 0.0f, 1e-5f);
			EXPECT_NEAR(t.Y(), 0.0f, 1e-5f);
			EXPECT_NEAR(t.Z(), 0.0f, 1e-5f);
			EXPECT_NEAR(s.X(), 1.0f, 1e-4f);
			EXPECT_NEAR(s.Y(), 1.0f, 1e-4f);
			EXPECT_NEAR(s.Z(), 1.0f, 1e-4f);
			// sin(pi/4) = 0.70710678, cos(pi/4) = 0.70710678
			EXPECT_NEAR(std::abs(r.Z()), 0.70710678f, 1e-4f);
			EXPECT_NEAR(std::abs(r.W()), 0.70710678f, 1e-4f);
		}

		// Test 5: Full TRS combined
		{
			Vector3 pos(5.0f, -3.0f, 10.0f);
			Vector3 scale(2.0f, 3.0f, 4.0f);
			Quaternion rot = Quaternion::FromAxisAngle(Vector3(0.0f, 1.0f, 0.0f), 0.785398f);
			Matrix4x4 m = Matrix4x4::CreateTranslation(pos) * Matrix4x4::CreateRotation(rot) * Matrix4x4::CreateScale(scale);
			Vector3 t, s;
			Vector4 r;
			m.Decompose(t, r, s);
			EXPECT_NEAR(t.X(), pos.X(), 1e-4f);
			EXPECT_NEAR(t.Y(), pos.Y(), 1e-4f);
			EXPECT_NEAR(t.Z(), pos.Z(), 1e-4f);
			EXPECT_NEAR(s.X(), scale.X(), 1e-4f);
			EXPECT_NEAR(s.Y(), scale.Y(), 1e-4f);
			EXPECT_NEAR(s.Z(), scale.Z(), 1e-4f);
			EXPECT_NEAR(std::abs(r.Y()), std::abs(rot.Y()), 1e-4f);
			EXPECT_NEAR(std::abs(r.W()), std::abs(rot.W()), 1e-4f);
		}
	}

} // namespace NuMath::Tests
