// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Core/Common.hpp>
#include <NuMath/Detail/SIMD/SimdBackend.hpp>
#include <NuMath/Batch/Common/BatchLoopSoA.hpp>

namespace NuMath::Batch::SoA
{
	using Backend = NuMath::Simd::BatchBackend;

	// =============================================================
	// OPERATIONS
	// =============================================================
	namespace Ops
	{
		struct Add
		{
			template <typename T>
			NU_FORCEINLINE T operator()(T a, T b) const noexcept
			{
				return Backend::Add(a, b);
			}

			NU_FORCEINLINE float operator()(float a, float b) const noexcept
			{
				return a + b;
			}
		};

		struct Sub
		{
			template <typename T>
			NU_FORCEINLINE T operator()(T a, T b) const noexcept
			{
				return Backend::Sub(a, b);
			}

			NU_FORCEINLINE float operator()(float a, float b) const noexcept
			{
				return a - b;
			}
		};

		struct Mul
		{
			template <typename T>
			NU_FORCEINLINE T operator()(T a, T b) const noexcept
			{
				return Backend::Mul(a, b);
			}

			NU_FORCEINLINE float operator()(float a, float b) const noexcept
			{
				return a * b;
			}
		};

		struct Div
		{
			template <typename T>
			NU_FORCEINLINE T operator()(T a, T b) const noexcept
			{
				return Backend::Div(a, b);
			}

			NU_FORCEINLINE float operator()(float a, float b) const noexcept
			{
				return a / b;
			}
		};
	} // namespace Ops

	// =============================================================
	// PUBLIC API
	// =============================================================

	template <typename ViewR, typename ViewA, typename ViewB>
	NU_FORCEINLINE void Add(ViewR r, ViewA a, ViewB b, size_t count) noexcept
	{
		Detail::Batch::SoA::RunBinary<Backend>(r, a, b, count, Ops::Add{});
	}

	template <typename ViewR, typename ViewA, typename ViewB>
	NU_FORCEINLINE void Sub(ViewR r, ViewA a, ViewB b, size_t count) noexcept
	{
		Detail::Batch::SoA::RunBinary<Backend>(r, a, b, count, Ops::Sub{});
	}

	template <typename ViewR, typename ViewA, typename ViewB>
	NU_FORCEINLINE void Mul(ViewR r, ViewA a, ViewB b, size_t count) noexcept
	{
		Detail::Batch::SoA::RunBinary<Backend>(r, a, b, count, Ops::Mul{});
	}

	template <typename ViewR, typename ViewA, typename ViewB>
	NU_FORCEINLINE void Div(ViewR r, ViewA a, ViewB b, size_t count) noexcept
	{
		Detail::Batch::SoA::RunBinary<Backend>(r, a, b, count, Ops::Div{});
	}

	template <typename ViewR, typename ViewA, typename ViewB>
	NU_FORCEINLINE void Dot(ViewR r, ViewA a, ViewB b, size_t count) noexcept
	{
		static_assert(ViewA::Size == ViewB::Size, "Dot: Inputs must have same dimensions");

		float* NU_RESTRICT outPtr;
		if constexpr (std::is_pointer_v<ViewR>)
		{
			outPtr = r;
		}
		else
		{
			static_assert(ViewR::Size == 1, "Dot: Output View must be scalar (Size 1)");
			outPtr = r.streams[0];
		}

		using Register = typename Backend::Register;
		constexpr size_t N = ViewA::Size;
		constexpr size_t Pack = Backend::Width;

		size_t i = 0;
		const size_t limit = (count / Pack) * Pack;

		if (count >= Detail::Batch::SoA::kStreamThreshold)
		{
			for (; i < limit; i += Pack)
			{
				Register sum = Backend::SetZero();
				for (size_t d = 0; d < N; ++d)
				{
					Register va = Backend::Load(a.streams[d] + i);
					Register vb = Backend::Load(b.streams[d] + i);
#if NU_HAS_FMA
					sum = _mm256_fmadd_ps(va, vb, sum);
#else
					sum = Backend::Add(sum, Backend::Mul(va, vb));
#endif
				}
				Backend::Stream(outPtr + i, sum);
			}
			_mm_sfence();
		}
		else
		{
			for (; i < limit; i += Pack)
			{
				Register sum = Backend::SetZero();
				for (size_t d = 0; d < N; ++d)
				{
					Register va = Backend::Load(a.streams[d] + i);
					Register vb = Backend::Load(b.streams[d] + i);
#if NU_HAS_FMA
					sum = _mm256_fmadd_ps(va, vb, sum);
#else
					sum = Backend::Add(sum, Backend::Mul(va, vb));
#endif
				}
				Backend::Store(outPtr + i, sum);
			}
		}

		for (; i < count; ++i)
		{
			float sum = 0.0f;
			for (size_t d = 0; d < N; ++d)
			{
				sum += a.streams[d][i] * b.streams[d][i];
			}
			outPtr[i] = sum;
		}
	}

	// =============================================================
	// CONVERSION (AoS <-> SoA)
	// =============================================================

	NU_FORCEINLINE void Pack(SoAVec4 dst, const Vec4Storage* NU_RESTRICT src, size_t count) noexcept
	{
		size_t i = 0;
		for (; i + 4 <= count; i += 4)
		{
			__m128 r0 = _mm_loadu_ps(reinterpret_cast<const float*>(src + i + 0));
			__m128 r1 = _mm_loadu_ps(reinterpret_cast<const float*>(src + i + 1));
			__m128 r2 = _mm_loadu_ps(reinterpret_cast<const float*>(src + i + 2));
			__m128 r3 = _mm_loadu_ps(reinterpret_cast<const float*>(src + i + 3));

			_MM_TRANSPOSE4_PS(r0, r1, r2, r3);

			_mm_storeu_ps(dst.streams[0] + i, r0);
			_mm_storeu_ps(dst.streams[1] + i, r1);
			_mm_storeu_ps(dst.streams[2] + i, r2);
			_mm_storeu_ps(dst.streams[3] + i, r3);
		}
		for (; i < count; ++i)
		{
			dst.streams[0][i] = src[i].x;
			dst.streams[1][i] = src[i].y;
			dst.streams[2][i] = src[i].z;
			dst.streams[3][i] = src[i].w;
		}
	}

	NU_FORCEINLINE void Unpack(Vec4Storage* NU_RESTRICT dst, SoAVec4Const src, size_t count) noexcept
	{
		size_t i = 0;
		for (; i + 4 <= count; i += 4)
		{
			__m128 r0 = _mm_loadu_ps(src.streams[0] + i);
			__m128 r1 = _mm_loadu_ps(src.streams[1] + i);
			__m128 r2 = _mm_loadu_ps(src.streams[2] + i);
			__m128 r3 = _mm_loadu_ps(src.streams[3] + i);

			_MM_TRANSPOSE4_PS(r0, r1, r2, r3);

			_mm_storeu_ps(reinterpret_cast<float*>(dst + i + 0), r0);
			_mm_storeu_ps(reinterpret_cast<float*>(dst + i + 1), r1);
			_mm_storeu_ps(reinterpret_cast<float*>(dst + i + 2), r2);
			_mm_storeu_ps(reinterpret_cast<float*>(dst + i + 3), r3);
		}
		for (; i < count; ++i)
		{
			dst[i].x = src.streams[0][i];
			dst[i].y = src.streams[1][i];
			dst[i].z = src.streams[2][i];
			dst[i].w = src.streams[3][i];
		}
	}
} // namespace NuMath::Batch::SoA
