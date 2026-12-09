// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Core/Common.hpp>
#include <NuMath/Core/StorageTypes.hpp>
#include <NuMath/Algebra/Vector/VectorAPI.hpp>
#include <NuMath/Batch/Common/BatchLoop.hpp>

#include <algorithm>
#include <cmath>

namespace NuMath::Batch
{
	namespace VecImpl
	{
		struct LoadOp
		{
			NU_FORCEINLINE auto operator()(const auto& v) noexcept
			{
				return VectorAPI::Load(v);
			}
		};

		struct StoreOp
		{
			NU_FORCEINLINE auto operator()(auto&& dst, auto v) noexcept
			{
				return VectorAPI::Store(dst, v);
			}
		};

		struct StreamOp
		{
			NU_FORCEINLINE auto operator()(auto& dst, auto v) noexcept
			{
				return VectorAPI::Stream(&dst, v);
			}
		};

		struct AddOp
		{
			NU_FORCEINLINE auto operator()(auto a, auto b) noexcept
			{
				return VectorAPI::Add(a, b);
			}
			NU_FORCEINLINE float operator()(float a, float b) noexcept
			{
				return a + b;
			}
		};

		struct SubOp
		{
			NU_FORCEINLINE auto operator()(auto a, auto b) noexcept
			{
				return VectorAPI::Sub(a, b);
			}

			NU_FORCEINLINE float operator()(float a, float b) noexcept
			{
				return a - b;
			}
		};

		struct MulOp
		{
			NU_FORCEINLINE auto operator()(auto a, auto b) noexcept
			{
				return VectorAPI::Mul(a, b);
			}

			NU_FORCEINLINE float operator()(float a, float b) noexcept
			{
				return a * b;
			}
		};

		struct DivOp
		{
			NU_FORCEINLINE auto operator()(auto a, auto b) noexcept
			{
				return VectorAPI::Div4(a, b);
			}

			NU_FORCEINLINE float operator()(float a, float b) noexcept
			{
				return a / b;
			}
		};

		struct Normalize2Op
		{
			NU_FORCEINLINE auto operator()(auto v) noexcept
			{
				return VectorAPI::Normalize2(v);
			}
		};

		struct FastNormalize2Op
		{
			NU_FORCEINLINE auto operator()(auto v) noexcept
			{
				return VectorAPI::FastNormalize2(v);
			}
		};

		struct Normalize3Op
		{
			NU_FORCEINLINE auto operator()(auto v) noexcept
			{
				return VectorAPI::Normalize3(v);
			}
		};

		struct FastNormalize3Op
		{
			NU_FORCEINLINE auto operator()(auto v) noexcept
			{
				return VectorAPI::FastNormalize3(v);
			}
		};

		struct Normalize4Op
		{
			NU_FORCEINLINE auto operator()(auto v) noexcept
			{
				return VectorAPI::Normalize4(v);
			}
		};

		struct FastNormalize4Op
		{
			NU_FORCEINLINE auto operator()(auto v) noexcept
			{
				return VectorAPI::FastNormalize4(v);
			}
		};

		struct CrossOp
		{
			NU_FORCEINLINE auto operator()(auto a, auto b) noexcept
			{
				return VectorAPI::Cross(a, b);
			}
		};
	} // namespace VecImpl

	// =============================================================
	// Cached Operations (Default - safe for immediate consumption)
	// =============================================================

	template <typename Func>
	NU_FORCEINLINE void RunBinary(Vec2Storage* NU_RESTRICT r, const Vec2Storage* NU_RESTRICT a,
		const Vec2Storage* NU_RESTRICT b, size_t count, Func func) noexcept
	{
		Detail::Batch::ProcessFlatFloatsBinary(
			reinterpret_cast<float*>(r),
			reinterpret_cast<const float*>(a),
			reinterpret_cast<const float*>(b),
			count * 2,
			func,
			VecImpl::LoadOp{},
			VecImpl::StoreOp{}
		);
	}

