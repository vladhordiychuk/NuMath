// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#include <NuMath/NuMath.hpp>

#include <gtest/gtest.h>

#include <array>
#include <vector>

namespace NuMath::Tests
{
	TEST(BatchSoATest, MakeViewAndBinaryArithmetic)
	{
		constexpr size_t N = 37; // Non-multiple of 8 to exercise SIMD + scalar tail
		alignas(32) float ax[N], ay[N], az[N];
		alignas(32) float bx[N], by[N], bz[N];
		alignas(32) float rx[N], ry[N], rz[N];

		for (size_t i = 0; i < N; ++i)
		{
			ax[i] = static_cast<float>(i + 1);
			ay[i] = static_cast<float>(i) * 0.5f + 1.0f;
			az[i] = -static_cast<float>(i) - 1.0f;

			bx[i] = 2.0f;
			by[i] = 4.0f;
			bz[i] = -2.0f;
		}

		auto va = Batch::SoA::MakeView(ax, ay, az);
		auto vb = Batch::SoA::MakeView(bx, by, bz);
		auto vr = Batch::SoA::MakeView(rx, ry, rz);

		Batch::SoA::Add(vr, va, vb, N);
		for (size_t i = 0; i < N; ++i)
		{
			EXPECT_NEAR(rx[i], ax[i] + bx[i], 1e-4f);
			EXPECT_NEAR(ry[i], ay[i] + by[i], 1e-4f);
			EXPECT_NEAR(rz[i], az[i] + bz[i], 1e-4f);
		}

		Batch::SoA::Sub(vr, va, vb, N);
		for (size_t i = 0; i < N; ++i)
		{
			EXPECT_NEAR(rx[i], ax[i] - bx[i], 1e-4f);
			EXPECT_NEAR(ry[i], ay[i] - by[i], 1e-4f);
			EXPECT_NEAR(rz[i], az[i] - bz[i], 1e-4f);
		}

		Batch::SoA::Mul(vr, va, vb, N);
		for (size_t i = 0; i < N; ++i)
		{
			EXPECT_NEAR(rx[i], ax[i] * bx[i], 1e-4f);
			EXPECT_NEAR(ry[i], ay[i] * by[i], 1e-4f);
			EXPECT_NEAR(rz[i], az[i] * bz[i], 1e-4f);
		}

		Batch::SoA::Div(vr, va, vb, N);
		for (size_t i = 0; i < N; ++i)
		{
			EXPECT_NEAR(rx[i], ax[i] / bx[i], 1e-4f);
			EXPECT_NEAR(ry[i], ay[i] / by[i], 1e-4f);
			EXPECT_NEAR(rz[i], az[i] / bz[i], 1e-4f);
		}
	}

	TEST(BatchSoATest, ScalarOverloads)
	{
		constexpr size_t N = 29;
		alignas(32) float x[N], y[N];
		for (size_t i = 0; i < N; ++i)
		{
			x[i] = static_cast<float>(i + 1);
			y[i] = static_cast<float>(i + 1) * 2.0f;
		}

		auto view = Batch::SoA::MakeView(x, y);

		// Matches README Quick Start usage
		Batch::SoA::Mul(view, view, 0.5f, N);
		for (size_t i = 0; i < N; ++i)
		{
			EXPECT_NEAR(x[i], static_cast<float>(i + 1) * 0.5f, 1e-4f);
			EXPECT_NEAR(y[i], static_cast<float>(i + 1) * 1.0f, 1e-4f);
		}

		Batch::SoA::Add(view, view, 1.0f, N);
		Batch::SoA::Sub(view, view, 1.0f, N);
		Batch::SoA::Div(view, view, 0.5f, N);
		for (size_t i = 0; i < N; ++i)
		{
			EXPECT_NEAR(x[i], static_cast<float>(i + 1), 1e-4f);
			EXPECT_NEAR(y[i], static_cast<float>(i + 1) * 2.0f, 1e-4f);
		}
	}

