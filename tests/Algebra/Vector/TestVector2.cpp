// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#include <NuMath/Algebra/Vector/Vector2.hpp>

#include <gtest/gtest.h>

namespace NuMath::Tests
{
	TEST(Vector2Test, DefaultConstructor)
	{
		Vector2 a;

		EXPECT_FLOAT_EQ(a.X(), 0.0f);
		EXPECT_FLOAT_EQ(a.Y(), 0.0f);
	}

	TEST(Vector2Test, CopyConstructor)
	{
		Vector2 a(1.0f, 2.0f);
		Vector2 b(a);

		EXPECT_FLOAT_EQ(b.X(), 1.0f);
		EXPECT_FLOAT_EQ(b.Y(), 2.0f);
	}

	TEST(Vector2Test, AssignmentOperator)
	{
		Vector2 a(1.0f, 2.0f);
		Vector2 b = a;

		EXPECT_FLOAT_EQ(b.X(), 1.0f);
		EXPECT_FLOAT_EQ(b.Y(), 2.0f);
	}

	TEST(Vector2Test, Addition)
	{
		Vector2 a(1.0f, 2.0f);
		Vector2 b(3.0f, 4.0f);
		Vector2 result = a + b;

		EXPECT_FLOAT_EQ(result.X(), 4.0f);
		EXPECT_FLOAT_EQ(result.Y(), 6.0f);
	}

	TEST(Vector2Test, EqualAddition)
	{
		Vector2 a(1.0f, 2.0f);
		Vector2 b(3.0f, 4.0f);
		a += b;

		EXPECT_FLOAT_EQ(a.X(), 4.0f);
		EXPECT_FLOAT_EQ(a.Y(), 6.0f);
	}

	TEST(Vector2Test, AdditionCommutativity)
	{
		Vector2 a(1.0f, 2.0f);
		Vector2 b(3.0f, 4.0f);

		EXPECT_TRUE(a + b == b + a);
	}

	TEST(Vector2Test, AdditionAssociativity)
	{
		Vector2 a(1.0f, 0.0f);
		Vector2 b(0.0f, 1.0f);
		Vector2 c(0.0f, 0.0f);

		EXPECT_TRUE((a + b) + c == a + (b + c));
	}

	TEST(Vector2Test, Subtraction)
	{
		Vector2 a(3.0f, 4.0f);
		Vector2 b(1.0f, 2.0f);
		Vector2 result = a - b;

		EXPECT_FLOAT_EQ(result.X(), 2.0f);
		EXPECT_FLOAT_EQ(result.Y(), 2.0f);
	}

	TEST(Vector2Test, EqualSubtraction)
	{
		Vector2 a(3.0f, 4.0f);
		Vector2 b(1.0f, 2.0f);
		a -= b;

		EXPECT_FLOAT_EQ(a.X(), 2.0f);
		EXPECT_FLOAT_EQ(a.Y(), 2.0f);
	}

	TEST(Vector2Test, Multiplication)
	{
		Vector2 a(1.0f, 2.0f);
		Vector2 b(3.0f, 4.0f);
		Vector2 result = a * b;

		EXPECT_FLOAT_EQ(result.X(), 3.0f);
		EXPECT_FLOAT_EQ(result.Y(), 8.0f);
	}

	TEST(Vector2Test, EqualMultiplication)
	{
		Vector2 a(1.0f, 2.0f);
		Vector2 b(3.0f, 4.0f);
		a *= b;

		EXPECT_FLOAT_EQ(a.X(), 3.0f);
		EXPECT_FLOAT_EQ(a.Y(), 8.0f);
	}

	TEST(Vector2Test, Division)
	{
		Vector2 a(3.0f, 4.0f);
		Vector2 b(1.0f, 2.0f);
		Vector2 result = a / b;

		EXPECT_FLOAT_EQ(result.X(), 3.0f);
		EXPECT_FLOAT_EQ(result.Y(), 2.0f);
	}

	TEST(Vector2Test, EqualDivision)
	{
		Vector2 a(3.0f, 4.0f);
		Vector2 b(1.0f, 2.0f);
		a /= b;

		EXPECT_FLOAT_EQ(a.X(), 3.0f);
		EXPECT_FLOAT_EQ(a.Y(), 2.0f);
	}

	TEST(Vector2Test, ScalarMultiplication)
	{
		Vector2 a(1.0f, 2.0f);
		float b = 2.0f;
		Vector2 result = a * b;

		EXPECT_FLOAT_EQ(result.X(), 2.0f);
		EXPECT_FLOAT_EQ(result.Y(), 4.0f);
	}

	TEST(Vector2Test, EqualScalarMultiplication)
	{
		Vector2 a(1.0f, 2.0f);
		float b = 2.0f;
		a *= b;

		EXPECT_FLOAT_EQ(a.X(), 2.0f);
		EXPECT_FLOAT_EQ(a.Y(), 4.0f);
	}

