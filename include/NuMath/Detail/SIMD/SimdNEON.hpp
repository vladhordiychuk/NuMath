// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#pragma once

#include <NuMath/Core/Common.hpp>
#include <NuMath/Core/StorageTypes.hpp>
#include <NuMath/Core/Constants.hpp>
#include <NuMath/Core/Math/Math.hpp>

#include <arm_neon.h>

namespace NuMath::Detail
{
	struct NEON_Traits
	{
		// =============================================
		// Common types
		// =============================================

		/**
		 * @brief 4-component vector type with 16-byte alignment.
		 *
		 * Represents a SIMD-friendly vector with four float components (x, y, z, w).
		 * The structure is aligned to 16 bytes for optimal SIMD operations.
		 */
		using NuVec4 = float32x4_t;

		using Register = NuVec4;

		static constexpr int Width = 4;

		/**
		 * @brief NEON-aligned 3D transform storage (position, rotation, scale).
		 */
		struct alignas(16) NuTransform
		{
			NuVec4 position;
			NuVec4 rotation;
			NuVec4 scale;
		};

		/**
		 * @brief 4x4 matrix type with 16-byte alignment.
		 *
		 * Represents a column-major 4x4 matrix stored in a 4D array.
		 * The structure is aligned to 16 bytes for optimal SIMD operations.
		 */
		struct alignas(16) NuMat4
		{
			NuVec4 cols[4];
		};

		/**
		 * @brief 3x3 matrix type with 16-byte alignment.
		 *
		 * Represents a column-major 3x3 matrix stored in a 4D array.
		 * The structure is aligned to 16 bytes for optimal SIMD operations.
		 */
		struct alignas(16) NuMat3
		{
			NuVec4 cols[3];
		};

		/**
		 * @brief 2x2 matrix type with 16-byte alignment.
		 *
		 * Represents a column-major 2x2 matrix stored in a 4D array.
		 * The structure is aligned to 16 bytes for optimal SIMD operations.
		 */
		struct alignas(16) NuMat2
		{
			NuVec4 cols[2];
		};

		// =============================================
		// Vectors
		// =============================================

		// \copydoc NuMath::VectorAPI::Load
		[[nodiscard]] static NU_FORCEINLINE NuVec4 Load(const Vec2Storage& vec) noexcept
		{
			float32x2_t v2 = vld1_f32(&vec.x);
			return vcombine_f32(v2, vdup_n_f32(0.0f));
		}

		[[nodiscard]] static NU_FORCEINLINE NuVec4 Load(const Vec3Storage& vec) noexcept
		{
			float32x2_t v2 = vld1_f32(&vec.x);
			float32x2_t v_z0 = vld1_lane_f32(&vec.z, vdup_n_f32(0.0f), 0);
			return vcombine_f32(v2, v_z0);
		}

		[[nodiscard]] static NU_FORCEINLINE NuVec4 Load(const Vec4Storage& vec) noexcept
		{
			return vld1q_f32(&vec.x);
		}

		[[nodiscard]] static NU_FORCEINLINE NuVec4 Load(const float* ptr) noexcept
		{
			return vld1q_f32(ptr);
		}

		// \copydoc NuMath::VectorAPI::Store
		static NU_FORCEINLINE void Store(Vec2Storage& vec, NuVec4 val) noexcept
		{
			vst1_f32(&vec.x, vget_low_f32(val));
		}

		static NU_FORCEINLINE void Store(Vec3Storage& vec, NuVec4 val) noexcept
		{
			vst1_f32(&vec.x, vget_low_f32(val));
			vst1q_lane_f32(&vec.z, val, 2);
		}

		static NU_FORCEINLINE void Store(Vec4Storage& vec, NuVec4 val) noexcept
		{
			vst1q_f32(&vec.x, val);
		}

		static NU_FORCEINLINE void Store(float* ptr, NuVec4 val) noexcept
		{
			vst1q_f32(ptr, val);
		}

		// \copydoc NuMath::VectorAPI::Stream
		static NU_FORCEINLINE void Stream(float* ptr, NuVec4 val) noexcept
		{
			vst1q_f32(ptr, val);
		}

