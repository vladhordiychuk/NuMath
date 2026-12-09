// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Core/Common.hpp>
#include <NuMath/Core/StorageTypes.hpp>
#include <NuMath/Algebra/Quaternion/QuaternionAPI.hpp>
#include <NuMath/Algebra/Quaternion/Quaternion.hpp>
#include <NuMath/Algebra/Vector/VectorAPI.hpp>
#include <NuMath/Batch/Common/BatchLoop.hpp>

namespace NuMath::Batch
{
	namespace QuatImpl
	{
		struct LoadOp
		{
			NU_FORCEINLINE auto operator()(const auto& q) noexcept
			{
				return QuaternionAPI::Load(q);
			}
		};

		struct StoreOp
		{
			NU_FORCEINLINE auto operator()(auto&& dst, auto q) noexcept
			{
				return QuaternionAPI::Store(dst, q);
			}
		};

		struct MulOp
		{
			NU_FORCEINLINE auto operator()(auto a, auto b) noexcept
			{
				return QuaternionAPI::Mul(a, b);
			}
		};

		struct AddOp
		{
			NU_FORCEINLINE auto operator()(auto a, auto b) noexcept
			{
				return QuaternionAPI::Add(a, b);
			}
		};

		struct SubOp
		{
			NU_FORCEINLINE auto operator()(auto a, auto b) noexcept
			{
				return QuaternionAPI::Sub(a, b);
			}
		};

		struct NormalizeOp
		{
			NU_FORCEINLINE auto operator()(auto q) noexcept
			{
				return QuaternionAPI::Normalize4(q);
			}
		};

		struct ConjugateOp
		{
			NU_FORCEINLINE auto operator()(auto q) noexcept
			{
				return QuaternionAPI::Conjugate(q);
			}
		};

		struct InverseOp
		{
			NU_FORCEINLINE auto operator()(auto q) noexcept
			{
				return QuaternionAPI::Inverse(q);
			}
		};
	} // namespace QuatImpl

	// =============================================================
	// QuatStorage Batch Operations
	// =============================================================

	template <typename Func>
	NU_FORCEINLINE void RunBinary(QuatStorage* NU_RESTRICT r, const QuatStorage* NU_RESTRICT a, const QuatStorage* NU_RESTRICT b, size_t count, Func func) noexcept
	{
		Detail::Batch::ProcessLoopBinary(r, a, b, count, func, QuatImpl::LoadOp{}, QuatImpl::StoreOp{});
	}

