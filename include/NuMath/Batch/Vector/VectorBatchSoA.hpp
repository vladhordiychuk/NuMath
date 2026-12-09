// Copyright (c) 2025-2026 Vladyslav Hordiychuk
// SPDX-License-Identifier: MIT

#pragma once

#include <NuMath/Core/Common.hpp>
#include <NuMath/Detail/SIMD/SimdBackend.hpp>
#include <NuMath/Batch/Common/BatchLoopSoA.hpp>

#include <type_traits>

namespace NuMath::Batch::SoA
{
	using Backend = NuMath::Simd::BatchBackend;

	// =============================================================
	// VIEW HELPERS
	// =============================================================

	/**
	 * @brief Creates a mutable SoAView from contiguous float stream pointers.
	 *
	 * @tparam Ptrs Pointer types convertible to `float*`.
	 * @param ptrs Component stream pointers (e.g., x, y or x, y, z).
	 * @return Mutable SoAView wrapping the provided streams.
	 */
	template <typename... Ptrs>
		requires (sizeof...(Ptrs) >= 1 && (std::is_same_v<std::decay_t<Ptrs>, float*> && ...))
	[[nodiscard]] NU_FORCEINLINE SoAView<sizeof...(Ptrs)> MakeView(Ptrs... ptrs) noexcept
	{
		return SoAView<sizeof...(Ptrs)>{ { ptrs... } };
	}

	/**
	 * @brief Creates a read-only SoAViewConst from contiguous const float stream pointers.
	 *
	 * @tparam Ptrs Pointer types convertible to `const float*`.
	 * @param ptrs Read-only component stream pointers.
	 * @return Read-only SoAViewConst wrapping the provided streams.
	 */
	template <typename... Ptrs>
		requires (sizeof...(Ptrs) >= 1 &&
			!(std::is_same_v<std::decay_t<Ptrs>, float*> && ...) &&
			(std::is_convertible_v<Ptrs, const float*> && ...))
	[[nodiscard]] NU_FORCEINLINE SoAViewConst<sizeof...(Ptrs)> MakeView(Ptrs... ptrs) noexcept
	{
		return SoAViewConst<sizeof...(Ptrs)>{ { static_cast<const float*>(ptrs)... } };
	}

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

	/// Component-wise SoA addition: `r[i] = a[i] + b[i]`.
	template <typename ViewR, typename ViewA, typename ViewB>
		requires (!std::is_arithmetic_v<ViewB>)
	NU_FORCEINLINE void Add(ViewR r, ViewA a, ViewB b, size_t count) noexcept
	{
		Detail::Batch::SoA::RunBinary<Backend>(r, a, b, count, Ops::Add{});
	}

	/// Component-wise SoA addition with scalar: `r[i] = a[i] + scalar`.
	template <typename ViewR, typename ViewA>
	NU_FORCEINLINE void Add(ViewR r, ViewA a, float scalar, size_t count) noexcept
	{
		Detail::Batch::SoA::RunBinaryScalar<Backend>(r, a, scalar, count, Ops::Add{});
	}

	/// Component-wise SoA subtraction: `r[i] = a[i] - b[i]`.
	template <typename ViewR, typename ViewA, typename ViewB>
		requires (!std::is_arithmetic_v<ViewB>)
	NU_FORCEINLINE void Sub(ViewR r, ViewA a, ViewB b, size_t count) noexcept
	{
		Detail::Batch::SoA::RunBinary<Backend>(r, a, b, count, Ops::Sub{});
	}

	/// Component-wise SoA subtraction with scalar: `r[i] = a[i] - scalar`.
	template <typename ViewR, typename ViewA>
	NU_FORCEINLINE void Sub(ViewR r, ViewA a, float scalar, size_t count) noexcept
	{
		Detail::Batch::SoA::RunBinaryScalar<Backend>(r, a, scalar, count, Ops::Sub{});
	}

	/// Component-wise SoA multiplication: `r[i] = a[i] * b[i]`.
	template <typename ViewR, typename ViewA, typename ViewB>
		requires (!std::is_arithmetic_v<ViewB>)
	NU_FORCEINLINE void Mul(ViewR r, ViewA a, ViewB b, size_t count) noexcept
	{
		Detail::Batch::SoA::RunBinary<Backend>(r, a, b, count, Ops::Mul{});
	}

	/// Component-wise SoA multiplication with scalar: `r[i] = a[i] * scalar`.
	template <typename ViewR, typename ViewA>
	NU_FORCEINLINE void Mul(ViewR r, ViewA a, float scalar, size_t count) noexcept
	{
		Detail::Batch::SoA::RunBinaryScalar<Backend>(r, a, scalar, count, Ops::Mul{});
	}

	/// Component-wise SoA division: `r[i] = a[i] / b[i]`.
	template <typename ViewR, typename ViewA, typename ViewB>
		requires (!std::is_arithmetic_v<ViewB>)
	NU_FORCEINLINE void Div(ViewR r, ViewA a, ViewB b, size_t count) noexcept
	{
		Detail::Batch::SoA::RunBinary<Backend>(r, a, b, count, Ops::Div{});
	}

	/// Component-wise SoA division by scalar: `r[i] = a[i] / scalar`.
	template <typename ViewR, typename ViewA>
	NU_FORCEINLINE void Div(ViewR r, ViewA a, float scalar, size_t count) noexcept
	{
		Detail::Batch::SoA::RunBinaryScalar<Backend>(r, a, scalar, count, Ops::Div{});
	}

	/// Computes dot products across two SoA views: `r[i] = dot(a[i], b[i])`.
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

		if (count >= Detail::Batch::SoA::kStreamThreshold && Detail::Batch::SoA::IsPointerAligned<Backend>(outPtr))
		{
			for (; i < limit; i += Pack)
			{
				Register sum = Backend::SetZero();
				for (size_t d = 0; d < N; ++d)
				{
					Register va = Backend::Load(a.streams[d] + i);
					Register vb = Backend::Load(b.streams[d] + i);
					sum = Backend::Fmadd(va, vb, sum);
				}
				Backend::Stream(outPtr + i, sum);
			}
			Backend::SFence();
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
					sum = Backend::Fmadd(va, vb, sum);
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

	/// Converts an Array-of-Structures Vec4Storage buffer into a 4-stream SoA layout.
	NU_FORCEINLINE void Pack(SoAVec4 dst, const Vec4Storage* NU_RESTRICT src, size_t count) noexcept
	{
		size_t i = 0;
#if !defined(NU_MATH_FORCE_SCALAR) && NU_USE_SSE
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
#endif
		for (; i < count; ++i)
		{
			dst.streams[0][i] = src[i].x;
			dst.streams[1][i] = src[i].y;
			dst.streams[2][i] = src[i].z;
			dst.streams[3][i] = src[i].w;
		}
	}

	/// Converts a 4-stream SoA layout back into an Array-of-Structures Vec4Storage buffer.
	NU_FORCEINLINE void Unpack(Vec4Storage* NU_RESTRICT dst, SoAVec4Const src, size_t count) noexcept
	{
		size_t i = 0;
#if !defined(NU_MATH_FORCE_SCALAR) && NU_USE_SSE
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
#endif
		for (; i < count; ++i)
		{
			dst[i].x = src.streams[0][i];
			dst[i].y = src.streams[1][i];
			dst[i].z = src.streams[2][i];
			dst[i].w = src.streams[3][i];
		}
	}
} // namespace NuMath::Batch::SoA