		static NU_FORCEINLINE void SFence() noexcept
		{
		}

		[[nodiscard]] static NU_FORCEINLINE NuVec4 Fmadd(NuVec4 a, NuVec4 b, NuVec4 c) noexcept
		{
			return vfmaq_f32(c, a, b);
		}

		// \copydoc NuMath::VectorAPI::Set
		[[nodiscard]] static NU_FORCEINLINE NuVec4 Set(float x, float y, float z = 0.0f, float w = 0.0f) noexcept
		{
			return float32x4_t{ x, y, z, w };
		}

		// \copydoc NuMath::VectorAPI::SetX
		[[nodiscard]] static NU_FORCEINLINE NuVec4 SetX(NuVec4 v, float x) noexcept
		{
			return vsetq_lane_f32(x, v, 0);
		}

		// \copydoc NuMath::VectorAPI::SetY
		[[nodiscard]] static NU_FORCEINLINE NuVec4 SetY(NuVec4 v, float y) noexcept
		{
			return vsetq_lane_f32(y, v, 1);
		}

		// \copydoc NuMath::VectorAPI::SetZ
		[[nodiscard]] static NU_FORCEINLINE NuVec4 SetZ(NuVec4 v, float z) noexcept
		{
			return vsetq_lane_f32(z, v, 2);
		}

		// \copydoc NuMath::VectorAPI::SetW
		[[nodiscard]] static NU_FORCEINLINE NuVec4 SetW(NuVec4 v, float w) noexcept
		{
			return vsetq_lane_f32(w, v, 3);
		}

		// \copydoc NuMath::VectorAPI::SetAll
		[[nodiscard]] static NU_FORCEINLINE NuVec4 SetAll(float scalar) noexcept
		{
			return vdupq_n_f32(scalar);
		}

		// \copydoc NuMath::VectorAPI::SetZero
		[[nodiscard]] static NU_FORCEINLINE NuVec4 SetZero() noexcept
		{
			return vdupq_n_f32(0.0f);
		}

		// \copydoc NuMath::VectorAPI::GetX
		[[nodiscard]] static NU_FORCEINLINE float GetX(NuVec4 v) noexcept
		{
			return vgetq_lane_f32(v, 0);
		}

		// \copydoc NuMath::VectorAPI::GetY
		[[nodiscard]] static NU_FORCEINLINE float GetY(NuVec4 v) noexcept
		{
			return vgetq_lane_f32(v, 1);
		}

		// \copydoc NuMath::VectorAPI::GetZ
		[[nodiscard]] static NU_FORCEINLINE float GetZ(NuVec4 v) noexcept
		{
			return vgetq_lane_f32(v, 2);
		}

		// \copydoc NuMath::VectorAPI::GetW
		[[nodiscard]] static NU_FORCEINLINE float GetW(NuVec4 v) noexcept
		{
			return vgetq_lane_f32(v, 3);
		}

		// \copydoc NuMath::VectorAPI::Add
		[[nodiscard]] static NU_FORCEINLINE NuVec4 Add(NuVec4 a, NuVec4 b) noexcept
		{
			return vaddq_f32(a, b);
		}

		// \copydoc NuMath::VectorAPI::Sub
		[[nodiscard]] static NU_FORCEINLINE NuVec4 Sub(NuVec4 a, NuVec4 b) noexcept
		{
			return vsubq_f32(a, b);
		}

		// \copydoc NuMath::VectorAPI::Mul
		[[nodiscard]] static NU_FORCEINLINE NuVec4 Mul(NuVec4 a, NuVec4 b) noexcept
		{
			return vmulq_f32(a, b);
		}

		// \copydoc NuMath::VectorAPI::Neg
		[[nodiscard]] static NU_FORCEINLINE NuVec4 Neg(NuVec4 v) noexcept
		{
			return vnegq_f32(v);
		}



		// \copydoc NuMath::VectorAPI::Min
		[[nodiscard]] static NU_FORCEINLINE NuVec4 Min(NuVec4 a, NuVec4 b) noexcept
		{
			return vminq_f32(a, b);
		}