	TEST(BatchSoATest, DotProduct)
	{
		constexpr size_t N = 35;
		alignas(32) float ax[N], ay[N], az[N];
		alignas(32) float bx[N], by[N], bz[N];
		alignas(32) float out[N];

		for (size_t i = 0; i < N; ++i)
		{
			ax[i] = static_cast<float>(i);
			ay[i] = 2.0f;
			az[i] = -1.0f;

			bx[i] = 3.0f;
			by[i] = static_cast<float>(i) * 0.5f;
			bz[i] = 4.0f;
		}

		auto va = Batch::SoA::MakeView(ax, ay, az);
		auto vb = Batch::SoA::MakeView(bx, by, bz);

		Batch::SoA::Dot(out, va, vb, N);

		for (size_t i = 0; i < N; ++i)
		{
			float expected = ax[i] * bx[i] + ay[i] * by[i] + az[i] * bz[i];
			EXPECT_NEAR(out[i], expected, 1e-3f);
		}
	}

	TEST(BatchSoATest, PackAndUnpackRoundTrip)
	{
		constexpr size_t N = 19;
		std::vector<Vec4Storage> src(N), dst(N);
		std::vector<float> sx(N), sy(N), sz(N), sw(N);

		for (size_t i = 0; i < N; ++i)
		{
			float f = static_cast<float>(i);
			src[i] = Vec4Storage{ f, f + 0.1f, f + 0.2f, f + 0.3f };
		}

		SoAVec4 view = Batch::SoA::MakeView(sx.data(), sy.data(), sz.data(), sw.data());
		Batch::SoA::Pack(view, src.data(), N);
		Batch::SoA::Unpack(dst.data(), static_cast<SoAVec4Const>(view), N);

		for (size_t i = 0; i < N; ++i)
		{
			EXPECT_FLOAT_EQ(dst[i].x, src[i].x);
			EXPECT_FLOAT_EQ(dst[i].y, src[i].y);
			EXPECT_FLOAT_EQ(dst[i].z, src[i].z);
			EXPECT_FLOAT_EQ(dst[i].w, src[i].w);
		}
	}

	TEST(BatchSoATest, StreamingPathAndUnalignedSafety)
	{
		// Exceeds kStreamThreshold (32768) to exercise Stream + SFence path
		constexpr size_t N = 32773;
		std::vector<float> ax(N, 2.0f), ay(N, 3.0f);
		std::vector<float> bx(N, 4.0f), by(N, 5.0f);
		std::vector<float> rx(N, 0.0f), ry(N, 0.0f);
		std::vector<float> dotOut(N, 0.0f);

		auto va = Batch::SoA::MakeView(ax.data(), ay.data());
		auto vb = Batch::SoA::MakeView(bx.data(), by.data());
		auto vr = Batch::SoA::MakeView(rx.data(), ry.data());

		Batch::SoA::Add(vr, va, vb, N);
		Batch::SoA::Dot(dotOut.data(), va, vb, N);

		EXPECT_NEAR(rx[0], 6.0f, 1e-4f);
		EXPECT_NEAR(ry[N - 1], 8.0f, 1e-4f);
		EXPECT_NEAR(dotOut[0], 23.0f, 1e-4f);
		EXPECT_NEAR(dotOut[N - 1], 23.0f, 1e-4f);

		// Deliberately unaligned offset (+1 float) must not crash
		auto vUnalignedR = Batch::SoA::MakeView(rx.data() + 1, ry.data() + 1);
		auto vUnalignedA = Batch::SoA::MakeView(ax.data() + 1, ay.data() + 1);
		Batch::SoA::Mul(vUnalignedR, vUnalignedA, 2.5f, N - 1);
		EXPECT_NEAR(rx[1], 5.0f, 1e-4f);
		EXPECT_NEAR(ry[N - 1], 7.5f, 1e-4f);
	}

} // namespace NuMath::Tests
