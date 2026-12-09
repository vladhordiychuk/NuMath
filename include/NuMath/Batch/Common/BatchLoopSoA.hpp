// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Core/Common.hpp>
#include <NuMath/Core/StorageTypes.hpp>

namespace NuMath::Detail::Batch::SoA
{
	template <typename V1, typename V2>
	constexpr bool AreDimensionsEqual = (V1::Size == V2::Size);

	inline constexpr size_t kStreamThreshold = 32768;

	template <typename Backend, typename ViewR, typename ViewA, typename Op>
	NU_FORCEINLINE void RunUnary(ViewR r, ViewA a, size_t count, Op op) noexcept
	{
		NU_MATH_ASSERT((AreDimensionsEqual<ViewR, ViewA>), "Unary: Input and Output dimensions must match!");

		using Register = typename Backend::Register;
		constexpr size_t N = ViewR::Size;
		constexpr size_t Pack = Backend::Width;

		const size_t limit = (count / Pack) * Pack;

		if (count >= kStreamThreshold)
		{
			size_t i = 0;
			for (; i < limit; i += Pack)
			{
				for (size_t d = 0; d < N; ++d)
				{
					Register va = Backend::Load(a.streams[d] + i);
					Backend::Stream(r.streams[d] + i, op(va));
				}
			}
			_mm_sfence();
			for (; i < count; ++i)
			{
				for (size_t d = 0; d < N; ++d)
				{
					r.streams[d][i] = op(a.streams[d][i]);
				}
			}
		}
		else
		{
			for (size_t d = 0; d < N; ++d)
			{
				const float* NU_RESTRICT pa = a.streams[d];
				float* NU_RESTRICT pr = r.streams[d];
				size_t i = 0;
				for (; i < limit; i += Pack)
				{
					Register va = Backend::Load(pa + i);
					Backend::Store(pr + i, op(va));
				}
				for (; i < count; ++i)
				{
					pr[i] = op(pa[i]);
				}
			}
		}
	}

	template <typename Backend, typename ViewR, typename ViewA, typename ViewB, typename Op>
	NU_FORCEINLINE void RunBinary(ViewR r, ViewA a, ViewB b, size_t count, Op op) noexcept
	{
		NU_MATH_ASSERT((AreDimensionsEqual<ViewR, ViewA> && AreDimensionsEqual<ViewA, ViewB>), "Binary: All dimensions must match!");

		using Register = typename Backend::Register;
		constexpr size_t N = ViewR::Size;
		constexpr size_t Pack = Backend::Width;

		const size_t limit = (count / Pack) * Pack;

		if (count >= kStreamThreshold)
		{
			size_t i = 0;
			for (; i < limit; i += Pack)
			{
				for (size_t d = 0; d < N; ++d)
				{
					Register va = Backend::Load(a.streams[d] + i);
					Register vb = Backend::Load(b.streams[d] + i);
					Backend::Stream(r.streams[d] + i, op(va, vb));
				}
			}
			_mm_sfence();
			for (; i < count; ++i)
			{
				for (size_t d = 0; d < N; ++d)
				{
					r.streams[d][i] = op(a.streams[d][i], b.streams[d][i]);
				}
			}
		}
		else
		{
			for (size_t d = 0; d < N; ++d)
			{
				const float* NU_RESTRICT pa = a.streams[d];
				const float* NU_RESTRICT pb = b.streams[d];
				float* NU_RESTRICT pr = r.streams[d];
				size_t i = 0;
				for (; i < limit; i += Pack)
				{
					Register va = Backend::Load(pa + i);
					Register vb = Backend::Load(pb + i);
					Backend::Store(pr + i, op(va, vb));
				}
				for (; i < count; ++i)
				{
					pr[i] = op(pa[i], pb[i]);
				}
			}
		}
	}

	template <typename Backend, typename ViewR, typename ViewA, typename ViewB, typename ViewC, typename Op>
	NU_FORCEINLINE void RunTernary(ViewR r, ViewA a, ViewB b, ViewC c, size_t count, Op op) noexcept
	{
		NU_MATH_ASSERT((AreDimensionsEqual<ViewR, ViewA> && AreDimensionsEqual<ViewA, ViewB> && AreDimensionsEqual<ViewA, ViewC>), "Ternary: All dimensions must match!");

		using Register = typename Backend::Register;
		constexpr size_t Pack = Backend::Width;
		constexpr size_t N = ViewR::Size;

		const size_t limit = (count / Pack) * Pack;

		if (count >= kStreamThreshold)
		{
			for (size_t d = 0; d < N; ++d)
			{
				const float* NU_RESTRICT pa = a.streams[d];
				const float* NU_RESTRICT pb = b.streams[d];
				const float* NU_RESTRICT pc = c.streams[d];
				float* NU_RESTRICT pr = r.streams[d];
				size_t i = 0;
				for (; i < limit; i += Pack)
				{
					Register va = Backend::Load(pa + i);
					Register vb = Backend::Load(pb + i);
					Register vc = Backend::Load(pc + i);
					Backend::Stream(pr + i, op(va, vb, vc));
				}
				for (; i < count; ++i)
				{
					pr[i] = op(pa[i], pb[i], pc[i]);
				}
			}
			_mm_sfence();
		}
		else
		{
			for (size_t d = 0; d < N; ++d)
			{
				const float* NU_RESTRICT pa = a.streams[d];
				const float* NU_RESTRICT pb = b.streams[d];
				const float* NU_RESTRICT pc = c.streams[d];
				float* NU_RESTRICT pr = r.streams[d];
				size_t i = 0;
				for (; i < limit; i += Pack)
				{
					Register va = Backend::Load(pa + i);
					Register vb = Backend::Load(pb + i);
					Register vc = Backend::Load(pc + i);
					Backend::Store(pr + i, op(va, vb, vc));
				}
				for (; i < count; ++i)
				{
					pr[i] = op(pa[i], pb[i], pc[i]);
				}
			}
		}
	}
} // namespace NuMath::Detail::Batch
