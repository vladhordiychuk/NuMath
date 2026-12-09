// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#include <NuMath/NuMath.hpp>

#include <gtest/gtest.h>

#include <cmath>
#include <cstdint>

namespace NuMath::Tests
{
	TEST(ColorTest, ConstructorsAndAccessors)
	{
		Color def;
		EXPECT_FLOAT_EQ(def.R(), 0.0f);
		EXPECT_FLOAT_EQ(def.G(), 0.0f);
		EXPECT_FLOAT_EQ(def.B(), 0.0f);
		EXPECT_FLOAT_EQ(def.A(), 0.0f);

		Color c(0.25f, 0.5f, 0.75f, 0.8f);
		EXPECT_NEAR(c.R(), 0.25f, 1e-5f);
		EXPECT_NEAR(c.G(), 0.5f, 1e-5f);
		EXPECT_NEAR(c.B(), 0.75f, 1e-5f);
		EXPECT_NEAR(c.A(), 0.8f, 1e-5f);

		c.SetR(0.1f);
		c.SetG(0.2f);
		c.SetB(0.3f);
		c.SetA(0.4f);
		EXPECT_NEAR(c.R(), 0.1f, 1e-5f);
		EXPECT_NEAR(c.G(), 0.2f, 1e-5f);
		EXPECT_NEAR(c.B(), 0.3f, 1e-5f);
		EXPECT_NEAR(c.A(), 0.4f, 1e-5f);
	}

	TEST(ColorTest, FromBytesAndSRGBLinearConversion)
	{
		Color black = Color::FromBytes(0, 0, 0, 255);
		EXPECT_NEAR(black.R(), 0.0f, 1e-5f);
		EXPECT_NEAR(black.G(), 0.0f, 1e-5f);
		EXPECT_NEAR(black.B(), 0.0f, 1e-5f);
		EXPECT_NEAR(black.A(), 1.0f, 1e-5f);

		Color white = Color::FromBytes(255, 255, 255, 255);
		EXPECT_NEAR(white.R(), 1.0f, 1e-4f);
		EXPECT_NEAR(white.G(), 1.0f, 1e-4f);
		EXPECT_NEAR(white.B(), 1.0f, 1e-4f);
		EXPECT_NEAR(white.A(), 1.0f, 1e-4f);

		// Mid-gray in sRGB (~0.5) must map to a lower linear value (~0.214)
		Color mid = Color::FromBytes(128, 128, 128, 255);
		EXPECT_GT(mid.R(), 0.18f);
		EXPECT_LT(mid.R(), 0.25f);
		EXPECT_NEAR(mid.R(), mid.G(), 1e-5f);
		EXPECT_NEAR(mid.G(), mid.B(), 1e-5f);

		Color srgb = Color::FromSRGB(0.5f, 0.5f, 0.5f, 1.0f);
		EXPECT_GT(srgb.R(), 0.18f);
		EXPECT_LT(srgb.R(), 0.25f);
	}

	TEST(ColorTest, RGBA32RoundTrip)
	{
		// 0xAABBGGRR
		const uint32_t packed = 0xFF4080FFu; // R=255, G=128, B=64, A=255
		Color c = Color::FromRGBA32(packed);
		uint32_t out = c.ToRGBA32();

		int rIn = static_cast<int>(packed & 0xFF);
		int gIn = static_cast<int>((packed >> 8) & 0xFF);
		int bIn = static_cast<int>((packed >> 16) & 0xFF);
		int aIn = static_cast<int>((packed >> 24) & 0xFF);

		int rOut = static_cast<int>(out & 0xFF);
		int gOut = static_cast<int>((out >> 8) & 0xFF);
		int bOut = static_cast<int>((out >> 16) & 0xFF);
		int aOut = static_cast<int>((out >> 24) & 0xFF);

		EXPECT_NEAR(rOut, rIn, 2);
		EXPECT_NEAR(gOut, gIn, 2);
		EXPECT_NEAR(bOut, bIn, 2);
		EXPECT_NEAR(aOut, aIn, 1);
	}

	TEST(ColorTest, ArithmeticAndOperations)
	{
		Color a(0.2f, 0.4f, 0.6f, 1.0f);
		Color b(0.5f, 0.5f, 0.5f, 0.5f);

		Color sum = a + b;
		EXPECT_NEAR(sum.R(), 0.7f, 1e-5f);
		EXPECT_NEAR(sum.G(), 0.9f, 1e-5f);
		EXPECT_NEAR(sum.B(), 1.1f, 1e-5f);

		Color sat = sum.Saturate();
		EXPECT_NEAR(sat.B(), 1.0f, 1e-5f);

		Color mul = a * b;
		EXPECT_NEAR(mul.R(), 0.1f, 1e-5f);
		EXPECT_NEAR(mul.G(), 0.2f, 1e-5f);
		EXPECT_NEAR(mul.B(), 0.3f, 1e-5f);

		Color scaled = 2.0f * a;
		EXPECT_NEAR(scaled.R(), 0.4f, 1e-5f);

		Color lerped = Color::Lerp(Colors::Linear::Black, Colors::Linear::White, 0.5f);
		EXPECT_NEAR(lerped.R(), 0.5f, 1e-5f);
		EXPECT_NEAR(lerped.G(), 0.5f, 1e-5f);
		EXPECT_NEAR(lerped.B(), 0.5f, 1e-5f);
		EXPECT_NEAR(lerped.A(), 1.0f, 1e-5f);

		Color inv = Colors::Linear::Red.Invert();
		EXPECT_NEAR(inv.R(), 0.0f, 1e-5f);
		EXPECT_NEAR(inv.G(), 1.0f, 1e-5f);
		EXPECT_NEAR(inv.B(), 1.0f, 1e-5f);
		EXPECT_NEAR(inv.A(), 1.0f, 1e-5f);

		Color premul = Color(0.8f, 0.4f, 0.2f, 0.5f).PremultiplyAlpha();
		EXPECT_NEAR(premul.R(), 0.4f, 1e-5f);
		EXPECT_NEAR(premul.G(), 0.2f, 1e-5f);
		EXPECT_NEAR(premul.B(), 0.1f, 1e-5f);
		EXPECT_NEAR(premul.A(), 0.5f, 1e-5f);

		Color gray = Colors::Linear::White.ToGrayscale();
		EXPECT_NEAR(gray.R(), 1.0f, 1e-4f);
		EXPECT_NEAR(gray.G(), 1.0f, 1e-4f);
		EXPECT_NEAR(gray.B(), 1.0f, 1e-4f);
	}

} // namespace NuMath::Tests
