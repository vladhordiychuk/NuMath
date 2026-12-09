// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#pragma once

#include <NuMath/Core/Common.hpp>
#include <NuMath/Core/StorageTypes.hpp>
#include <NuMath/Core/Constants.hpp>
#include <NuMath/Core/Math/Math.hpp>

#include <immintrin.h>
#include <cassert>

namespace NuMath::Detail
{

#if NU_HAS_AVX
	#define NU_SHUFFLE1(v, i3, i2, i1, i0) _mm_permute_ps((v), _MM_SHUFFLE(i3, i2, i1, i0))
	#define NU_SPLAT_LANE(v, lane)         _mm_permute_ps((v), _MM_SHUFFLE(lane, lane, lane, lane))
#else
	#define NU_SHUFFLE1(v, i3, i2, i1, i0) _mm_shuffle_ps((v), (v), _MM_SHUFFLE(i3, i2, i1, i0))
	#define NU_SPLAT_LANE(v, lane)         _mm_shuffle_ps((v), (v), _MM_SHUFFLE(lane, lane, lane, lane))
#endif

	struct SSE_Traits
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
		using NuVec4 = __m128;

		using Register = NuVec4;

		static constexpr int Width = 4;

		/**
		 * @brief SSE-aligned 3D transform storage (position, rotation, scale).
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
			__m128 data;
		};

		// =============================================
		// Vectors
		// =============================================

		// \copydoc NuMath::VectorAPI::Load
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Load(const Vec2Storage& vec) noexcept
		{
			return _mm_castsi128_ps(_mm_loadu_si64(&vec));
		}

		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Load(const Vec3Storage& vec) noexcept
		{
			__m128 xy = _mm_castsi128_ps(_mm_loadu_si64(&vec.x));
			__m128 z  = _mm_load_ss(&vec.z);

			return _mm_movelh_ps(xy, z);
		}

		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Load(const Vec4Storage& vec) noexcept
		{
			return _mm_load_ps(&vec.x);
		}

		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Load(const float* ptr) noexcept
		{
			return _mm_loadu_ps(ptr);
		}

		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL Load(const Mat4Storage& mat) noexcept
		{
			return NuMat4{
				Load(mat.cols[0]),
				Load(mat.cols[1]),
				Load(mat.cols[2]),
				Load(mat.cols[3])
			};
		}

		[[nodiscard]] static NU_FORCEINLINE NuMat3 NU_VECTORCALL Load(const Mat3Storage& mat) noexcept
		{
			const NuVec4 maskXYZ = _mm_castsi128_ps(_mm_setr_epi32(-1, -1, -1, 0));

			return NuMat3{
				_mm_and_ps(_mm_loadu_ps(&mat.cols[0].x), maskXYZ),
				_mm_and_ps(_mm_loadu_ps(&mat.cols[1].x), maskXYZ),
				Load(mat.cols[2])
			};
		}

		[[nodiscard]] static NU_FORCEINLINE NuMat2 NU_VECTORCALL Load(const Mat2Storage& mat) noexcept
		{
			return NuMat2{ _mm_loadu_ps(reinterpret_cast<const float*>(&mat)) };
		}

		// \copydoc NuMath::VectorAPI::Store
		static NU_FORCEINLINE void NU_VECTORCALL Store(Vec2Storage& vec, NuVec4 val) noexcept
		{
			_mm_storeu_si64(&vec, _mm_castps_si128(val));
		}

		static NU_FORCEINLINE void NU_VECTORCALL Store(Vec3Storage& vec, NuVec4 val) noexcept
		{
			_mm_storeu_si64(&vec.x, _mm_castps_si128(val));
			_mm_store_ss(&vec.z, _mm_movehl_ps(val, val));
		}

		static NU_FORCEINLINE void NU_VECTORCALL Store(Vec4Storage& vec, NuVec4 val) noexcept
		{
			_mm_store_ps(&vec.x, val);
		}

		static NU_FORCEINLINE void NU_VECTORCALL Store(float* ptr, NuVec4 val) noexcept
		{
			_mm_storeu_ps(ptr, val);
		}

		static NU_FORCEINLINE void NU_VECTORCALL Store(Mat4Storage& dst, NuMat4 mat) noexcept
		{
			Store(dst.cols[0], mat.cols[0]);
			Store(dst.cols[1], mat.cols[1]);
			Store(dst.cols[2], mat.cols[2]);
			Store(dst.cols[3], mat.cols[3]);
		}

		static NU_FORCEINLINE void NU_VECTORCALL Store(Mat3Storage& dst, NuMat3 mat) noexcept
		{
			_mm_storeu_ps(&dst.cols[0].x, mat.cols[0]);
			_mm_storeu_ps(&dst.cols[1].x, mat.cols[1]);

			Store(dst.cols[2], mat.cols[2]);
		}

		static NU_FORCEINLINE void NU_VECTORCALL Store(Mat2Storage& dst, NuMat2 mat) noexcept
		{
			_mm_storeu_ps(reinterpret_cast<float*>(&dst), mat.data);
		}

		// \copydoc NuMath::VectorAPI::Stream
		static NU_FORCEINLINE void NU_VECTORCALL Stream(float* ptr, NuVec4 val) noexcept
		{
			_mm_stream_ps(ptr, val);
		}

		static NU_FORCEINLINE void NU_VECTORCALL Stream(Vec4Storage& dst, NuVec4 val) noexcept
		{
			_mm_stream_ps(&dst.x, val);
		}

		static NU_FORCEINLINE void NU_VECTORCALL Stream(Mat4Storage& dst, NuMat4 mat) noexcept
		{
			_mm_stream_ps(&dst.cols[0].x, mat.cols[0]);
			_mm_stream_ps(&dst.cols[1].x, mat.cols[1]);
			_mm_stream_ps(&dst.cols[2].x, mat.cols[2]);
			_mm_stream_ps(&dst.cols[3].x, mat.cols[3]);
		}

		static NU_FORCEINLINE void NU_VECTORCALL SFence() noexcept
		{
			_mm_sfence();
		}

		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Fmadd(NuVec4 a, NuVec4 b, NuVec4 c) noexcept
		{
#if NU_HAS_FMA
			return _mm_fmadd_ps(a, b, c);
#else
			return _mm_add_ps(_mm_mul_ps(a, b), c);
#endif
		}

		// \copydoc NuEngine::Math::VectorAPI::Set
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Set(float x, float y, float z = 0.0f, float w = 0.0f) noexcept
		{
			return _mm_set_ps(w, z, y, x);
		}

		// \copydoc NuEngine::Math::VectorAPI::SetX
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL SetX(NuVec4 v, float x) noexcept
		{
			return _mm_move_ss(v, _mm_set_ss(x));
		}

		// \copydoc NuEngine::Math::VectorAPI::SetY
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL SetY(NuVec4 v, float y) noexcept
		{
#if NU_HAS_SSE41
			return _mm_insert_ps(v, _mm_set_ss(y), 0x10);
#else
			NuVec4 yzw = NU_SHUFFLE1(v, 3, 2, 1, 0);
			yzw = _mm_move_ss(yzw, _mm_set_ss(y));

			return _mm_shuffle_ps(yzw, v, _MM_SHUFFLE(3, 2, 0, 0));
#endif
		}

		// \copydoc NuEngine::Math::VectorAPI::SetZ
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL SetZ(NuVec4 v, float z) noexcept
		{
#if NU_HAS_SSE41
			return _mm_insert_ps(v, _mm_set_ss(z), 0x20);
#else
			NuVec4 xy = NU_SHUFFLE1(v, 1, 1, 1, 0);
			NuVec4 zw = _mm_set_ss(z);
			zw = _mm_shuffle_ps(zw, v, _MM_SHUFFLE(3, 3, 0, 0));

			return _mm_shuffle_ps(xy, zw, _MM_SHUFFLE(2, 0, 1, 0));
#endif
		}

		// \copydoc NuEngine::Math::VectorAPI::SetW
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL SetW(NuVec4 v, float w) noexcept
		{
#if NU_HAS_SSE41
			return _mm_insert_ps(v, _mm_set_ss(w), 0x30);
#else
			NuVec4 w_vec = _mm_set_ss(w);
			w_vec = NU_SPLAT_LANE(w_vec, 0);
			NuVec4 mask = _mm_castsi128_ps(_mm_setr_epi32(0, 0, 0, 0xFFFFFFFF));

			return _mm_or_ps(_mm_andnot_ps(mask, v), _mm_and_ps(mask, w_vec));
#endif
		}

		// \copydoc NuEngine::Math::VectorAPI::SetAll
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL SetAll(float scalar) noexcept
		{
			return _mm_set1_ps(scalar);
		}

		// \copydoc NuEngine::Math::VectorAPI::SetZero
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL SetZero() noexcept
		{
			return _mm_setzero_ps();
		}

		// \copydoc NuEngine::Math::VectorAPI::GetX
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL GetX(NuVec4 v) noexcept
		{
			return _mm_cvtss_f32(v);
		}

		// \copydoc NuEngine::Math::VectorAPI::GetY
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL GetY(NuVec4 v) noexcept
		{
			return _mm_cvtss_f32(NU_SPLAT_LANE(v, 1));
		}

		// \copydoc NuEngine::Math::VectorAPI::GetZ
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL GetZ(NuVec4 v) noexcept
		{
			return _mm_cvtss_f32(NU_SPLAT_LANE(v, 2));
		}

		// \copydoc NuEngine::Math::VectorAPI::GetW
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL GetW(NuVec4 v) noexcept
		{
			return _mm_cvtss_f32(NU_SPLAT_LANE(v, 3));
		}

		// \copydoc NuMath::VectorAPI::Add
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Add(NuVec4 a, NuVec4 b) noexcept
		{
			return _mm_add_ps(a, b);
		}

		// \copydoc NuMath::VectorAPI::Sub
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Sub(NuVec4 a, NuVec4 b) noexcept
		{
			return _mm_sub_ps(a, b);
		}

		// \copydoc NuMath::VectorAPI::Mul
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Mul(NuVec4 a, NuVec4 b) noexcept
		{
			return _mm_mul_ps(a, b);
		}

		// \copydoc NuMath::VectorAPI::Neg
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Neg(NuVec4 v) noexcept
		{
			return _mm_xor_ps(v, _mm_set1_ps(-0.0f));
		}

		// \copydoc NuMath::VectorAPI::Min
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Min(NuVec4 a, NuVec4 b) noexcept
		{
			return _mm_min_ps(a, b);
		}

		// \copydoc NuMath::VectorAPI::Max
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Max(NuVec4 a, NuVec4 b) noexcept
		{
			return _mm_max_ps(a, b);
		}

		// \copydoc NuMath::VectorAPI::Abs
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Abs(NuVec4 v) noexcept
		{
			const NuVec4 mask = _mm_castsi128_ps(_mm_set1_epi32(0x7FFFFFFF));

			return _mm_and_ps(v, mask);
		}

		template<int Components>
		static NU_FORCEINLINE void NU_VECTORCALL AssertValidDivision(NuVec4 b) noexcept
		{
#if defined(NU_DEBUG) && !defined(NDEBUG)
			const NuVec4 comparison = _mm_cmple_ps(Abs(b), SetAll(NU_DIVISION_EPSILON<float>));
			constexpr int mask = (1 << Components) - 1;

			NU_MATH_ASSERT((_mm_movemask_ps(comparison) & mask) == 0, "Vector division by zero or near-zero value!");
#endif
		}

		// \copydoc NuMath::VectorAPI::Div
		/// Component-wise 4-lane division (Batch SoA backend interface).
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Div(NuVec4 a, NuVec4 b) noexcept
		{
			return Div4(a, b);
		}

		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Div4(NuVec4 a, NuVec4 b) noexcept
		{
			AssertValidDivision<4>(b);
			return _mm_div_ps(a, b);
		}

		// \copydoc NuMath::VectorAPI::Div
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Div3(NuVec4 a, NuVec4 b) noexcept
		{
			AssertValidDivision<3>(b);
			return _mm_div_ps(a, b);
		}

		// \copydoc NuMath::VectorAPI::Div
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Div2(NuVec4 a, NuVec4 b) noexcept
		{
			AssertValidDivision<2>(b);
			return _mm_div_ps(a, b);
		}

		// \copydoc NuMath::VectorAPI::Equal
		[[nodiscard]] static NU_FORCEINLINE bool NU_VECTORCALL Equal(NuVec4 a, NuVec4 b)noexcept
		{
			return _mm_movemask_ps(_mm_cmpeq_ps(a, b)) == 0xF;
		}

		// \copydoc NuMath::VectorAPI::NearEqual
		[[nodiscard]] static NU_FORCEINLINE bool NU_VECTORCALL NearEqual(NuVec4 a, NuVec4 b, float epsilon = NU_EPSILON<float>) noexcept
		{
			NuVec4 diff = _mm_sub_ps(a, b);
			NuVec4 absDiff = Abs(diff);
			NuVec4 cmp = _mm_cmple_ps(absDiff, _mm_set1_ps(epsilon));

			return _mm_movemask_ps(cmp) == 0xF;
		}

		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL SqrtScalar(float value) noexcept
		{
			return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(value)));
		}

		// \copydoc NuMath::VectorAPI::HorizontalAdd4
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL HorizontalAdd4(NuVec4 v) noexcept
		{
			NuVec4 shuf = _mm_movehdup_ps(v);
			NuVec4 sums = _mm_add_ps(v, shuf);

			shuf = _mm_movehl_ps(shuf, sums);
			sums = _mm_add_ss(sums, shuf);

			return _mm_cvtss_f32(sums);
		}

		// \copydoc NuMath::VectorAPI::HorizontalAdd3
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL HorizontalAdd3(NuVec4 v) noexcept
		{
			NuVec4 shuf = _mm_movehdup_ps(v);
			NuVec4 sums = _mm_add_ps(v, shuf);

			return _mm_cvtss_f32(_mm_add_ss(sums, NU_SPLAT_LANE(sums, 2)));
		}

		// \copydoc NuMath::VectorAPI::HorizontalAdd2
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL HorizontalAdd2(NuVec4 v) noexcept
		{
			NuVec4 shuf = NU_SPLAT_LANE(v, 1);
			NuVec4 sum = _mm_add_ss(v, shuf);

			return _mm_cvtss_f32(sum);
		}

		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL NewtonRaphsonRefine(NuVec4 approxRsqrt, NuVec4 originalValue) noexcept
		{
			NuVec4 half_y = _mm_mul_ps(_mm_set1_ps(0.5f), approxRsqrt);
			NuVec4 x_y = _mm_mul_ps(originalValue, approxRsqrt);
#if NU_HAS_FMA
			NuVec4 term = _mm_fnmadd_ps(x_y, approxRsqrt, _mm_set1_ps(3.0f));
#else
			NuVec4 term = _mm_sub_ps(_mm_set1_ps(3.0f), _mm_mul_ps(x_y, approxRsqrt));
#endif
			return _mm_mul_ps(half_y, term);
		}

		// \copydoc NuMath::VectorAPI::Normalize2
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Normalize2(NuVec4 v) noexcept
		{
			NuVec4 squared = _mm_mul_ps(v, v);
			NuVec4 shuf = _mm_movehdup_ps(squared);
			NuVec4 sum = _mm_add_ss(squared, shuf);
			NuVec4 dot = NU_SPLAT_LANE(sum, 0);

			NU_MATH_ASSERT(_mm_cvtss_f32(dot) > NU_SMALL_NUMBER<float>, "Cannot normalize vector with near-zero length!");

			NuVec4 rsqrt = _mm_rsqrt_ps(dot);
			NuVec4 preciseRsqrt = NewtonRaphsonRefine(rsqrt, dot);

			return _mm_mul_ps(v, preciseRsqrt);
		}

		// \copydoc NuMath::VectorAPI::FastNormalize2
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL FastNormalize2(NuVec4 v) noexcept
		{
			NuVec4 squared = _mm_mul_ps(v, v);
			NuVec4 shuf = _mm_movehdup_ps(squared);
			NuVec4 sum = _mm_add_ss(squared, shuf);
			NuVec4 dot = NU_SPLAT_LANE(sum, 0);

			return _mm_mul_ps(v, _mm_rsqrt_ps(dot));
		}

		// \copydoc NuMath::VectorAPI::Normalize3
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Normalize3(NuVec4 v) noexcept
		{
			NuVec4 squared = _mm_mul_ps(v, v);
			NuVec4 shuf1 = _mm_movehdup_ps(squared);
			NuVec4 sum1 = _mm_add_ss(squared, shuf1);
			NuVec4 shuf2 = NU_SPLAT_LANE(squared, 2);
			NuVec4 sum2 = _mm_add_ss(sum1, shuf2);
			NuVec4 dot = NU_SPLAT_LANE(sum2, 0);

			NU_MATH_ASSERT(_mm_cvtss_f32(dot) > NU_SMALL_NUMBER<float>, "Cannot normalize vector with near-zero length!");

			NuVec4 rsqrt = _mm_rsqrt_ps(dot);
			NuVec4 preciseRsqrt = NewtonRaphsonRefine(rsqrt, dot);

			return _mm_mul_ps(v, preciseRsqrt);
		}

		// \copydoc NuMath::VectorAPI::FastNormalize3
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL FastNormalize3(NuVec4 v) noexcept
		{
			NuVec4 squared = _mm_mul_ps(v, v);
			NuVec4 shuf1 = _mm_movehdup_ps(squared);
			NuVec4 sum1 = _mm_add_ss(squared, shuf1);
			NuVec4 shuf2 = NU_SPLAT_LANE(squared, 2);
			NuVec4 sum2 = _mm_add_ss(sum1, shuf2);
			NuVec4 dot = NU_SPLAT_LANE(sum2, 0);

			return _mm_mul_ps(v, _mm_rsqrt_ps(dot));
		}

		// \copydoc NuMath::VectorAPI::FastNormalize4
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Normalize4(NuVec4 v) noexcept
		{
			NuVec4 dot = Dot4Vec(v, v);

			NU_MATH_ASSERT(_mm_cvtss_f32(dot) > NU_SMALL_NUMBER<float>, "Cannot normalize vector with near-zero length!");

			NuVec4 rsqrt = _mm_rsqrt_ps(dot);
			NuVec4 preciseRsqrt = NewtonRaphsonRefine(rsqrt, dot);

			return _mm_mul_ps(v, preciseRsqrt);
		}

		// \copydoc NuMath::VectorAPI::Normalize4
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL FastNormalize4(NuVec4 v) noexcept
		{
			NuVec4 dot = Dot4Vec(v, v);

			return _mm_mul_ps(v, _mm_rsqrt_ps(dot));
		}

		// \copydoc NuMath::VectorAPI::Cross
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Cross(NuVec4 a, NuVec4 b) noexcept
		{
			NuVec4 a_yzx = NU_SHUFFLE1(a, 3, 0, 2, 1);
			NuVec4 b_yzx = NU_SHUFFLE1(b, 3, 0, 2, 1);
#if NU_HAS_FMA
			NuVec4 c = _mm_fmsub_ps(a, b_yzx, _mm_mul_ps(a_yzx, b));
#else
			NuVec4 c = _mm_sub_ps(_mm_mul_ps(a, b_yzx), _mm_mul_ps(a_yzx, b));
#endif
			return NU_SHUFFLE1(c, 3, 0, 2, 1);
		}

		// \copydoc NuMath::VectorAPI::Dot2
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL Dot2(NuVec4 a, NuVec4 b) noexcept
		{
			NuVec4 mul = _mm_mul_ps(a, b);
			NuVec4 shuf = _mm_movehdup_ps(mul);
			NuVec4 sum = _mm_add_ss(mul, shuf);

			return _mm_cvtss_f32(sum);
		}

		// \copydoc NuMath::VectorAPI::Dot3
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL Dot3(NuVec4 a, NuVec4 b) noexcept
		{
			NuVec4 mul = _mm_mul_ps(a, b);
			NuVec4 shuf1 = _mm_movehdup_ps(mul);
			NuVec4 sum1 = _mm_add_ss(mul, shuf1);
			NuVec4 shuf2 = NU_SPLAT_LANE(mul, 2);
			NuVec4 sum2 = _mm_add_ss(sum1, shuf2);

			return _mm_cvtss_f32(sum2);
		}

		// \copydoc NuMath::VectorAPI::Dot4
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL Dot4(NuVec4 a, NuVec4 b) noexcept
		{
			NuVec4 mul = _mm_mul_ps(a, b);
			NuVec4 shuf = NU_SHUFFLE1(mul, 2, 3, 0, 1);
			NuVec4 sum = _mm_add_ps(mul, shuf);

			shuf = NU_SHUFFLE1(sum, 1, 0, 3, 2);

			return _mm_cvtss_f32(_mm_add_ss(sum, shuf));
		}

		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Dot4Vec(NuVec4 a, NuVec4 b) noexcept
		{
			NuVec4 mul = _mm_mul_ps(a, b);
			NuVec4 shuf = NU_SHUFFLE1(mul, 2, 3, 0, 1);
			NuVec4 sum = _mm_add_ps(mul, shuf);

			shuf = NU_SHUFFLE1(sum, 1, 0, 3, 2);

			return _mm_add_ps(sum, shuf);
		}

		// \copydoc NuMath::VectorAPI::Length2
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL Length2(NuVec4 v) noexcept
		{
			NuVec4 mul = _mm_mul_ps(v, v);
			NuVec4 shuf = _mm_movehdup_ps(mul);
			NuVec4 sum = _mm_add_ss(mul, shuf);

			return _mm_cvtss_f32(_mm_sqrt_ss(sum));
		}

		// \copydoc NuMath::VectorAPI::Length3
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL Length3(NuVec4 v) noexcept
		{
			NuVec4 mul = _mm_mul_ps(v, v);
			NuVec4 shuf1 = _mm_movehdup_ps(mul);
			NuVec4 sum1 = _mm_add_ss(mul, shuf1);
			NuVec4 shuf2 = NU_SPLAT_LANE(mul, 2);
			NuVec4 sum2 = _mm_add_ss(sum1, shuf2);

			return _mm_cvtss_f32(_mm_sqrt_ss(sum2));
		}

		// \copydoc NuMath::VectorAPI::Length4
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL Length4(NuVec4 v) noexcept
		{
			NuVec4 mul = _mm_mul_ps(v, v);
			NuVec4 shuf = NU_SHUFFLE1(mul, 2, 3, 0, 1);
			NuVec4 sum = _mm_add_ps(mul, shuf);
			shuf = NU_SHUFFLE1(sum, 1, 0, 3, 2);
			NuVec4 sum_ss = _mm_add_ss(sum, shuf);

			return _mm_cvtss_f32(_mm_sqrt_ss(sum_ss));
		}

		// \copydoc NuMath::VectorAPI::Lerp
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Lerp(NuVec4 a, NuVec4 b, float t) noexcept
		{
			NuVec4 t_vec = _mm_set1_ps(t);
#if NU_HAS_FMA
			return _mm_fmadd_ps(_mm_sub_ps(b, a), t_vec, a);
#else
			return _mm_add_ps(a, _mm_mul_ps(_mm_sub_ps(b, a), t_vec));
#endif
		}

		// \copydoc NuMath::VectorAPI::Shuffle
		template <int I0, int I1, int I2, int I3>
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Shuffle(NuVec4 v) noexcept
		{
			static_assert(I0 >= 0 && I0 <= 3, "Shuffle index I0 out of bounds!");
			static_assert(I1 >= 0 && I1 <= 3, "Shuffle index I1 out of bounds!");
			static_assert(I2 >= 0 && I2 <= 3, "Shuffle index I2 out of bounds!");
			static_assert(I3 >= 0 && I3 <= 3, "Shuffle index I3 out of bounds!");

			return NU_SHUFFLE1(v, I3, I2, I1, I0);
		}

		// =============================================
		// Quaternions
		// =============================================

		// \copydoc NuMath::QuaternionAPI::QuatIdentity
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL QuatIdentity() noexcept
		{
			return _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f);
		}

		// \copydoc NuMath::QuaternionAPI::QuatMul
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL QuatMul(NuVec4 a, NuVec4 b) noexcept
		{
			const NuVec4 cWZYX = _mm_setr_ps(1.0f, -1.0f, 1.0f, -1.0f);
			const NuVec4 cZWXY = _mm_setr_ps(1.0f, 1.0f, -1.0f, -1.0f);
			const NuVec4 cYXWZ = _mm_setr_ps(-1.0f, 1.0f, 1.0f, -1.0f);

			NuVec4 aW = NU_SPLAT_LANE(a, 3);
			NuVec4 res = _mm_mul_ps(aW, b);

			NuVec4 aX = NU_SPLAT_LANE(a, 0);
			NuVec4 bWZYX = NU_SHUFFLE1(b, 0, 1, 2, 3);
			NuVec4 qX = _mm_mul_ps(aX, bWZYX);
#if NU_HAS_FMA
			res = _mm_fmadd_ps(qX, cWZYX, res);
#else
			res = _mm_add_ps(res, _mm_mul_ps(qX, cWZYX));
#endif

			NuVec4 aY = NU_SPLAT_LANE(a, 1);
			NuVec4 bZWXY = NU_SHUFFLE1(b, 1, 0, 3, 2);
			NuVec4 qY = _mm_mul_ps(aY, bZWXY);
			NuVec4 termY = _mm_mul_ps(qY, cZWXY);

			NuVec4 aZ = NU_SPLAT_LANE(a, 2);
			NuVec4 bYXWZ = NU_SHUFFLE1(b, 2, 3, 0, 1);
			NuVec4 qZ = _mm_mul_ps(aZ, bYXWZ);
#if NU_HAS_FMA
			termY = _mm_fmadd_ps(qZ, cYXWZ, termY);
#else
			termY = _mm_add_ps(termY, _mm_mul_ps(qZ, cYXWZ));
#endif
			return _mm_add_ps(res, termY);
		}

		// \copydoc NuMath::QuaternionAPI::QuatConjugate
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL QuatConjugate(NuVec4 q) noexcept
		{
			const NuVec4 mask = _mm_castsi128_ps(_mm_setr_epi32(0x80000000, 0x80000000, 0x80000000, 0));

			return _mm_xor_ps(q, mask);
		}

		// \copydoc NuMath::QuaternionAPI::QuatInverse
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL QuatInverse(NuVec4 q) noexcept
		{
			NuVec4 conj = QuatConjugate(q);
			float lensq = Dot4(q, q);;

			if (lensq < NU_SMALL_NUMBER<float>)
			{
				return QuatIdentity();
			}

			return Mul(conj, SetAll(1.0f / lensq));
		}

		// \copydoc NuMath::QuaternionAPI::QuatRotateVector
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL QuatRotateVector(NuVec4 q, NuVec4 v) noexcept
		{
			NuVec4 W = NU_SPLAT_LANE(q, 3);
#if NU_HAS_SSE41
			NuVec4 Q_xyz = _mm_insert_ps(q, q, 0x08);
#else
			const NuVec4 mask = _mm_castsi128_ps(_mm_setr_epi32(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0));
			NuVec4 Q_xyz = _mm_and_ps(q, mask);
#endif
			NuVec4 T = Mul(SetAll(2.0f), Cross(Q_xyz, v));
			NuVec4 WT = Mul(W, T);
			NuVec4 CrossQT = Cross(Q_xyz, T);

			return Add(v, Add(WT, CrossQT));
		}

		// \copydoc NuMath::QuaternionAPI::QuatFromAxisAngle
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL QuatFromAxisAngle(NuVec4 axis, float angleRadians) noexcept
		{
			float halfAngle = angleRadians * 0.5f;
			float sinVal = Sin(halfAngle);
			float cosVal = Cos(halfAngle);

			NuVec4 s = _mm_set1_ps(sinVal);
			NuVec4 q = _mm_mul_ps(axis, s);

			q = SetW(q, cosVal);

			return Normalize4(q);
		}

		// \copydoc NuMath::QuaternionAPI::QuatFromEuler
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL QuatFromEuler(float pitch, float yaw, float roll) noexcept
		{
			float p = pitch * 0.5f;
			float y = yaw * 0.5f;
			float r = roll * 0.5f;

			float cp = Cos(p);
			float sp = Sin(p);
			float cy = Cos(y);
			float sy = Sin(y);
			float cr = Cos(r);
			float sr = Sin(r);

			const float qw = cy * cp * cr + sy * sp * sr;
			const float qx = cy * sp * cr + sy * cp * sr;
			const float qy = sy * cp * cr - cy * sp * sr;
			const float qz = cy * cp * sr - sy * sp * cr;

			NuVec4 q = _mm_setr_ps(qx, qy, qz, qw);

			return Normalize4(q);
		}

		// \copydoc NuMath::QuaternionAPI::Slerp
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Slerp(NuVec4 a, NuVec4 b, float t) noexcept
		{
			NuVec4 vDot = Dot4Vec(a, b);
			NuVec4 signMask = _mm_and_ps(vDot, _mm_set1_ps(-0.0f));
			NuVec4 end = _mm_xor_ps(b, signMask);
			NuVec4 vCosTheta = _mm_xor_ps(vDot, signMask);
			float cosTheta = _mm_cvtss_f32(vCosTheta);

			float scale0, scale1;

			if (cosTheta > NU_SLERP_LINEAR_THRESHOLD<float>)
			{
				scale0 = 1.0f - t;
				scale1 = t;
			}
			else
			{
				float theta = ACos(cosTheta);
				float sinSq = std::max(0.0f, 1.0f - cosTheta * cosTheta);
				NuVec4 vSinSq = _mm_set_ss(sinSq);
				NuVec4 vInvSin = _mm_rsqrt_ss(vSinSq);
#if NU_HAS_FMA
				vInvSin = _mm_mul_ss(_mm_mul_ss(_mm_set_ss(0.5f), vInvSin),
					_mm_fnmadd_ss(vSinSq, _mm_mul_ss(vInvSin, vInvSin), _mm_set_ss(3.0f)));
#else
				vInvSin = _mm_mul_ss(_mm_mul_ss(_mm_set_ss(0.5f), vInvSin),
					_mm_sub_ss(_mm_set_ss(3.0f), _mm_mul_ss(vInvSin, _mm_mul_ss(vInvSin, vSinSq))));
#endif
				float invSinTheta = _mm_cvtss_f32(vInvSin);

				scale0 = Sin((1.0f - t) * theta) * invSinTheta;
				scale1 = Sin(t * theta) * invSinTheta;
			}

			NuVec4 vScale0 = _mm_set1_ps(scale0);
			NuVec4 vScale1 = _mm_set1_ps(scale1);

#if NU_HAS_FMA
			return _mm_fmadd_ps(end, vScale1, _mm_mul_ps(a, vScale0));
#else
			return _mm_add_ps(_mm_mul_ps(a, vScale0), _mm_mul_ps(end, vScale1));
#endif
		}

		// =============================================
		// Transform
		// =============================================

		// \copydoc NuMath::TransformAPI::TransformIdentity
		[[nodiscard]] static NU_FORCEINLINE NuTransform NU_VECTORCALL TransformIdentity() noexcept
		{
			return NuTransform{
				SetZero(),
				QuatIdentity(),
				Set(1.0f, 1.0f, 1.0f, 0.0f)
			};
		}


		// \copydoc NuMath::TransformAPI::TransformCreate
		[[nodiscard]] static NU_FORCEINLINE NuTransform NU_VECTORCALL TransformCreate(NuVec4 position, NuVec4 rotation, NuVec4 scale) noexcept
		{
			return NuTransform{
				position,
				rotation,
				scale
			};
		}

		// \copydoc NuMath::TransformAPI::TransformSetPosition
		static NU_FORCEINLINE void NU_VECTORCALL TransformSetPosition(NuTransform& t, NuVec4 position) noexcept
		{
			t.position = position;
		}

		// \copydoc NuMath::TransformAPI::TransformSetRotation
		static NU_FORCEINLINE void NU_VECTORCALL TransformSetRotation(NuTransform& t, NuVec4 rotation) noexcept
		{
			t.rotation = rotation;
		}

		// \copydoc NuMath::TransformAPI::TransformSetScale
		static NU_FORCEINLINE void NU_VECTORCALL TransformSetScale(NuTransform& t, NuVec4 scale) noexcept
		{
			t.scale = scale;
		}

		// \copydoc NuMath::TransformAPI::TransformGetPosition
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL TransformGetPosition(NuTransform t) noexcept
		{
			return t.position;
		}

		// \copydoc NuMath::TransformAPI::TransformGetRotation
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL TransformGetRotation(NuTransform t) noexcept
		{
			return t.rotation;
		}

		// \copydoc NuMath::TransformAPI::TransformGetScale
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL TransformGetScale(NuTransform t) noexcept
		{
			return t.scale;
		}

		// \copydoc NuMath::TransformAPI::TransformToMatrix
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL TransformToMatrix(NuTransform t) noexcept
		{
			NuMat4 scaleMat = CreateScale4x4(t.scale);
			NuMat4 rotMat = CreateRotation4x4(t.rotation);
			NuMat4 transMat = CreateTranslation(t.position);

			NuMat4 result = Mul(rotMat, scaleMat);
			result = Mul(transMat, result);

			return result;
		}

		// \copydoc NuMath::TransformAPI::TransformToInverseMatrix
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL TransformToInverseMatrix(NuTransform t) noexcept
		{
			NuTransform invTransform = TransformInverse(t);

			return TransformToMatrix(invTransform);
		}

		// \copydoc NuMath::TransformAPI::TransformInverse
		[[nodiscard]] static NU_FORCEINLINE NuTransform NU_VECTORCALL TransformInverse(NuTransform t) noexcept
		{
			NuTransform result;
			result.rotation = QuatInverse(t.rotation);
#if NU_HAS_SSE41
			NuVec4 safeScale = _mm_blend_ps(t.scale, _mm_set1_ps(1.0f), 0x8);
#else
			const NuVec4 mask = _mm_castsi128_ps(_mm_setr_epi32(0, 0, 0, 0xFFFFFFFF));
			NuVec4 safeScale = _mm_or_ps(_mm_andnot_ps(mask, t.scale), _mm_and_ps(mask, _mm_set1_ps(1.0f)));
#endif
			result.scale = _mm_div_ps(Set(1.0f, 1.0f, 1.0f, 0.0f), safeScale);

			NuVec4 rotatedPos = QuatRotateVector(result.rotation, t.position);
			result.position = Neg(Mul(rotatedPos, result.scale));

			return result;

		}

		// \copydoc NuMath::TransformAPI::TransformCombine
		[[nodiscard]] static NU_FORCEINLINE NuTransform NU_VECTORCALL TransformCombine(NuTransform parent, NuTransform child) noexcept
		{
			NuTransform result;

			result.scale = Mul(parent.scale, child.scale);
			result.rotation = QuatMul(parent.rotation, child.rotation);

			NuVec4 scaledChildPos = Mul(parent.scale, child.position);
			NuVec4 rotatedPos = QuatRotateVector(parent.rotation, scaledChildPos);
			result.position = Add(parent.position, rotatedPos);

			return result;
		}

		// \copydoc NuMath::TransformAPI::TransformPoint
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL TransformPoint(NuTransform t, NuVec4 point) noexcept
		{
			NuVec4 scaled = Mul(t.scale, point);
			NuVec4 rotated = QuatRotateVector(t.rotation, scaled);

			return Add(t.position, rotated);
		}

		// \copydoc NuMath::TransformAPI::TransformDirection
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL TransformDirection(NuTransform t, NuVec4 direction) noexcept
		{
			return QuatRotateVector(t.rotation, direction);
		}

		// \copydoc NuMath::TransformAPI::TransformGetForward
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL TransformGetForward(NuTransform t) noexcept
		{
			return QuatRotateVector(t.rotation, Set(0.0f, 0.0f, -1.0f, 0.0f));
		}

		// \copydoc NuMath::TransformAPI::TransformGetUp
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL TransformGetUp(NuTransform t) noexcept
		{
			return QuatRotateVector(t.rotation, Set(0.0f, 1.0f, 0.0f, 0.0f));
		}

		// \copydoc NuMath::TransformAPI::TransformGetRight
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL TransformGetRight(NuTransform t) noexcept
		{
			return QuatRotateVector(t.rotation, Set(1.0f, 0.0f, 0.0f, 0.0f));
		}

		// \copydoc NuMath::TransformAPI::TransformLerp
		[[nodiscard]] static NU_FORCEINLINE NuTransform NU_VECTORCALL TransformLerp(NuTransform a, NuTransform b, float t) noexcept
		{
			NuTransform result;

			result.position = Lerp(a.position, b.position, t);
			result.rotation = Slerp(a.rotation, b.rotation, t);
			result.scale = Lerp(a.scale, b.scale, t);

			return result;
		}

		// \copydoc NuMath::TransformAPI::TransformTranslation
		[[nodiscard]] static NU_FORCEINLINE NuTransform NU_VECTORCALL TransformTranslation(NuVec4 position) noexcept
		{
			return TransformCreate(position, QuatIdentity(), Set(1.0f, 1.0f, 1.0f, 0.0f));
		}

		// \copydoc NuMath::TransformAPI::TransformRotation
		[[nodiscard]] static NU_FORCEINLINE NuTransform NU_VECTORCALL TransformRotation(NuVec4 rotation) noexcept
		{
			return TransformCreate(SetZero(), rotation, Set(1.0f, 1.0f, 1.0f, 0.0f));
		}

		// \copydoc NuMath::TransformAPI::TransformScale
		[[nodiscard]] static NU_FORCEINLINE NuTransform NU_VECTORCALL TransformScale(NuVec4 scale) noexcept
		{
			return TransformCreate(SetZero(), QuatIdentity(), scale);
		}

		// \copydoc NuMath::TransformAPI::TransformEqual
		[[nodiscard]] static NU_FORCEINLINE bool NU_VECTORCALL TransformEqual(NuTransform a, NuTransform b) noexcept
		{
			return Equal(a.position, b.position) &&
				   Equal(a.rotation, b.rotation) &&
				   Equal(a.scale, b.scale);
		}

		// =============================================
		// Matrix4x4
		// =============================================

		// \copydoc NuMath::MatrixAPI::SetIdentityMatrix4x4
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL SetIdentityMatrix4x4() noexcept
		{
			NuMat4 result;

			result.cols[0] = _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f);
			result.cols[1] = _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f);
			result.cols[2] = _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f);
			result.cols[3] = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f);

			return result;
		}

		//\copydoc NuMath::MatrixAPI::Add
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL Add(NuMat4 a, NuMat4 b) noexcept
		{
			NuMat4 result;

			result.cols[0] = Add(a.cols[0], b.cols[0]);
			result.cols[1] = Add(a.cols[1], b.cols[1]);
			result.cols[2] = Add(a.cols[2], b.cols[2]);
			result.cols[3] = Add(a.cols[3], b.cols[3]);

			return result;
		}

		// \copydoc NuMath::MatrixAPI::Sub
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL Sub(NuMat4 a, NuMat4 b) noexcept
		{
			NuMat4 result;

			result.cols[0] = Sub(a.cols[0], b.cols[0]);
			result.cols[1] = Sub(a.cols[1], b.cols[1]);
			result.cols[2] = Sub(a.cols[2], b.cols[2]);
			result.cols[3] = Sub(a.cols[3], b.cols[3]);

			return result;
		}

		// \copydoc NuMath::MatrixAPI::Traspose
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL Transpose(NuMat4 mat) noexcept
		{
			NuMat4 result = mat;

			_MM_TRANSPOSE4_PS(result.cols[0], result.cols[1], result.cols[2], result.cols[3]);

			return result;
		}

		// \copydoc NuMath::MatrixAPI::Mul
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL Mul(NuMat4 a, const NuMat4& b) noexcept
		{
			const NuVec4 a0 = a.cols[0];
			const NuVec4 a1 = a.cols[1];
			const NuVec4 a2 = a.cols[2];
			const NuVec4 a3 = a.cols[3];

			const NuVec4 b0 = b.cols[0];
			const NuVec4 b1 = b.cols[1];
			const NuVec4 b2 = b.cols[2];
			const NuVec4 b3 = b.cols[3];

#define NU_SPLAT(v, i) NU_SPLAT_LANE(v, i)

#if NU_HAS_FMA
			#define NU_MUL_COL(bCol) \
				_mm_fmadd_ps(a3, NU_SPLAT(bCol, 3), \
					_mm_fmadd_ps(a2, NU_SPLAT(bCol, 2), \
						_mm_fmadd_ps(a1, NU_SPLAT(bCol, 1), \
							_mm_mul_ps(a0, NU_SPLAT(bCol, 0)))))
#else
			#define NU_MUL_COL(bCol) \
				_mm_add_ps( \
					_mm_add_ps(_mm_mul_ps(a0, NU_SPLAT(bCol, 0)), _mm_mul_ps(a1, NU_SPLAT(bCol, 1))), \
					_mm_add_ps(_mm_mul_ps(a2, NU_SPLAT(bCol, 2)), _mm_mul_ps(a3, NU_SPLAT(bCol, 3))) \
				)
#endif
			NuVec4 r0 = NU_MUL_COL(b0);
			NuVec4 r1 = NU_MUL_COL(b1);
			NuVec4 r2 = NU_MUL_COL(b2);
			NuVec4 r3 = NU_MUL_COL(b3);

#undef NU_MUL_COL
#undef NU_SPLAT

			return NuMat4{ r0, r1, r2, r3 };
		}

		// \copydoc NuMath::MatrixAPI::Mul
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Mul(NuMat4 mat, NuVec4 v) noexcept
		{
			NuVec4 x = NU_SPLAT_LANE(v, 0);
			NuVec4 y = NU_SPLAT_LANE(v, 1);
			NuVec4 z = NU_SPLAT_LANE(v, 2);
			NuVec4 w = NU_SPLAT_LANE(v, 3);

#if NU_HAS_FMA
			return _mm_add_ps(
				_mm_fmadd_ps(mat.cols[1], y, _mm_mul_ps(mat.cols[0], x)),
				_mm_fmadd_ps(mat.cols[3], w, _mm_mul_ps(mat.cols[2], z))
			);
#else
			NuVec4 r0 = _mm_mul_ps(mat.cols[0], x);
			NuVec4 r1 = _mm_mul_ps(mat.cols[1], y);
			NuVec4 r2 = _mm_mul_ps(mat.cols[2], z);
			NuVec4 r3 = _mm_mul_ps(mat.cols[3], w);

			return _mm_add_ps(_mm_add_ps(r0, r1), _mm_add_ps(r2, r3));
#endif
		}

		// \copydoc NuMath::MatrixAPI::FromColumns
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL FromColumns(NuVec4 c0, NuVec4 c1, NuVec4 c2, NuVec4 c3) noexcept
		{
			NuMat4 result{};

			result.cols[0] = c0;
			result.cols[1] = c1;
			result.cols[2] = c2;
			result.cols[3] = c3;

			return result;
		}

		// \copydoc NuMath::MatrixAPI:FromRows
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL FromRows(NuVec4 r0, NuVec4 r1, NuVec4 r2, NuVec4 r3) noexcept
		{
			NuMat4 result{};

			result.cols[0] = r0;
			result.cols[1] = r1;
			result.cols[2] = r2;
			result.cols[3] = r3;

			result = Transpose(result);

			return result;
		}

		// \copydoc NuMath::MatrixAPI::Determinant
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL Determinant(NuMat4 m) noexcept
		{
			NuVec4 v0 = NU_SHUFFLE1(m.cols[2], 0, 0, 0, 1);
			NuVec4 v1 = NU_SHUFFLE1(m.cols[3], 1, 1, 2, 2);
			NuVec4 v2 = v0;
			NuVec4 v3 = NU_SHUFFLE1(m.cols[3], 2, 3, 3, 3);
			NuVec4 v4 = NU_SHUFFLE1(m.cols[2], 1, 1, 2, 2);
			NuVec4 v5 = v3;

			NuVec4 v0_new = v4;
			NuVec4 v1_new = NU_SHUFFLE1(m.cols[3], 0, 0, 0, 1);
			NuVec4 v2_new = NU_SHUFFLE1(m.cols[2], 2, 3, 3, 3);
			NuVec4 v3_new = v1_new;
			NuVec4 v4_new = v2_new;
			NuVec4 v5_new = v1;

#if NU_HAS_FMA
			NuVec4 p0 = _mm_fmsub_ps(v0, v1, _mm_mul_ps(v0_new, v1_new));
			NuVec4 p1 = _mm_fmsub_ps(v2, v3, _mm_mul_ps(v2_new, v3_new));
			NuVec4 p2 = _mm_fmsub_ps(v4, v5, _mm_mul_ps(v4_new, v5_new));
#else
			NuVec4 p0 = _mm_sub_ps(_mm_mul_ps(v0, v1), _mm_mul_ps(v0_new, v1_new));
			NuVec4 p1 = _mm_sub_ps(_mm_mul_ps(v2, v3), _mm_mul_ps(v2_new, v3_new));
			NuVec4 p2 = _mm_sub_ps(_mm_mul_ps(v4, v5), _mm_mul_ps(v4_new, v5_new));
#endif
			NuVec4 w0 = NU_SHUFFLE1(m.cols[1], 2, 3, 3, 3);
			NuVec4 w1 = NU_SHUFFLE1(m.cols[1], 1, 1, 2, 2);
			NuVec4 w2 = NU_SHUFFLE1(m.cols[1], 0, 0, 0, 1);

			const NuVec4 sign = _mm_setr_ps(1.0f, -1.0f, 1.0f, -1.0f);
			NuVec4 s = _mm_mul_ps(m.cols[0], sign);

#if NU_HAS_FMA
			NuVec4 r = _mm_mul_ps(w0, p0);
			r = _mm_fnmadd_ps(w1, p1, r);
			r = _mm_fmadd_ps(w2, p2, r);
#else
			NuVec4 r = _mm_add_ps(_mm_sub_ps(_mm_mul_ps(w0, p0), _mm_mul_ps(w1, p1)), _mm_mul_ps(w2, p2));
#endif
			return Dot4(s, r);
		}

		// \copydoc NuMath::MatrixAPI::Inverse
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL Inverse(NuMat4 m) noexcept
		{
			NuVec4 swp0a = _mm_shuffle_ps(m.cols[3], m.cols[2], _MM_SHUFFLE(3, 3, 3, 3));
			NuVec4 swp0b = _mm_shuffle_ps(m.cols[3], m.cols[2], _MM_SHUFFLE(2, 2, 2, 2));
			NuVec4 swp00 = _mm_shuffle_ps(m.cols[2], m.cols[1], _MM_SHUFFLE(2, 2, 2, 2));
			NuVec4 swp01 = NU_SHUFFLE1(swp0a, 2, 0, 0, 0);
			NuVec4 swp02 = NU_SHUFFLE1(swp0b, 2, 0, 0, 0);
			NuVec4 swp03 = _mm_shuffle_ps(m.cols[2], m.cols[1], _MM_SHUFFLE(3, 3, 3, 3));

#if NU_HAS_FMA
			NuVec4 fac0 = _mm_fmsub_ps(swp00, swp01, _mm_mul_ps(swp02, swp03));
#else
			NuVec4 fac0 = _mm_sub_ps(_mm_mul_ps(swp00, swp01), _mm_mul_ps(swp02, swp03));
#endif
			swp0b = _mm_shuffle_ps(m.cols[3], m.cols[2], _MM_SHUFFLE(1, 1, 1, 1));
			swp00 = _mm_shuffle_ps(m.cols[2], m.cols[1], _MM_SHUFFLE(1, 1, 1, 1));
			swp02 = NU_SHUFFLE1(swp0b, 2, 0, 0, 0);

#if NU_HAS_FMA
			NuVec4 fac1 = _mm_fmsub_ps(swp00, swp01, _mm_mul_ps(swp02, swp03));
#else
			NuVec4 fac1 = _mm_sub_ps(_mm_mul_ps(swp00, swp01), _mm_mul_ps(swp02, swp03));
#endif
			swp0a = _mm_shuffle_ps(m.cols[3], m.cols[2], _MM_SHUFFLE(2, 2, 2, 2));
			swp01 = NU_SHUFFLE1(swp0a, 2, 0, 0, 0);
			swp03 = _mm_shuffle_ps(m.cols[2], m.cols[1], _MM_SHUFFLE(2, 2, 2, 2));

#if NU_HAS_FMA
			NuVec4 fac2 = _mm_fmsub_ps(swp00, swp01, _mm_mul_ps(swp02, swp03));
#else
			NuVec4 fac2 = _mm_sub_ps(_mm_mul_ps(swp00, swp01), _mm_mul_ps(swp02, swp03));
#endif
			swp0a = _mm_shuffle_ps(m.cols[3], m.cols[2], _MM_SHUFFLE(3, 3, 3, 3));
			swp0b = _mm_shuffle_ps(m.cols[3], m.cols[2], _MM_SHUFFLE(0, 0, 0, 0));
			swp00 = _mm_shuffle_ps(m.cols[2], m.cols[1], _MM_SHUFFLE(0, 0, 0, 0));
			swp01 = NU_SHUFFLE1(swp0a, 2, 0, 0, 0);
			swp02 = NU_SHUFFLE1(swp0b, 2, 0, 0, 0);
			swp03 = _mm_shuffle_ps(m.cols[2], m.cols[1], _MM_SHUFFLE(3, 3, 3, 3));

#if NU_HAS_FMA
			NuVec4 fac3 = _mm_fmsub_ps(swp00, swp01, _mm_mul_ps(swp02, swp03));
#else
			NuVec4 fac3 = _mm_sub_ps(_mm_mul_ps(swp00, swp01), _mm_mul_ps(swp02, swp03));
#endif
			swp0a = _mm_shuffle_ps(m.cols[3], m.cols[2], _MM_SHUFFLE(2, 2, 2, 2));
			swp01 = NU_SHUFFLE1(swp0a, 2, 0, 0, 0);
			swp03 = _mm_shuffle_ps(m.cols[2], m.cols[1], _MM_SHUFFLE(2, 2, 2, 2));

#if NU_HAS_FMA
			NuVec4 fac4 = _mm_fmsub_ps(swp00, swp01, _mm_mul_ps(swp02, swp03));
#else
			NuVec4 fac4 = _mm_sub_ps(_mm_mul_ps(swp00, swp01), _mm_mul_ps(swp02, swp03));
#endif
			swp0a = _mm_shuffle_ps(m.cols[3], m.cols[2], _MM_SHUFFLE(1, 1, 1, 1));
			swp01 = NU_SHUFFLE1(swp0a, 2, 0, 0, 0);
			swp03 = _mm_shuffle_ps(m.cols[2], m.cols[1], _MM_SHUFFLE(1, 1, 1, 1));

#if NU_HAS_FMA
			NuVec4 fac5 = _mm_fmsub_ps(swp00, swp01, _mm_mul_ps(swp02, swp03));
#else
			NuVec4 fac5 = _mm_sub_ps(_mm_mul_ps(swp00, swp01), _mm_mul_ps(swp02, swp03));
#endif
			const NuVec4 signA = _mm_setr_ps(-1.0f,  1.0f, -1.0f,  1.0f);
			const NuVec4 signB = _mm_setr_ps( 1.0f, -1.0f,  1.0f, -1.0f);

			NuVec4 temp0 = _mm_shuffle_ps(m.cols[1], m.cols[0], _MM_SHUFFLE(0, 0, 0, 0));
			NuVec4 vec0  = NU_SHUFFLE1(temp0, 2, 2, 2, 0);

			NuVec4 temp1 = _mm_shuffle_ps(m.cols[1], m.cols[0], _MM_SHUFFLE(1, 1, 1, 1));
			NuVec4 vec1  = NU_SHUFFLE1(temp1, 2, 2, 2, 0);

			NuVec4 temp2 = _mm_shuffle_ps(m.cols[1], m.cols[0], _MM_SHUFFLE(2, 2, 2, 2));
			NuVec4 vec2  = NU_SHUFFLE1(temp2, 2, 2, 2, 0);

			NuVec4 temp3 = _mm_shuffle_ps(m.cols[1], m.cols[0], _MM_SHUFFLE(3, 3, 3, 3));
			NuVec4 vec3  = NU_SHUFFLE1(temp3, 2, 2, 2, 0);

#if NU_HAS_FMA
			NuVec4 inv0 = _mm_mul_ps(signB, _mm_fmadd_ps(vec3, fac2, _mm_fmsub_ps(vec1, fac0, _mm_mul_ps(vec2, fac1))));
			NuVec4 inv1 = _mm_mul_ps(signA, _mm_fmadd_ps(vec3, fac4, _mm_fmsub_ps(vec0, fac0, _mm_mul_ps(vec2, fac3))));
			NuVec4 inv2 = _mm_mul_ps(signB, _mm_fmadd_ps(vec3, fac5, _mm_fmsub_ps(vec0, fac1, _mm_mul_ps(vec1, fac3))));
			NuVec4 inv3 = _mm_mul_ps(signA, _mm_fmadd_ps(vec2, fac5, _mm_fmsub_ps(vec0, fac2, _mm_mul_ps(vec1, fac4))));
#else
			NuVec4 inv0 = _mm_mul_ps(signB, _mm_add_ps(_mm_sub_ps(_mm_mul_ps(vec1, fac0), _mm_mul_ps(vec2, fac1)), _mm_mul_ps(vec3, fac2)));
			NuVec4 inv1 = _mm_mul_ps(signA, _mm_add_ps(_mm_sub_ps(_mm_mul_ps(vec0, fac0), _mm_mul_ps(vec2, fac3)), _mm_mul_ps(vec3, fac4)));
			NuVec4 inv2 = _mm_mul_ps(signB, _mm_add_ps(_mm_sub_ps(_mm_mul_ps(vec0, fac1), _mm_mul_ps(vec1, fac3)), _mm_mul_ps(vec3, fac5)));
			NuVec4 inv3 = _mm_mul_ps(signA, _mm_add_ps(_mm_sub_ps(_mm_mul_ps(vec0, fac2), _mm_mul_ps(vec1, fac4)), _mm_mul_ps(vec2, fac5)));
#endif
			NuVec4 row0 = _mm_shuffle_ps(inv0, inv1, _MM_SHUFFLE(0, 0, 0, 0));
			NuVec4 row1 = _mm_shuffle_ps(inv2, inv3, _MM_SHUFFLE(0, 0, 0, 0));
			NuVec4 row2 = _mm_shuffle_ps(row0, row1, _MM_SHUFFLE(2, 0, 2, 0));

			NuVec4 det0 = Dot4Vec(m.cols[0], row2);

#if !defined(NDEBUG) || defined(NU_ENABLE_ASSERTS)
			float detVal = _mm_cvtss_f32(det0);
			NU_MATH_ASSERT(NuMath::Abs<float>(detVal) > NU_SMALL_NUMBER<float>, "Matrix is non-invertible!");
#endif

#if NU_HAS_FMA
			NuVec4 rcp0 = _mm_rcp_ps(det0);
			rcp0 = _mm_mul_ps(rcp0, _mm_fnmadd_ps(det0, rcp0, _mm_set1_ps(2.0f)));
#else
			NuVec4 rcp0 = _mm_div_ps(_mm_set1_ps(1.0f), det0);
#endif
			return NuMat4{
				_mm_mul_ps(inv0, rcp0),
				_mm_mul_ps(inv1, rcp0),
				_mm_mul_ps(inv2, rcp0),
				_mm_mul_ps(inv3, rcp0)
			};
		}

		// \copydoc NuMath::MatrixAPI::CreateRotation4x4
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL CreateRotation4x4(NuVec4 quat) noexcept
		{
			float x = GetX(quat);
			float y = GetY(quat);
			float z = GetZ(quat);
			float w = GetW(quat);

			float xx = x * x;
			float yy = y * y;
			float zz = z * z;
			float xy = x * y;
			float xz = x * z;
			float yz = y * z;
			float wx = w * x;
			float wy = w * y;
			float wz = w * z;

			return NuMat4{
				_mm_setr_ps(1.0f - 2.0f * (yy + zz), 2.0f * (xy + wz), 2.0f * (xz - wy), 0.0f),
				_mm_setr_ps(2.0f * (xy - wz), 1.0f - 2.0f * (xx + zz), 2.0f * (yz + wx), 0.0f),
				_mm_setr_ps(2.0f * (xz + wy), 2.0f * (yz - wx), 1.0f - 2.0f * (xx + yy), 0.0f),
				_mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f)
			};
		}

		// \copydoc NuMath::MatrixAPI::CreateTranslation
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL CreateTranslation(NuVec4 v) noexcept
		{
			NuMat4 result = SetIdentityMatrix4x4();

#if NU_HAS_SSE41
			result.cols[3] = _mm_blend_ps(v, _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f), 0x08);
#else
			NuVec4 mask = _mm_castsi128_ps(_mm_set_epi32(0xFFFFFFFF, 0, 0, 0));
			NuVec4 w_one = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
			result.cols[3] = _mm_or_ps(_mm_andnot_ps(mask, v), _mm_and_ps(mask, w_one));
#endif
			return result;
		}

		// \copydoc NuMath::MatrixAPI::CreateScale4x4
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL CreateScale4x4(NuVec4 scale) noexcept
		{
			NuMat4 result = SetIdentityMatrix4x4();

			result.cols[0] = _mm_setr_ps(GetX(scale), 0.0f, 0.0f, 0.0f);
			result.cols[1] = _mm_setr_ps(0.0f, GetY(scale), 0.0f, 0.0f);
			result.cols[2] = _mm_setr_ps(0.0f, 0.0f, GetZ(scale), 0.0f);

			return result;
		}

		// \copydoc NuMath::MatrixAPI::CreateLookAt
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL CreateLookAt(NuVec4 eye, NuVec4 target, NuVec4 up) noexcept
		{
			NuVec4 forward = Normalize3(Sub(eye, target));
			NuVec4 right = Normalize3(Cross(up, forward));
			NuVec4 trueUp = Cross(forward, right);

			NuMat4 m = SetIdentityMatrix4x4();

			m.cols[0] = _mm_setr_ps(GetX(right), GetX(trueUp), GetX(forward), 0.0f);
			m.cols[1] = _mm_setr_ps(GetY(right), GetY(trueUp), GetY(forward), 0.0f);
			m.cols[2] = _mm_setr_ps(GetZ(right), GetZ(trueUp), GetZ(forward), 0.0f);
			m.cols[3] = _mm_setr_ps(-Dot3(right, eye), -Dot3(trueUp, eye), -Dot3(forward, eye), 1.0f);

			return m;
		}

		// \copydoc NuMath::MatrixAPI::CreatePerspective
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL CreatePerspective(float fovY, float aspect, float nearZ, float farZ) noexcept
		{
			float f = 1.0f / std::tan(fovY * 0.5f);
			float nf = 1.0f / (nearZ - farZ);

			return NuMat4{
				_mm_setr_ps(f / aspect, 0.0f, 0.0f, 0.0f),
				_mm_setr_ps(0.0f, f, 0.0f, 0.0f),
				_mm_setr_ps(0.0f, 0.0f, (farZ + nearZ) * nf, -1.0f),
				_mm_setr_ps(0.0f, 0.0f, (2.0f * farZ * nearZ) * nf, 0.0f)
			};
		}

		// \copydoc NuMath::MatrixAPI::CreatePerspectiveDX_RH
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL CreatePerspectiveDX_RH(float /*fovY*/, float /*aspect*/, float /*bottom*/, float /*top*/, float /*nearZ*/, float /*farZ*/) noexcept
		{
			return SetIdentityMatrix4x4();
		}

		// \copydoc NuMath::MatrixAPI::CreateOrthographic
		[[nodiscard]] static NU_FORCEINLINE NuMat4 NU_VECTORCALL CreateOrthographic(float left, float right, float bottom, float top, float nearZ, float farZ) noexcept
		{
			NuMat4 result = {};

			float rl = 1.0f / (right - left);
			float tb = 1.0f / (top - bottom);
			float fn = 1.0f / (farZ - nearZ);

			return NuMat4{
				_mm_setr_ps(2.0f * rl, 0.0f, 0.0f, 0.0f),
				_mm_setr_ps(0.0f, 2.0f * tb, 0.0f, 0.0f),
				_mm_setr_ps(0.0f, 0.0f, -2.0f * fn, 0.0f),
				_mm_setr_ps(-(right + left) * rl, -(top + bottom) * tb, -(farZ + nearZ) * fn, 1.0f)
			};
		}

		// \copydoc NuMath::MatrixAPI::Decompose
		static NU_FORCEINLINE void NU_VECTORCALL Decompose(NuMat4 m, NuVec4& translation, NuVec4& rotation, NuVec4& scale) noexcept
		{
			translation = m.cols[3];

			NuVec4 c0 = m.cols[0];
			NuVec4 c1 = m.cols[1];
			NuVec4 c2 = m.cols[2];

			float sx = std::sqrt(std::max(0.0f, Dot3(c0, c0)));
			float sy = std::sqrt(std::max(0.0f, Dot3(c1, c1)));
			float sz = std::sqrt(std::max(0.0f, Dot3(c2, c2)));

			NuVec4 c0xc1 = Cross(c0, c1);
			if (Dot3(c0xc1, c2) < 0.0f)
			{
				sx = -sx;
			}

			scale = _mm_setr_ps(sx, sy, sz, 0.0f);

			if (std::abs(sx) > NU_SMALL_NUMBER<float>)
			{
				c0 = _mm_mul_ps(c0, _mm_set1_ps(1.0f / sx));
			}
			if (std::abs(sy) > NU_SMALL_NUMBER<float>)
			{
				c1 = _mm_mul_ps(c1, _mm_set1_ps(1.0f / sy));
			}
			if (std::abs(sz) > NU_SMALL_NUMBER<float>)
			{
				c2 = _mm_mul_ps(c2, _mm_set1_ps(1.0f / sz));
			}

			float r00 = GetX(c0), r10 = GetY(c0), r20 = GetZ(c0);
			float r01 = GetX(c1), r11 = GetY(c1), r21 = GetZ(c1);
			float r02 = GetX(c2), r12 = GetY(c2), r22 = GetZ(c2);

			float trace = r00 + r11 + r22;
			float qx, qy, qz, qw;

			if (trace > 0.0f)
			{
				float s = std::sqrt(trace + 1.0f) * 2.0f;
				qw = 0.25f * s;
				qx = (r21 - r12) / s;
				qy = (r02 - r20) / s;
				qz = (r10 - r01) / s;
			}
			else if (r00 > r11 && r00 > r22)
			{
				float s = std::sqrt(1.0f + r00 - r11 - r22) * 2.0f;
				qx = 0.25f * s;
				qy = (r01 + r10) / s;
				qz = (r02 + r20) / s;
				qw = (r21 - r12) / s;
			}
			else if (r11 > r22)
			{
				float s = std::sqrt(1.0f + r11 - r00 - r22) * 2.0f;
				qx = (r01 + r10) / s;
				qy = 0.25f * s;
				qz = (r12 + r21) / s;
				qw = (r02 - r20) / s;
			}
			else
			{
				float s = std::sqrt(1.0f + r22 - r00 - r11) * 2.0f;
				qx = (r02 + r20) / s;
				qy = (r12 + r21) / s;
				qz = 0.25f * s;
				qw = (r10 - r01) / s;
			}

			rotation = _mm_setr_ps(qx, qy, qz, qw);
		}

		// \copydoc NuMath::MatrixAPI::Equal
		[[nodiscard]] static NU_FORCEINLINE bool NU_VECTORCALL Equal(NuMat4 a, NuMat4 b) noexcept
		{
			return Equal(a.cols[0], b.cols[0]) &&
				   Equal(a.cols[1], b.cols[1]) &&
				   Equal(a.cols[2], b.cols[2]) &&
				   Equal(a.cols[3], b.cols[3]);
		}

		// \copydoc NuMath::MatrixAPI::NearEqual
		[[nodiscard]] static NU_FORCEINLINE bool NU_VECTORCALL NearEqual(NuMat4 a, NuMat4 b, float epsilon = NU_EPSILON<float>) noexcept
		{
			return NearEqual(a.cols[0], b.cols[0], epsilon) &&
				   NearEqual(a.cols[1], b.cols[1], epsilon) &&
				   NearEqual(a.cols[2], b.cols[2], epsilon) &&
				   NearEqual(a.cols[3], b.cols[3], epsilon);
		}

		// \copydoc NuMath::MatrixAPI::GetColumn
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL GetColumn(NuMat4 m, int index) noexcept
		{
			NU_MATH_ASSERT(index >= 0 && index < 4, "Index out of bounds");

			return m.cols[index];
		}

		// \copydoc NuMath::MatrixAPI::GetRow
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL GetRow(NuMat4 m, int index) noexcept
		{
			NU_MATH_ASSERT(index >= 0 && index < 4, "Index out of bounds");

			return _mm_setr_ps(Access(m, index, 0), Access(m, index, 1), Access(m, index, 2), Access(m, index, 3));
		}

		// \copydoc NuMath::MatrixAPI::SetColumn
		static NU_FORCEINLINE void NU_VECTORCALL SetColumn(NuMat4& m, int col, NuVec4 v) noexcept
		{
			NU_MATH_ASSERT(col >= 0 && col < 4, "Column index out of bounds");

			m.cols[col] = v;
		}

		// \copydoc NuMath::MatrixAPI::SetRow
		static NU_FORCEINLINE void NU_VECTORCALL SetRow(NuMat4& m, int row, NuVec4 v) noexcept
		{
			NU_MATH_ASSERT(row >= 0 && row < 4, "Row index out of bounds");

			float* c0 = reinterpret_cast<float*>(&m.cols[0]);
			float* c1 = reinterpret_cast<float*>(&m.cols[1]);
			float* c2 = reinterpret_cast<float*>(&m.cols[2]);
			float* c3 = reinterpret_cast<float*>(&m.cols[3]);

			alignas(16) float val[4];
			_mm_store_ps(val, v);

			c0[row] = val[0];
			c1[row] = val[1];
			c2[row] = val[2];
			c3[row] = val[3];
		}

		// \copydoc NuMath::MatrixAPI::Access
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL Access(const NuMat4& m, int row, int col) noexcept
		{
			NU_MATH_ASSERT(row >= 0 && row < 4 && col >= 0 && col < 4, "Index out of bounds");

			const NuVec4& column = m.cols[col];

			switch (row)
			{
				case 0:
					return GetX(column);
				case 1:
					return GetY(column);
				case 2:
					return GetZ(column);
				case 3:
					return GetW(column);
				default:
					return 0.0f;
			}
		}

		// \copydoc NuMath::MatrixAPI::Access
		[[nodiscard]] static NU_FORCEINLINE float& NU_VECTORCALL Access(NuMat4& m, int row, int col) noexcept
		{
			NU_MATH_ASSERT(row >= 0 && row < 4 && col >= 0 && col < 4, "Index out of bounds");

			float* data = reinterpret_cast<float*>(&m.cols[col]);

			return data[row];
		}

		// \copydoc NuMath::MatrixAPI::Data
		[[nodiscard]] static NU_FORCEINLINE const float* NU_VECTORCALL Data(const NuMat4& m) noexcept
		{
			return reinterpret_cast<const float*>(&m.cols[0]);
		}

		//copydoc NuMath::MatrixAPI::IsIdentity
		[[nodiscard]] static NU_FORCEINLINE bool NU_VECTORCALL IsIdentity(NuMat4 m, float epsilon = NU_EPSILON<float>) noexcept
		{
			NuMat4 identity = SetIdentityMatrix4x4();
			NuVec4 vEps = _mm_set1_ps(epsilon);

			for (int i = 0; i < 4; ++i)
			{
				NuVec4 diff = _mm_sub_ps(m.cols[i], identity.cols[i]);
				NuVec4 absDiff = Abs(diff);

				NuVec4 cmp = _mm_cmpgt_ps(absDiff, vEps);

				if (_mm_movemask_ps(cmp) != 0)
				{
					return false;
				}
			}

			return true;
		}

		// =============================================
		// Matrix3x3
		// =============================================

		// \copydoc NuMath::MatrixAPI::SetIdentityMatrix3x3
		[[nodiscard]] static NU_FORCEINLINE NuMat3 NU_VECTORCALL SetIdentityMatrix3x3() noexcept
		{
			NuMat3 result{};

			result.cols[0] = _mm_setr_ps(1, 0, 0, 0);
			result.cols[1] = _mm_setr_ps(0, 1, 0, 0);
			result.cols[2] = _mm_setr_ps(0, 0, 1, 0);

			return result;
		}

		// \copydoc NuMath::MatrixAPI::Add
		[[nodiscard]] static NU_FORCEINLINE NuMat3 NU_VECTORCALL Add(NuMat3 a, NuMat3 b) noexcept
		{
			NuMat3 result{};

			result.cols[0] = _mm_add_ps(a.cols[0], b.cols[0]);
			result.cols[1] = _mm_add_ps(a.cols[1], b.cols[1]);
			result.cols[2] = _mm_add_ps(a.cols[2], b.cols[2]);

			return result;
		}

		// \copydoc NuMath::MatrixAPI::Sub
		[[nodiscard]] static NU_FORCEINLINE NuMat3 NU_VECTORCALL Sub(NuMat3 a, NuMat3 b) noexcept
		{
			NuMat3 result{};

			result.cols[0] = _mm_sub_ps(a.cols[0], b.cols[0]);
			result.cols[1] = _mm_sub_ps(a.cols[1], b.cols[1]);
			result.cols[2] = _mm_sub_ps(a.cols[2], b.cols[2]);

			return result;
		}

		// \copydoc NuMath::MatrixAPI::Mul
		[[nodiscard]] static NU_FORCEINLINE NuMat3 NU_VECTORCALL Mul(NuMat3 a, NuMat3 b) noexcept
		{
			NuMat3 result{};

			auto compute_col = [&](NuVec4 b_col) -> NuVec4
			{
				const NuVec4 x = NU_SPLAT_LANE(b_col, 0);
				const NuVec4 y = NU_SPLAT_LANE(b_col, 1);
				const NuVec4 z = NU_SPLAT_LANE(b_col, 2);

				NuVec4 result = _mm_mul_ps(a.cols[0], x);

#if NU_HAS_FMA
				result = _mm_fmadd_ps(a.cols[1], y, result);
				result = _mm_fmadd_ps(a.cols[2], z, result);
#else
				result = _mm_add_ps(result, _mm_mul_ps(a.cols[1], y));
				result = _mm_add_ps(result, _mm_mul_ps(a.cols[2], z));
#endif
				return result;
			};

			result.cols[0] = compute_col(b.cols[0]);
			result.cols[1] = compute_col(b.cols[1]);
			result.cols[2] = compute_col(b.cols[2]);

			return result;
		}

		// \copydoc NuMath::MatrixAPI::Mul
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Mul(NuMat3 m, NuVec4 v) noexcept
		{
			const NuVec4 x = NU_SPLAT_LANE(v, 0);
			const NuVec4 y = NU_SPLAT_LANE(v, 1);
			const NuVec4 z = NU_SPLAT_LANE(v, 2);

			NuVec4 result = _mm_mul_ps(m.cols[0], x);

#if NU_HAS_FMA
			result = _mm_fmadd_ps(m.cols[1], y, result);
			result = _mm_fmadd_ps(m.cols[2], z, result);
#else
			result = _mm_add_ps(result, _mm_mul_ps(m.cols[1], y));
			result = _mm_add_ps(result, _mm_mul_ps(m.cols[2], z));
#endif
			return result;
		}

		// \copydoc NuMath::MatrixAPI::Transpose
		[[nodiscard]] static NU_FORCEINLINE NuMat3 NU_VECTORCALL Transpose(NuMat3 mat) noexcept
		{
			NuVec4 c0 = mat.cols[0];
			NuVec4 c1 = mat.cols[1];
			NuVec4 c2 = mat.cols[2];

			NuVec4 dummy = _mm_setzero_ps();

			_MM_TRANSPOSE4_PS(c0, c1, c2, dummy);

			NuMat3 result{};

			result.cols[0] = c0;
			result.cols[1] = c1;
			result.cols[2] = c2;

			return result;
		}

		// \copydoc NuMath::MatrixAPI::FromColumns
		[[nodiscard]] static NU_FORCEINLINE NuMat3 NU_VECTORCALL FromColumns(NuVec4 col0, NuVec4 col1, NuVec4 col2) noexcept
		{
			NuMat3 result{};

			result.cols[0] = col0;
			result.cols[1] = col1;
			result.cols[2] = col2;

			return result;
		}

		// \copydoc NuMath::MatrixAPI::FromRows
		[[nodiscard]] static NU_FORCEINLINE NuMat3 NU_VECTORCALL FromRows(NuVec4 row0, NuVec4 row1, NuVec4 row2) noexcept
		{
			NuMat3 result{};

			result.cols[0] = row0;
			result.cols[1] = row1;
			result.cols[2] = row2;

			result = Transpose(result);

			return result;
		}

		// \copydoc NuMath::MatrixAPI::Determinant
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL Determinant(NuMat3 m) noexcept
		{
			return Dot3(m.cols[0], Cross(m.cols[1], m.cols[2]));
		}

		// \copydoc NuMath::MatrixAPI::Inverse
		[[nodiscard]] static NU_FORCEINLINE NuMat3 NU_VECTORCALL Inverse(NuMat3 m) noexcept
		{
			NuVec4 c0 = m.cols[0];
			NuVec4 c1 = m.cols[1];
			NuVec4 c2 = m.cols[2];

			NuVec4 r0 = Cross(c1, c2);
			NuVec4 r1 = Cross(c2, c0);
			NuVec4 r2 = Cross(c0, c1);

			float det = Dot3(c0, r0);
			NU_MATH_ASSERT(NuMath::Abs<float>(det) > NU_SMALL_NUMBER<float>, "Matrix is non-invertible!");
			NuVec4 invDet = _mm_set1_ps(1.0f / det);

			NuVec4 dummy = _mm_setzero_ps();
			_MM_TRANSPOSE4_PS(r0, r1, r2, dummy);

			NuMat3 result{};

			result.cols[0] = _mm_mul_ps(r0, invDet);
			result.cols[1] = _mm_mul_ps(r1, invDet);
			result.cols[2] = _mm_mul_ps(r2, invDet);

			return result;
		}

		// \copydoc NuMath::MatrixAPI::CreateRotation3x3
		[[nodiscard]] static NU_FORCEINLINE NuMat3 NU_VECTORCALL CreateRotation3x3(NuVec4 quat) noexcept
		{
			float x = GetX(quat), y = GetY(quat), z = GetZ(quat), w = GetW(quat);
			float xx = x * x, yy = y * y, zz = z * z, xy = x * y, xz = x * z, yz = y * z, wx = w * x, wy = w * y, wz = w * z;

			NuMat3 result{};

			result.cols[0] = _mm_setr_ps(1.0f - 2.0f * (yy + zz), 2.0f * (xy + wz), 2.0f * (xz - wy), 0.0f);
			result.cols[1] = _mm_setr_ps(2.0f * (xy - wz), 1.0f - 2.0f * (xx + zz), 2.0f * (yz + wx), 0.0f);
			result.cols[2] = _mm_setr_ps(2.0f * (xz + wy), 2.0f * (yz - wx), 1.0f - 2.0f * (xx + yy), 0.0f);

			return result;
		}

		// \copydoc NuMath::MatrixAPI::CreateScale3x3
		[[nodiscard]] static NU_FORCEINLINE NuMat3 NU_VECTORCALL CreateScale3x3(NuVec4 scale) noexcept
		{
			NuMat3 result{};

			result.cols[0] = _mm_setr_ps(GetX(scale), 0.0f, 0.0f, 0.0f);
			result.cols[1] = _mm_setr_ps(0.0f, GetY(scale), 0.0f, 0.0f);
			result.cols[2] = _mm_setr_ps(0.0f, 0.0f, GetZ(scale), 0.0f);

			return result;
		}

		// \copydoc NuMath::MatrixAPI::Equal
		[[nodiscard]] static NU_FORCEINLINE bool NU_VECTORCALL Equal(NuMat3 a, NuMat3 b) noexcept
		{
			return Equal(a.cols[0], b.cols[0]) &&
				   Equal(a.cols[1], b.cols[1]) &&
				   Equal(a.cols[2], b.cols[2]);
		}

		// \copydoc NuMath::MatrixAPI::NearEqual
		[[nodiscard]] static NU_FORCEINLINE bool NU_VECTORCALL NearEqual(NuMat3 a, NuMat3 b, float epsilon = NU_EPSILON<float>) noexcept
		{
			return NearEqual(a.cols[0], b.cols[0], epsilon) &&
				   NearEqual(a.cols[1], b.cols[1], epsilon) &&
				   NearEqual(a.cols[2], b.cols[2], epsilon);
		}

		// \copydoc NuMath::MatrixAPI::IsIdentity
		[[nodiscard]] static NU_FORCEINLINE bool NU_VECTORCALL IsIdentity(NuMat3 m, float epsilon = NU_EPSILON<float>) noexcept
		{
			return NearEqual(m, SetIdentityMatrix3x3(), epsilon);
		}

		// \copydoc NuMath::MatrixAPI::GetColumn
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL GetColumn(NuMat3 m, int col) noexcept
		{
			NU_MATH_ASSERT(col >= 0 && col < 3, "Column index out of bounds");

			return m.cols[col];
		}

		// \copydoc NuMath::MatrixAPI::GetRow
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL GetRow(NuMat3 m, int row) noexcept
		{
			NU_MATH_ASSERT(row >= 0 && row < 3, "Row index out of bounds");

			return _mm_setr_ps(Access(m, row, 0), Access(m, row, 1), Access(m, row, 2), 0.0f);
		}

		// \copydoc NuMath::MatrixAPI::SetColumn
		static NU_FORCEINLINE void NU_VECTORCALL SetColumn(NuMat3& m, int col, NuVec4 v) noexcept
		{
			NU_MATH_ASSERT(col >= 0 && col < 3, "Column index out of bounds");

			m.cols[col] = v;
		}

		// \copydoc NuMath::MatrixAPI::SetRow
		static NU_FORCEINLINE void NU_VECTORCALL SetRow(NuMat3& m, int row, NuVec4 v) noexcept
		{
			NU_MATH_ASSERT(row >= 0 && row < 3, "Row index out of bounds");

			float* c0 = reinterpret_cast<float*>(&m.cols[0]);
			float* c1 = reinterpret_cast<float*>(&m.cols[1]);
			float* c2 = reinterpret_cast<float*>(&m.cols[2]);

			alignas(16) float val[4];
			_mm_store_ps(val, v);

			c0[row] = val[0];
			c1[row] = val[1];
			c2[row] = val[2];
		}

		// \copydoc NuMath::MatrixAPI::Access
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL Access(const NuMat3& m, int row, int col) noexcept
		{
			NU_MATH_ASSERT(row >= 0 && row < 3 && col >= 0 && col < 3, "Index out of bounds");

			const NuVec4& column = m.cols[col];

			switch (row)
			{
				case 0:
					return GetX(column);
				case 1:
					return GetY(column);
				case 2:
					return GetZ(column);
				default:
					return 0.0f;
			}
		}

		// \copydoc NuMath::MatrixAPI::Access
		[[nodiscard]] static NU_FORCEINLINE float& NU_VECTORCALL Access(NuMat3& m, int row, int col) noexcept
		{
			NU_MATH_ASSERT(row >= 0 && row < 3 && col >= 0 && col < 3, "Index out of bounds");

			float* data = reinterpret_cast<float*>(&m.cols[col]);

			return data[row];
		}

		// \copydoc NuMath::MatrixAPI::Data
		[[nodiscard]] static NU_FORCEINLINE const float* NU_VECTORCALL Data(const NuMat3& m) noexcept
		{
			return reinterpret_cast<const float*>(&m.cols[0]);
		}

		// =============================================
		// Matrix2x2
		// =============================================

		// \copydoc NuMath::MatrixAPI::SetIdentityMatrix2x2
		[[nodiscard]] static NU_FORCEINLINE NuMat2 NU_VECTORCALL SetIdentityMatrix2x2() noexcept
		{
			return { _mm_setr_ps(1.0f, 0.0f, 0.0f, 1.0f) };
		}

		// \copydoc NuMath::MatrixAPI::Add
		[[nodiscard]] static NU_FORCEINLINE NuMat2 NU_VECTORCALL Add(NuMat2 a, NuMat2 b) noexcept
		{
			return { _mm_add_ps(a.data, b.data) };
		}

		// \copydoc NuMath::MatrixAPI::Sub
		[[nodiscard]] static NU_FORCEINLINE NuMat2 NU_VECTORCALL Sub(NuMat2 a, NuMat2 b) noexcept
		{
			return { _mm_sub_ps(a.data, b.data) };
		}

		// \copydoc NuMath::MatrixAPI::Mul
		[[nodiscard]] static NU_FORCEINLINE NuMat2 NU_VECTORCALL Mul(NuMat2 a, NuMat2 b) noexcept
		{
			NuVec4 a0 = _mm_movelh_ps(a.data, a.data);
			NuVec4 a1 = _mm_movehl_ps(a.data, a.data);
			NuVec4 b0 = _mm_moveldup_ps(b.data);
			NuVec4 b1 = _mm_movehdup_ps(b.data);
#if NU_HAS_FMA
			return { _mm_fmadd_ps(a1, b1, _mm_mul_ps(a0, b0)) };
#else
			return { _mm_add_ps(_mm_mul_ps(a0, b0), _mm_mul_ps(a1, b1)) };
#endif
		}

		// \copydoc NuMath::MatrixAPI::Mul
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL Mul(NuMat2 m, NuVec4 v) noexcept
		{
			NuVec4 vx = NU_SPLAT_LANE(v, 0);
			NuVec4 vy = NU_SPLAT_LANE(v, 1);
			NuVec4 col1 = _mm_movehl_ps(m.data, m.data);
#if NU_HAS_FMA
			NuVec4 r = _mm_fmadd_ps(col1, vy, _mm_mul_ps(m.data, vx));
#else
			NuVec4 r = _mm_add_ps(_mm_mul_ps(m.data, vx), _mm_mul_ps(col1, vy));
#endif
			return _mm_movelh_ps(r, _mm_setzero_ps());
		}

		// \copydoc NuMath::MatrixAPI::Transpose
		[[nodiscard]] static NU_FORCEINLINE NuMat2 NU_VECTORCALL Transpose(NuMat2 m) noexcept
		{
			return { NU_SHUFFLE1(m.data, 3, 1, 2, 0) };
		}

		// \copydoc NuMath::MatrixAPI::Determinant
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL Determinant(NuMat2 m) noexcept
		{
			NuVec4 s = NU_SHUFFLE1(m.data, 0, 0, 2, 3);
			NuVec4 p = _mm_mul_ps(m.data, s);

			return _mm_cvtss_f32(_mm_sub_ss(p, _mm_movehdup_ps(p)));
		}

		// \copydoc NuMath::MatrixAPI::Inverse
		[[nodiscard]] static NU_FORCEINLINE NuMat2 NU_VECTORCALL Inverse(NuMat2 m) noexcept
		{
			const NuVec4 signMask = _mm_setr_ps(0.0f, -0.0f, -0.0f, 0.0f);
			NuVec4 adj = _mm_xor_ps(NU_SHUFFLE1(m.data, 0, 2, 1, 3), signMask);

			NuVec4 prod = _mm_mul_ps(m.data, NU_SHUFFLE1(m.data, 0, 1, 2, 3));
			NuVec4 vDet = _mm_sub_ps(NU_SPLAT_LANE(prod, 0), NU_SPLAT_LANE(prod, 1));

			NU_MATH_ASSERT(NuMath::Abs<float>(_mm_cvtss_f32(vDet)) > NU_SMALL_NUMBER<float>, "Matrix is non-invertible!");

			return { Div4(adj, vDet) };
		}

		// \copydoc NuMath::MatrixAPI::CreateRotation2x2
		[[nodiscard]] static NU_FORCEINLINE NuMat2 NU_VECTORCALL CreateRotation2x2(float angleRadians) noexcept
		{
			float s = Sin(angleRadians), c = Cos(angleRadians);

			return { _mm_setr_ps(c, s, -s, c) };
		}

		// \copydoc NuMath::MatrixAPI::CreateScale2x2
		[[nodiscard]] static NU_FORCEINLINE NuMat2 NU_VECTORCALL CreateScale2x2(NuVec4 scale) noexcept
		{
			return { _mm_setr_ps(GetX(scale), 0.0f, 0.0f, GetY(scale)) };
		}

		// \copydoc NuMath::MatrixAPI::FromColumns
		[[nodiscard]] static NU_FORCEINLINE NuMat2 NU_VECTORCALL FromColumns(NuVec4 col0, NuVec4 col1) noexcept
		{
			return { _mm_movelh_ps(col0, col1) };
		}

		// \copydoc NuMath::MatrixAPI::FromRows
		[[nodiscard]] static NU_FORCEINLINE NuMat2 NU_VECTORCALL FromRows(NuVec4 row0, NuVec4 row1) noexcept
		{
			return { _mm_unpacklo_ps(row0, row1) };
		}

		// \copydoc NuMath::MatrixAPI::Equal
		[[nodiscard]] static NU_FORCEINLINE bool NU_VECTORCALL Equal(NuMat2 a, NuMat2 b) noexcept
		{
			return _mm_movemask_ps(_mm_cmpeq_ps(a.data, b.data)) == 0xF;
		}

		// \copydoc NuMath::MatrixAPI::NearEqual
		[[nodiscard]] static NU_FORCEINLINE bool NU_VECTORCALL NearEqual(NuMat2 a, NuMat2 b, float epsilon = NU_EPSILON<float>) noexcept
		{
			NuVec4 diff = _mm_andnot_ps(_mm_set1_ps(-0.0f), _mm_sub_ps(a.data, b.data));

			return _mm_movemask_ps(_mm_cmple_ps(diff, _mm_set1_ps(epsilon))) == 0xF;
		}

		// \copydoc NuMath:MatrixAPI::IsIdentity
		[[nodiscard]] static NU_FORCEINLINE bool NU_VECTORCALL IsIdentity(NuMat2 m, float epsilon = NU_EPSILON<float>) noexcept
		{
			return NearEqual(m, SetIdentityMatrix2x2(), epsilon);
		}

		// \copydoc NuMath::MatrixAPI::GetColumn
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL GetColumn(NuMat2 m, int col) noexcept
		{
			NU_MATH_ASSERT(col >= 0 && col < 2, "Column index out of bounds");

			if (col == 0)
			{
				return _mm_movelh_ps(m.data, _mm_setzero_ps());
			}

			return _mm_movelh_ps(_mm_movehl_ps(m.data, m.data), _mm_setzero_ps());
		}

		// \copydoc NuMath::MatrixAPI::GetRow
		[[nodiscard]] static NU_FORCEINLINE NuVec4 NU_VECTORCALL GetRow(NuMat2 m, int row) noexcept
		{
			NU_MATH_ASSERT(row >= 0 && row < 2, "Row index out of bounds");

			if (row == 0)
			{
				return _mm_shuffle_ps(m.data, _mm_setzero_ps(), _MM_SHUFFLE(0, 0, 2, 0));
			}

			return _mm_shuffle_ps(m.data, _mm_setzero_ps(), _MM_SHUFFLE(0, 0, 3, 1));
		}

		// \copydoc NuMath::MatrixAPI::SetColumn
		static NU_FORCEINLINE void NU_VECTORCALL SetColumn(NuMat2& m, int col, NuVec4 v) noexcept
		{
			NU_MATH_ASSERT(col >= 0 && col < 2, "Column index out of bounds");

			if (col == 0)
			{
				m.data = _mm_movelh_ps(v, _mm_movehl_ps(m.data, m.data));
			}
			else
			{
				m.data = _mm_movelh_ps(m.data, v);
			}
		}

		// \copydoc NuMath::MatrixAPI::SetRow
		static NU_FORCEINLINE void NU_VECTORCALL SetRow(NuMat2& m, int row, NuVec4 v) noexcept
		{
			NU_MATH_ASSERT(row >= 0 && row < 2, "Row index out of bounds");

			float* data = reinterpret_cast<float*>(&m.data);
			data[row] = GetX(v);
			data[row + 2] = GetY(v);
		}

		// \copydoc NuMath::MatrixAPI::Access
		[[nodiscard]] static NU_FORCEINLINE float NU_VECTORCALL Access(const NuMat2& m, int row, int col) noexcept
		{
			NU_MATH_ASSERT(row >= 0 && row < 2 && col >= 0 && col < 2, "Index out of bounds");

			const float* data = reinterpret_cast<const float*>(&m.data);

			return data[col * 2 + row];
		}

		// \copydoc NuMath::MatrixAPI::Access
		[[nodiscard]] static NU_FORCEINLINE float& NU_VECTORCALL Access(NuMat2& m, int row, int col) noexcept
		{
			NU_MATH_ASSERT(row >= 0 && row < 2 && col >= 0 && col < 2, "Index out of bounds");

			float* data = reinterpret_cast<float*>(&m.data);

			return data[col * 2 + row];
		}

		// \copydoc NuMath::MatrixAPI::Data
		[[nodiscard]] static NU_FORCEINLINE const float* NU_VECTORCALL Data(const NuMat2& m) noexcept
		{
			return reinterpret_cast<const float*>(&m.data);
		}

	}; // SSE_Traits

#undef NU_SHUFFLE1
#undef NU_SPLAT_LANE

} // namespace NuMath::Detail