	TEST(Vector2Test, ScalarDivision)
	{
		Vector2 a(2.0f, 4.0f);
		float b = 2.0f;
		Vector2 result = a / b;

		EXPECT_FLOAT_EQ(result.X(), 1.0f);
		EXPECT_FLOAT_EQ(result.Y(), 2.0f);
	}

	TEST(Vector2Test, EqualScalarDivision)
	{
		Vector2 a(2.0f, 4.0f);
		float b = 2.0f;
		a /= b;

		EXPECT_FLOAT_EQ(a.X(), 1.0f);
		EXPECT_FLOAT_EQ(a.Y(), 2.0f);
	}

	TEST(Vector2Test, Min)
	{
		Vector2 a(1.0f, 4.0f);
		Vector2 b(2.0f, 1.0f);
		Vector2 result = a.Min(b);

		EXPECT_FLOAT_EQ(result.X(), 1.0f);
		EXPECT_FLOAT_EQ(result.Y(), 1.0f);
	}

	TEST(Vector2Test, Max)
	{
		Vector2 a(1.0f, 4.0f);
		Vector2 b(2.0f, 1.0f);
		Vector2 result = a.Max(b);

		EXPECT_FLOAT_EQ(result.X(), 2.0f);
		EXPECT_FLOAT_EQ(result.Y(), 4.0f);
	}

	TEST(Vector2Test, Abs)
	{
		Vector2 a(-1.0f, 2.0f);
		Vector2 result = a.Abs();

		EXPECT_FLOAT_EQ(result.X(), 1.0f);
		EXPECT_FLOAT_EQ(result.Y(), 2.0f);
	}

	TEST(Vector2Test, Equal)
	{
		Vector2 a(1.0f, 2.0f);
		Vector2 b(1.0f, 2.0f);

		EXPECT_TRUE(a == b);
	}

	TEST(Vector2Test, NegativeEqual)
	{
		Vector2 a(-1.0f, -2.0f);
		Vector2 b(-1.0f, -2.0f);

		EXPECT_TRUE(a == b);
	}

	TEST(Vector2Test, NotEqual)
	{
		Vector2 a(1.0f, 2.0f);
		Vector2 b(2.0f, 1.0f);

		EXPECT_TRUE(a != b);
	}

	TEST(Vector2Test, DotProduct)
	{
		Vector2 a(1.0f, 0.0f);
		Vector2 b(0.0f, 1.0f);
		float dot = a.Dot(b);

		EXPECT_FLOAT_EQ(dot, 0.0f);
	}

	TEST(Vector2Test, OppositeVectors)
	{
		Vector2 a(1.0f, 0.0f);
		Vector2 b(-1.0f, 0.0f);

		EXPECT_FLOAT_EQ(a.Dot(b), -1.0f);
	}

	TEST(Vector2Test, Length)
	{
		Vector2 a(3.0f, 4.0f);
		float length = a.Length();

		EXPECT_NEAR(length, 5.0f, 1e-3f);
	}

	TEST(Vector2Test, Distance)
	{
		Vector2 a(1.0f, 2.0f);
		Vector2 b(4.0f, 6.0f);
		float dist = a.Distance(b);

		EXPECT_NEAR(dist, 5.0f, 1e-3f);
	}

	TEST(Vector2Test, DistanceSymmetry)
	{
		Vector2 a(1.0f, 2.0f);
		Vector2 b(4.0f, 5.0f);
		EXPECT_FLOAT_EQ(a.Distance(b), b.Distance(a));
	}

	TEST(Vector2Test, Normalize)
	{
		Vector2 a(3.0f, 4.0f);
		Vector2 result = a.Normalize();

		EXPECT_NEAR(result.X(), 0.6f, 2e-3f);
		EXPECT_NEAR(result.Y(), 0.8f, 2e-3f);
	}

	TEST(Vector2Test, StorageConversionAndSafety)
	{
		static_assert(sizeof(Vec2Storage) == 8);
		static_assert(alignof(Vec2Storage) == 4);

		Vec2Storage s{ 3.5f, -7.25f };
		Vector2 v(s);
		EXPECT_FLOAT_EQ(v.X(), 3.5f);
		EXPECT_FLOAT_EQ(v.Y(), -7.25f);

		Vec2Storage exported = v.ToStorage();
		EXPECT_FLOAT_EQ(exported.x, 3.5f);
		EXPECT_FLOAT_EQ(exported.y, -7.25f);

		struct SafeBuffer {
			Vec2Storage storage;
			uint32_t canary = 0xDEADBEEF;
		} buf;

		Vector2 v2(123.0f, 456.0f);
		v2.StoreTo(buf.storage);
		EXPECT_FLOAT_EQ(buf.storage.x, 123.0f);
		EXPECT_FLOAT_EQ(buf.storage.y, 456.0f);
		EXPECT_EQ(buf.canary, 0xDEADBEEF);
	}

} // namespace NuMath::Tests