	template <typename Func>
	NU_FORCEINLINE void RunBinary(Vec3Storage* NU_RESTRICT r, const Vec3Storage* NU_RESTRICT a,
		const Vec3Storage* NU_RESTRICT b, size_t count, Func func) noexcept
	{
		Detail::Batch::ProcessFlatFloatsBinary(
			reinterpret_cast<float*>(r),
			reinterpret_cast<const float*>(a),
			reinterpret_cast<const float*>(b),
			count * 3,
			func,
			VecImpl::LoadOp{},
			VecImpl::StoreOp{}
		);
	}

	template <typename Func>
	NU_FORCEINLINE void RunBinary(Vec4Storage* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, const Vec4Storage* NU_RESTRICT b, size_t count, Func func) noexcept
	{
		Detail::Batch::ProcessLoopBinary(r, a, b, count, func, VecImpl::LoadOp{}, VecImpl::StoreOp{});
	}

	template <typename Func>
	NU_FORCEINLINE void RunUnary(Vec4Storage* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, size_t count, Func func) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, func, VecImpl::LoadOp{}, VecImpl::StoreOp{});
	}

	template <typename Func>
	NU_FORCEINLINE void RunTernary(Vec4Storage* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, const Vec4Storage* NU_RESTRICT b, const Vec4Storage* c, size_t count, Func func) noexcept
	{
		Detail::Batch::ProcessLoopTernary(r, a, b, c, count, func, VecImpl::LoadOp{}, VecImpl::StoreOp{});
	}

	NU_FORCEINLINE void Add(Vec4Storage* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, const Vec4Storage* NU_RESTRICT b, size_t count) noexcept
	{
		RunBinary(r, a, b, count, VecImpl::AddOp{});
	}

	NU_FORCEINLINE void Sub(Vec4Storage* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, const Vec4Storage* NU_RESTRICT b, size_t count) noexcept
	{
		RunBinary(r, a, b, count, VecImpl::SubOp{});
	}

	NU_FORCEINLINE void Mul(Vec4Storage* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, const Vec4Storage* NU_RESTRICT b, size_t count) noexcept
	{
		RunBinary(r, a, b, count, VecImpl::MulOp{});
	}

	NU_FORCEINLINE void Div(Vec4Storage* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, const Vec4Storage* NU_RESTRICT b, size_t count) noexcept
	{
		RunBinary(r, a, b, count, VecImpl::DivOp{});
	}

	// =============================================================
	// Streaming Operations (Non-Temporal Streaming Stores)
	// Bypasses CPU cache; use when data will not be read immediately.
	// =============================================================

	template <typename Func>
	NU_FORCEINLINE void StreamRunBinary(Vec4Storage* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, const Vec4Storage* NU_RESTRICT b, size_t count, Func func) noexcept
	{
		Detail::Batch::ProcessLoopBinary(r, a, b, count, func, VecImpl::LoadOp{}, VecImpl::StreamOp{});
		VectorAPI::SFence();
	}

	template <typename Func>
	NU_FORCEINLINE void StreamRunUnary(Vec4Storage* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, size_t count, Func func) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, func, VecImpl::LoadOp{}, VecImpl::StreamOp{});
		VectorAPI::SFence();
	}

	template <typename Func>
	NU_FORCEINLINE void StreamRunTernary(Vec4Storage* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, const Vec4Storage* NU_RESTRICT b, const Vec4Storage* c, size_t count, Func func) noexcept
	{
		Detail::Batch::ProcessLoopTernary(r, a, b, c, count, func, VecImpl::LoadOp{}, VecImpl::StreamOp{});
		VectorAPI::SFence();
	}

	NU_FORCEINLINE void StreamAdd(Vec4Storage* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, const Vec4Storage* NU_RESTRICT b, size_t count) noexcept
	{
		StreamRunBinary(r, a, b, count, VecImpl::AddOp{});
	}

	NU_FORCEINLINE void StreamSub(Vec4Storage* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, const Vec4Storage* NU_RESTRICT b, size_t count) noexcept
	{
		StreamRunBinary(r, a, b, count, VecImpl::SubOp{});
	}

	NU_FORCEINLINE void StreamMul(Vec4Storage* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, const Vec4Storage* NU_RESTRICT b, size_t count) noexcept
	{
		StreamRunBinary(r, a, b, count, VecImpl::MulOp{});
	}

	NU_FORCEINLINE void StreamDiv(Vec4Storage* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, const Vec4Storage* NU_RESTRICT b, size_t count) noexcept
	{
		StreamRunBinary(r, a, b, count, VecImpl::DivOp{});
	}

	NU_FORCEINLINE void Dot(float* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, const Vec4Storage* NU_RESTRICT b, size_t count) noexcept
	{
		size_t i = 0;
		for (; i + 3 < count; i += 4)
		{
			r[i]     = VectorAPI::Dot4(VectorAPI::Load(a[i]),     VectorAPI::Load(b[i]));
			r[i + 1] = VectorAPI::Dot4(VectorAPI::Load(a[i + 1]), VectorAPI::Load(b[i + 1]));
			r[i + 2] = VectorAPI::Dot4(VectorAPI::Load(a[i + 2]), VectorAPI::Load(b[i + 2]));
			r[i + 3] = VectorAPI::Dot4(VectorAPI::Load(a[i + 3]), VectorAPI::Load(b[i + 3]));
		}
		for (; i < count; ++i)
		{
			r[i] = VectorAPI::Dot4(VectorAPI::Load(a[i]), VectorAPI::Load(b[i]));
		}
	}


	NU_FORCEINLINE void Add(Vec2Storage* NU_RESTRICT r, const Vec2Storage* NU_RESTRICT a,
		const Vec2Storage* NU_RESTRICT b, size_t count) noexcept
	{
		RunBinary(r, a, b, count, VecImpl::AddOp{});
	}

	NU_FORCEINLINE void Sub(Vec2Storage* NU_RESTRICT r, const Vec2Storage* NU_RESTRICT a,
		const Vec2Storage* NU_RESTRICT b, size_t count) noexcept
	{
		RunBinary(r, a, b, count, VecImpl::SubOp{});
	}

	NU_FORCEINLINE void Mul(Vec2Storage* NU_RESTRICT r, const Vec2Storage* NU_RESTRICT a,
		const Vec2Storage* NU_RESTRICT b, size_t count) noexcept
	{
		RunBinary(r, a, b, count, VecImpl::MulOp{});
	}

	NU_FORCEINLINE void Div(Vec2Storage* NU_RESTRICT r, const Vec2Storage* NU_RESTRICT a,
		const Vec2Storage* NU_RESTRICT b, size_t count) noexcept
	{
		RunBinary(r, a, b, count, VecImpl::DivOp{});
	}

	NU_FORCEINLINE void Add(Vec3Storage* NU_RESTRICT r, const Vec3Storage* NU_RESTRICT a,
		const Vec3Storage* NU_RESTRICT b, size_t count) noexcept
	{
		RunBinary(r, a, b, count, VecImpl::AddOp{});
	}

	NU_FORCEINLINE void Sub(Vec3Storage* NU_RESTRICT r, const Vec3Storage* NU_RESTRICT a,
		const Vec3Storage* NU_RESTRICT b, size_t count) noexcept
	{
		RunBinary(r, a, b, count, VecImpl::SubOp{});
	}

	NU_FORCEINLINE void Mul(Vec3Storage* NU_RESTRICT r, const Vec3Storage* NU_RESTRICT a,
		const Vec3Storage* NU_RESTRICT b, size_t count) noexcept
	{
		RunBinary(r, a, b, count, VecImpl::MulOp{});
	}

	NU_FORCEINLINE void Div(Vec3Storage* NU_RESTRICT r, const Vec3Storage* NU_RESTRICT a,
		const Vec3Storage* NU_RESTRICT b, size_t count) noexcept
	{
		RunBinary(r, a, b, count, VecImpl::DivOp{});
	}

	NU_FORCEINLINE void Dot(float* NU_RESTRICT r, const Vec2Storage* NU_RESTRICT a, const Vec2Storage* NU_RESTRICT b, size_t count) noexcept
	{
		size_t i = 0;
		for (; i + 3 < count; i += 4)
		{
			r[i]     = VectorAPI::Dot2(VectorAPI::Load(a[i]),     VectorAPI::Load(b[i]));
			r[i + 1] = VectorAPI::Dot2(VectorAPI::Load(a[i + 1]), VectorAPI::Load(b[i + 1]));
			r[i + 2] = VectorAPI::Dot2(VectorAPI::Load(a[i + 2]), VectorAPI::Load(b[i + 2]));
			r[i + 3] = VectorAPI::Dot2(VectorAPI::Load(a[i + 3]), VectorAPI::Load(b[i + 3]));
		}
		for (; i < count; ++i)
		{
			r[i] = VectorAPI::Dot2(VectorAPI::Load(a[i]), VectorAPI::Load(b[i]));
		}
	}

	NU_FORCEINLINE void Dot(float* NU_RESTRICT r, const Vec3Storage* NU_RESTRICT a, const Vec3Storage* NU_RESTRICT b, size_t count) noexcept
	{
		size_t i = 0;
		for (; i + 3 < count; i += 4)
		{
			r[i]     = VectorAPI::Dot3(VectorAPI::Load(a[i]),     VectorAPI::Load(b[i]));
			r[i + 1] = VectorAPI::Dot3(VectorAPI::Load(a[i + 1]), VectorAPI::Load(b[i + 1]));
			r[i + 2] = VectorAPI::Dot3(VectorAPI::Load(a[i + 2]), VectorAPI::Load(b[i + 2]));
			r[i + 3] = VectorAPI::Dot3(VectorAPI::Load(a[i + 3]), VectorAPI::Load(b[i + 3]));
		}
		for (; i < count; ++i)
		{
			r[i] = VectorAPI::Dot3(VectorAPI::Load(a[i]), VectorAPI::Load(b[i]));
		}
	}

	NU_FORCEINLINE void Normalize(Vec2Storage* NU_RESTRICT r, const Vec2Storage* NU_RESTRICT a, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, VecImpl::Normalize2Op{}, VecImpl::LoadOp{}, VecImpl::StoreOp{});
	}

	NU_FORCEINLINE void FastNormalize(Vec2Storage* NU_RESTRICT r, const Vec2Storage* NU_RESTRICT a, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, VecImpl::FastNormalize2Op{}, VecImpl::LoadOp{}, VecImpl::StoreOp{});
	}

	NU_FORCEINLINE void Normalize(Vec3Storage* NU_RESTRICT r, const Vec3Storage* NU_RESTRICT a, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, VecImpl::Normalize3Op{}, VecImpl::LoadOp{}, VecImpl::StoreOp{});
	}

	NU_FORCEINLINE void FastNormalize(Vec3Storage* NU_RESTRICT r, const Vec3Storage* NU_RESTRICT a, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, VecImpl::FastNormalize3Op{}, VecImpl::LoadOp{}, VecImpl::StoreOp{});
	}

	NU_FORCEINLINE void Normalize(Vec4Storage* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, VecImpl::Normalize4Op{}, VecImpl::LoadOp{}, VecImpl::StoreOp{});
	}

	NU_FORCEINLINE void FastNormalize(Vec4Storage* NU_RESTRICT r, const Vec4Storage* NU_RESTRICT a, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, VecImpl::FastNormalize4Op{}, VecImpl::LoadOp{}, VecImpl::StoreOp{});
	}

	NU_FORCEINLINE void Cross(Vec3Storage* NU_RESTRICT r, const Vec3Storage* NU_RESTRICT a, const Vec3Storage* NU_RESTRICT b, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopBinary(r, a, b, count, VecImpl::CrossOp{}, VecImpl::LoadOp{}, VecImpl::StoreOp{});
	}
} // namespace NuMath::Batch
