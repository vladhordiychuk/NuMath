// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#include <NuMath/NuMath.hpp>

#include <gtest/gtest.h>

#include <vector>

namespace NuMath::Tests
{
	TEST(MatrixBatchTest, Mat4AddSubMul)
	{
		constexpr size_t N = 17; // Non-multiple of 4 to exercise tail loop
		std::vector<Matrix4x4> a(N), b(N), rAdd(N), rSub(N), rMul(N);

		for (size_t i = 0; i < N; ++i)
		{
			float f = static_cast<float>(i + 1);
			a[i] = Matrix4x4::CreateTranslation(Vector3(f, f * 2.0f, -f));
			b[i] = Matrix4x4::CreateScale(Vector3(2.0f, 3.0f, 4.0f));
		}

		Batch::Add(rAdd.data(), a.data(), b.data(), N);
		Batch::Sub(rSub.data(), a.data(), b.data(), N);
		Batch::Mul(rMul.data(), a.data(), b.data(), N);

		for (size_t i = 0; i < N; ++i)
		{
			EXPECT_TRUE(rAdd[i].NearEqual(a[i] + b[i], 1e-4f));
			EXPECT_TRUE(rSub[i].NearEqual(a[i] - b[i], 1e-4f));
			EXPECT_TRUE(rMul[i].NearEqual(a[i] * b[i], 1e-4f));
		}
	}

	TEST(MatrixBatchTest, Mat4TransposeInverseDeterminant)
	{
		constexpr size_t N = 19;
		std::vector<Matrix4x4> src(N), rTrans(N), rInv(N);
		std::vector<float> rDet(N);

		for (size_t i = 0; i < N; ++i)
		{
			float f = static_cast<float>(i + 1);
			src[i] = Matrix4x4::CreateTranslation(Vector3(f, -f, 0.5f * f))
			       * Matrix4x4::CreateScale(Vector3(1.5f, 2.0f, 0.5f));
		}

		Batch::Transpose(rTrans.data(), src.data(), N);
		Batch::Inverse(rInv.data(), src.data(), N);
		Batch::Determinant(rDet.data(), src.data(), N);

		for (size_t i = 0; i < N; ++i)
		{
			EXPECT_TRUE(rTrans[i].NearEqual(src[i].Transpose(), 1e-4f));
			EXPECT_TRUE((src[i] * rInv[i]).NearEqual(Matrix4x4::Identity(), 1e-3f));
			EXPECT_NEAR(rDet[i], src[i].Determinant(), 1e-3f);
		}
	}

	TEST(MatrixBatchTest, Mat4StreamOperations)
	{
		constexpr size_t N = 13;
		std::vector<Matrix4x4> a(N), b(N), rAdd(N), rMul(N), rTrans(N), rInv(N);

		for (size_t i = 0; i < N; ++i)
		{
			float f = static_cast<float>(i + 1);
			a[i] = Matrix4x4::CreateTranslation(Vector3(f, 1.0f, 2.0f));
			b[i] = Matrix4x4::CreateScale(Vector3(2.0f, 2.0f, 2.0f));
		}

		Batch::StreamAdd(rAdd.data(), a.data(), b.data(), N);
		Batch::StreamMul(rMul.data(), a.data(), b.data(), N);
		Batch::StreamTranspose(rTrans.data(), a.data(), N);
		Batch::StreamInverse(rInv.data(), a.data(), N);

		for (size_t i = 0; i < N; ++i)
		{
			EXPECT_TRUE(rAdd[i].NearEqual(a[i] + b[i], 1e-4f));
			EXPECT_TRUE(rMul[i].NearEqual(a[i] * b[i], 1e-4f));
			EXPECT_TRUE(rTrans[i].NearEqual(a[i].Transpose(), 1e-4f));
			EXPECT_TRUE((a[i] * rInv[i]).NearEqual(Matrix4x4::Identity(), 1e-3f));
		}
	}

	TEST(MatrixBatchTest, Mat2AndMat3BatchOperations)
	{
		constexpr size_t N = 11;
		std::vector<Mat2Storage> a2(N), b2(N), r2(N);
		std::vector<Mat3Storage> a3(N), b3(N), r3(N);

		for (size_t i = 0; i < N; ++i)
		{
			float f = static_cast<float>(i + 1);
			a2[i] = Mat2Storage{ { { f, 1.0f }, { 0.0f, 2.0f } } };
			b2[i] = Mat2Storage{ { { 1.0f, 0.5f }, { 2.0f, f } } };

			a3[i] = Mat3Storage{ { { f, 0.0f, 0.0f }, { 0.0f, 2.0f, 0.0f }, { 0.0f, 0.0f, 3.0f } } };
			b3[i] = Mat3Storage{ { { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } } };
		}

		Batch::Add(r2.data(), a2.data(), b2.data(), N);
		Batch::Add(r3.data(), a3.data(), b3.data(), N);

		for (size_t i = 0; i < N; ++i)
		{
			EXPECT_NEAR(r2[i].cols[0].x, a2[i].cols[0].x + b2[i].cols[0].x, 1e-4f);
			EXPECT_NEAR(r2[i].cols[1].y, a2[i].cols[1].y + b2[i].cols[1].y, 1e-4f);

			EXPECT_NEAR(r3[i].cols[0].x, a3[i].cols[0].x + b3[i].cols[0].x, 1e-4f);
			EXPECT_NEAR(r3[i].cols[1].y, a3[i].cols[1].y + b3[i].cols[1].y, 1e-4f);
			EXPECT_NEAR(r3[i].cols[2].z, a3[i].cols[2].z + b3[i].cols[2].z, 1e-4f);
		}
	}

} // namespace NuMath::Tests