	template <typename Func>
	NU_FORCEINLINE void RunUnary(QuatStorage* NU_RESTRICT r, const QuatStorage* NU_RESTRICT a, size_t count, Func func) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, func, QuatImpl::LoadOp{}, QuatImpl::StoreOp{});
	}

	NU_FORCEINLINE void Mul(QuatStorage* NU_RESTRICT r, const QuatStorage* NU_RESTRICT a, const QuatStorage* NU_RESTRICT b, size_t count) noexcept
	{
		RunBinary(r, a, b, count, QuatImpl::MulOp{});
	}

	NU_FORCEINLINE void Add(QuatStorage* NU_RESTRICT r, const QuatStorage* NU_RESTRICT a, const QuatStorage* NU_RESTRICT b, size_t count) noexcept
	{
		RunBinary(r, a, b, count, QuatImpl::AddOp{});
	}

	NU_FORCEINLINE void Sub(QuatStorage* NU_RESTRICT r, const QuatStorage* NU_RESTRICT a, const QuatStorage* NU_RESTRICT b, size_t count) noexcept
	{
		RunBinary(r, a, b, count, QuatImpl::SubOp{});
	}

	NU_FORCEINLINE void Normalize(QuatStorage* NU_RESTRICT r, const QuatStorage* NU_RESTRICT a, size_t count) noexcept
	{
		RunUnary(r, a, count, QuatImpl::NormalizeOp{});
	}

	NU_FORCEINLINE void Conjugate(QuatStorage* NU_RESTRICT r, const QuatStorage* NU_RESTRICT a, size_t count) noexcept
	{
		RunUnary(r, a, count, QuatImpl::ConjugateOp{});
	}

	NU_FORCEINLINE void Inverse(QuatStorage* NU_RESTRICT r, const QuatStorage* NU_RESTRICT a, size_t count) noexcept
	{
		RunUnary(r, a, count, QuatImpl::InverseOp{});
	}

	NU_FORCEINLINE void Slerp(QuatStorage* NU_RESTRICT r, const QuatStorage* NU_RESTRICT a, const QuatStorage* NU_RESTRICT b, float t, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopBinary(r, a, b, count, [t](auto qa, auto qb) {
			return QuaternionAPI::Slerp(qa, qb, t);
		}, QuatImpl::LoadOp{}, QuatImpl::StoreOp{});
	}

	// =============================================================
	// Batch Vector Rotation by Quaternions
	// =============================================================

	/**
	 * @brief Rotates an array of 3D vectors by a corresponding array of quaternions.
	 */
	NU_FORCEINLINE void RotateVectors(Vec3Storage* NU_RESTRICT r, const QuatStorage* NU_RESTRICT q, const Vec3Storage* NU_RESTRICT v, size_t count) noexcept
	{
		if (count == 0) return;
		size_t i = 0;
		for (; i + 3 < count; i += 4)
		{
			auto q0 = QuaternionAPI::Load(q[i]);
			auto v0 = VectorAPI::Load(v[i]);
			VectorAPI::Store(r[i], QuaternionAPI::RotateVector(q0, v0));

			auto q1 = QuaternionAPI::Load(q[i + 1]);
			auto v1 = VectorAPI::Load(v[i + 1]);
			VectorAPI::Store(r[i + 1], QuaternionAPI::RotateVector(q1, v1));

			auto q2 = QuaternionAPI::Load(q[i + 2]);
			auto v2 = VectorAPI::Load(v[i + 2]);
			VectorAPI::Store(r[i + 2], QuaternionAPI::RotateVector(q2, v2));

			auto q3 = QuaternionAPI::Load(q[i + 3]);
			auto v3 = VectorAPI::Load(v[i + 3]);
			VectorAPI::Store(r[i + 3], QuaternionAPI::RotateVector(q3, v3));
		}
		for (; i < count; ++i)
		{
			auto qi = QuaternionAPI::Load(q[i]);
			auto vi = VectorAPI::Load(v[i]);
			VectorAPI::Store(r[i], QuaternionAPI::RotateVector(qi, vi));
		}
	}

	/**
	 * @brief Rotates an array of 3D vectors by a single uniform quaternion.
	 */
	NU_FORCEINLINE void RotateVectors(Vec3Storage* NU_RESTRICT r, const QuatStorage& q, const Vec3Storage* NU_RESTRICT v, size_t count) noexcept
	{
		if (count == 0) return;
		auto qSimd = QuaternionAPI::Load(q);
		size_t i = 0;
		for (; i + 3 < count; i += 4)
		{
			auto v0 = VectorAPI::Load(v[i]);
			VectorAPI::Store(r[i], QuaternionAPI::RotateVector(qSimd, v0));

			auto v1 = VectorAPI::Load(v[i + 1]);
			VectorAPI::Store(r[i + 1], QuaternionAPI::RotateVector(qSimd, v1));

			auto v2 = VectorAPI::Load(v[i + 2]);
			VectorAPI::Store(r[i + 2], QuaternionAPI::RotateVector(qSimd, v2));

			auto v3 = VectorAPI::Load(v[i + 3]);
			VectorAPI::Store(r[i + 3], QuaternionAPI::RotateVector(qSimd, v3));
		}
		for (; i < count; ++i)
		{
			auto vi = VectorAPI::Load(v[i]);
			VectorAPI::Store(r[i], QuaternionAPI::RotateVector(qSimd, vi));
		}
	}
} // namespace NuMath::Batch

