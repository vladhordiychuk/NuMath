// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#include <NuMath/Algebra/Transform/Transform.hpp>
#include <NuMath/Algebra/Vector/Vector3.hpp>
#include <NuMath/Algebra/Quaternion/Quaternion.hpp>
#include <NuMath/Algebra/Matrix/Matrix4x4.hpp>

#include <gtest/gtest.h>

namespace NuMath::Tests
{
	TEST(TransformTest, DefaultConstructorIsIdentity)
	{
		Transform t;

		EXPECT_TRUE(t.GetPosition() == Vector3::Zero());
		EXPECT_TRUE(t.GetRotation() == Quaternion::Identity());
		EXPECT_TRUE(t.GetScale() == Vector3::One());

		Matrix4x4 mat = t.GetMatrix();
		EXPECT_TRUE(mat.IsIdentity());
	}

	TEST(TransformTest, ComponentConstructorAndGetters)
	{
		Vector3 pos(10.0f, 20.0f, 30.0f);
		Quaternion rot = Quaternion::FromAxisAngle(Vector3::UnitY(), 0.5f);
		Vector3 scale(2.0f, 2.0f, 2.0f);

		Transform t(pos, rot, scale);

		EXPECT_TRUE(t.GetPosition() == pos);
		EXPECT_TRUE(t.GetRotation() == rot);
		EXPECT_TRUE(t.GetScale() == scale);
	}

	TEST(TransformTest, TransformPoint)
	{
		Transform t(Vector3(10.0f, 0.0f, 0.0f), Quaternion::Identity(), Vector3(2.0f, 2.0f, 2.0f));
		Vector3 p(1.0f, 2.0f, 3.0f);

		Vector3 transformed = t.TransformPoint(p);

		EXPECT_FLOAT_EQ(transformed.X(), 12.0f);
		EXPECT_FLOAT_EQ(transformed.Y(), 4.0f);
		EXPECT_FLOAT_EQ(transformed.Z(), 6.0f);
	}

	TEST(TransformTest, TransformDirectionIgnoresPosition)
	{
		Transform t(Vector3(100.0f, 200.0f, 300.0f), Quaternion::Identity(), Vector3::One());
		Vector3 dir(1.0f, 0.0f, 0.0f);

		Vector3 result = t.TransformDirection(dir);

		EXPECT_FLOAT_EQ(result.X(), 1.0f);
		EXPECT_FLOAT_EQ(result.Y(), 0.0f);
		EXPECT_FLOAT_EQ(result.Z(), 0.0f);
	}

	TEST(TransformTest, ForwardUpRightVectors)
	{
		Transform t;

		EXPECT_TRUE(t.GetUp().NearEqual(Vector3::UnitY()));
		EXPECT_TRUE(t.GetRight().NearEqual(Vector3::UnitX()));
		EXPECT_TRUE(t.GetForward().NearEqual(Vector3(0.0f, 0.0f, -1.0f)));
	}


	TEST(TransformTest, CombineParentChild)
	{
		Transform parent(Vector3(10.0f, 0.0f, 0.0f), Quaternion::Identity(), Vector3::One());
		Transform child(Vector3(0.0f, 5.0f, 0.0f), Quaternion::Identity(), Vector3::One());

		Transform world = parent * child;

		EXPECT_FLOAT_EQ(world.GetPosition().X(), 10.0f);
		EXPECT_FLOAT_EQ(world.GetPosition().Y(), 5.0f);
		EXPECT_FLOAT_EQ(world.GetPosition().Z(), 0.0f);
	}

	TEST(TransformTest, Inverse)
	{
		Transform t(Vector3(5.0f, -3.0f, 2.0f), Quaternion::FromAxisAngle(Vector3::UnitY(), 0.785f), Vector3(2.0f, 2.0f, 2.0f));
		Transform inv = t.Inverse();

		Transform identity = t * inv;

		EXPECT_TRUE(identity.GetPosition().NearEqual(Vector3::Zero(), 1e-4f));
		EXPECT_TRUE(identity.GetScale().NearEqual(Vector3::One(), 1e-4f));
	}

	TEST(TransformTest, MatrixEquivalence)
	{
		Transform t(Vector3(1.0f, 2.0f, 3.0f), Quaternion::FromAxisAngle(Vector3::UnitZ(), 0.5f), Vector3(2.0f, 3.0f, 4.0f));
		Matrix4x4 mat = t.GetMatrix();

		Vector3 point(4.0f, 5.0f, 6.0f);
		Vector3 fromTransform = t.TransformPoint(point);
		Vector4 fromMatrix = mat * Vector4(point.X(), point.Y(), point.Z(), 1.0f);

		EXPECT_NEAR(fromTransform.X(), fromMatrix.X(), 1e-4f);
		EXPECT_NEAR(fromTransform.Y(), fromMatrix.Y(), 1e-4f);
		EXPECT_NEAR(fromTransform.Z(), fromMatrix.Z(), 1e-4f);
	}

} // namespace NuMath::Tests
