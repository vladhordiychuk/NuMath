// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#include <NuMath/Algebra/Quaternion/Quaternion.hpp>
#include <NuMath/Algebra/Vector/Vector3.hpp>

#include <gtest/gtest.h>

namespace NuMath::Tests
{
    TEST(QuaternionTest, DefaultConstructorIsIdentity)
    {
        Quaternion q;
        EXPECT_FLOAT_EQ(q.X(), 0.0f);
        EXPECT_FLOAT_EQ(q.Y(), 0.0f);
        EXPECT_FLOAT_EQ(q.Z(), 0.0f);
        EXPECT_FLOAT_EQ(q.W(), 1.0f);
        EXPECT_TRUE(q == Quaternion());
    }

    TEST(QuaternionTest, ComponentConstructor)
    {
        Quaternion q(1.0f, 2.0f, 3.0f, 4.0f);
        EXPECT_FLOAT_EQ(q.X(), 1.0f);
        EXPECT_FLOAT_EQ(q.Y(), 2.0f);
        EXPECT_FLOAT_EQ(q.Z(), 3.0f);
        EXPECT_FLOAT_EQ(q.W(), 4.0f);
    }

    TEST(QuaternionTest, MultiplicationIdentity)
    {
        Quaternion q(1.0f, 2.0f, 3.0f, 4.0f);
        Quaternion id;
        Quaternion r1 = q * id;
        Quaternion r2 = id * q;

        EXPECT_FLOAT_EQ(r1.X(), 1.0f);
        EXPECT_FLOAT_EQ(r1.Y(), 2.0f);
        EXPECT_FLOAT_EQ(r1.Z(), 3.0f);
        EXPECT_FLOAT_EQ(r1.W(), 4.0f);

        EXPECT_FLOAT_EQ(r2.X(), 1.0f);
        EXPECT_FLOAT_EQ(r2.Y(), 2.0f);
        EXPECT_FLOAT_EQ(r2.Z(), 3.0f);
        EXPECT_FLOAT_EQ(r2.W(), 4.0f);
    }

    TEST(QuaternionTest, MultiplicationHamiltonRules)
    {
        // i = (1, 0, 0, 0), j = (0, 1, 0, 0), k = (0, 0, 1, 0)
        Quaternion i(1.0f, 0.0f, 0.0f, 0.0f);
        Quaternion j(0.0f, 1.0f, 0.0f, 0.0f);
        Quaternion k(0.0f, 0.0f, 1.0f, 0.0f);

        // i * i = -1 (x=0, y=0, z=0, w=-1)
        Quaternion ii = i * i;
        EXPECT_NEAR(ii.X(), 0.0f, 1e-6f);
        EXPECT_NEAR(ii.Y(), 0.0f, 1e-6f);
        EXPECT_NEAR(ii.Z(), 0.0f, 1e-6f);
        EXPECT_NEAR(ii.W(), -1.0f, 1e-6f);

        // j * j = -1
        Quaternion jj = j * j;
        EXPECT_NEAR(jj.X(), 0.0f, 1e-6f);
        EXPECT_NEAR(jj.Y(), 0.0f, 1e-6f);
        EXPECT_NEAR(jj.Z(), 0.0f, 1e-6f);
        EXPECT_NEAR(jj.W(), -1.0f, 1e-6f);

        // k * k = -1
        Quaternion kk = k * k;
        EXPECT_NEAR(kk.X(), 0.0f, 1e-6f);
        EXPECT_NEAR(kk.Y(), 0.0f, 1e-6f);
        EXPECT_NEAR(kk.Z(), 0.0f, 1e-6f);
        EXPECT_NEAR(kk.W(), -1.0f, 1e-6f);

        // i * j = k
        Quaternion ij = i * j;
        EXPECT_NEAR(ij.X(), 0.0f, 1e-6f);
        EXPECT_NEAR(ij.Y(), 0.0f, 1e-6f);
        EXPECT_NEAR(ij.Z(), 1.0f, 1e-6f);
        EXPECT_NEAR(ij.W(), 0.0f, 1e-6f);

        // j * i = -k
        Quaternion ji = j * i;
        EXPECT_NEAR(ji.X(), 0.0f, 1e-6f);
        EXPECT_NEAR(ji.Y(), 0.0f, 1e-6f);
        EXPECT_NEAR(ji.Z(), -1.0f, 1e-6f);
        EXPECT_NEAR(ji.W(), 0.0f, 1e-6f);
    }

    TEST(QuaternionTest, LengthAndNormalize)
    {
        Quaternion q(1.0f, 2.0f, 3.0f, 4.0f);
        float expectedLenSq = 1.0f + 4.0f + 9.0f + 16.0f; // 30
        float expectedLen = std::sqrt(expectedLenSq);

        EXPECT_NEAR(q.LengthSquared(), expectedLenSq, 1e-5f);
        EXPECT_NEAR(q.Length(), expectedLen, 1e-5f);

        Quaternion norm = q.Normalize();
        EXPECT_NEAR(norm.Length(), 1.0f, 1e-5f);
        EXPECT_NEAR(norm.X(), 1.0f / expectedLen, 1e-5f);
        EXPECT_NEAR(norm.Y(), 2.0f / expectedLen, 1e-5f);
        EXPECT_NEAR(norm.Z(), 3.0f / expectedLen, 1e-5f);
        EXPECT_NEAR(norm.W(), 4.0f / expectedLen, 1e-5f);
    }

    TEST(QuaternionTest, RotateVector)
    {
        // Rotate vector (1, 0, 0) around Z-axis by 90 degrees
        // Axis (0, 0, 1), angle 90 deg -> half angle 45 deg -> sin=sqrt(2)/2, cos=sqrt(2)/2
        float halfAngle = 3.14159265f / 4.0f;
        float s = std::sin(halfAngle);
        float c = std::cos(halfAngle);
        Quaternion rot(0.0f, 0.0f, s, c);

        Vector3 v(1.0f, 0.0f, 0.0f);
        Vector3 rotated = rot.RotateVector(v);

        EXPECT_NEAR(rotated.X(), 0.0f, 1e-5f);
        EXPECT_NEAR(rotated.Y(), 1.0f, 1e-5f);
        EXPECT_NEAR(rotated.Z(), 0.0f, 1e-5f);
    }

} // namespace NuMath::Tests