		// \copydoc NuMath::VectorAPI::Max
		[[nodiscard]] static NU_FORCEINLINE NuVec4 Max(NuVec4 a, NuVec4 b) noexcept
		{
			return vmaxq_f32(a, b);
		}

		// \copydoc NuMath::VectorAPI::Abs
		[[nodiscard]] static NU_FORCEINLINE NuVec4 Abs(NuVec4 v) noexcept
		{
			return vabsq_f32(v);
		}

		template <int Components>
		static NU_FORCEINLINE void AssertValidDivision(NuVec4 b) noexcept
		{
#if defined(NU_DEBUG) && !defined(NDEBUG)
			uint32x4_t cmp = vcltq_f32(Abs(b), SetAll(NU_DIVISION_EPSILON<float>));

			if constexpr (Components < 4)
			{
				cmp = vsetq_lane_u32(0, cmp, 3);
			}
			if constexpr (Components < 3)
			{
				cmp = vsetq_lane_u32(0, cmp, 2);
			}
			if constexpr (Components < 2)
			{
				cmp = vsetq_lane_u32(0, cmp, 1);
			}

			uint32_t anyTrue = vmaxvq_u32(cmp);
			NU_MATH_ASSERT(anyTrue == 0, "Vector division by zero or near-zero value!");
#endif
		}

		/// Component-wise 4-lane division (Batch SoA backend interface).
		[[nodiscard]] static NU_FORCEINLINE NuVec4 Div(NuVec4 a, NuVec4 b) noexcept
		{
			return Div4(a, b);
		}

		// \copydoc NuMath::VectorAPI::Div4
		[[nodiscard]] static NU_FORCEINLINE NuVec4 Div4(NuVec4 a, NuVec4 b) noexcept
		{
			AssertValidDivision<4>(b);
			return vdivq_f32(a, b);
		}

		// \copydoc NuMath::VectorAPI::Div3
		[[nodiscard]] static NU_FORCEINLINE NuVec4 Div3(NuVec4 a, NuVec4 b) noexcept
		{
			AssertValidDivision<3>(b);
			return vdivq_f32(a, b);
		}

		// \copydoc NuMath::VectorAPI::Div2
		[[nodiscard]] static NU_FORCEINLINE NuVec4 Div2(NuVec4 a, NuVec4 b) noexcept
		{
			AssertValidDivision<2>(b);
			return vdivq_f32(a, b);
		}

		// \copydoc NuMath::VectorAPI::Equal
		[[nodiscard]] static NU_FORCEINLINE bool Equal(NuVec4 a, NuVec4 b) noexcept
		{
			uint32x4_t cmp = vceqq_f32(a, b);
			return vminvq_u32(cmp) != 0;
		}

		// \copydoc NuMath::VectorAPI::NearEqual
		[[nodiscard]] static NU_FORCEINLINE bool NearEqual(NuVec4 a, NuVec4 b, float epsilon = NU_EPSILON<float>) noexcept
		{
			NuVec4 diff = vsubq_f32(a, b);
			NuVec4 absDiff = vabsq_f32(diff);
			uint32x4_t cmp = vcleq_f32(absDiff, SetAll(epsilon));

			return vminvq_u32(cmp) != 0;
		}

		// \copydoc NuMath::VectorAPI::SqrtScalar
		[[nodiscard]] static NU_FORCEINLINE float SqrtScalar(float value) noexcept
		{

		}

		// \copydoc NuMath::VectorAPI::HorizontalAdd4
		[[nodiscard]] static NU_FORCEINLINE float HorizontalAdd4(NuVec4 v) noexcept
		{
			return vaddvq_f32(v);
		}

		// \copydoc NuMath::VectorAPI::HorizontalAdd3
		[[nodiscard]] static NU_FORCEINLINE float HorizontalAdd3(NuVec3 v) noexcept
		{

		}

		// \copydoc NuMath::VectorAPI::HorizontalAdd2
		[[nodiscard]] static NU_FORCEINLINE float HorizontalAdd2(NuVec2 v) noexcept
		{

		}


	}; // struct NEON_Traits

} // namespace NuMath::Detail
