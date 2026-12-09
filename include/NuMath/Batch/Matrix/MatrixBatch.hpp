// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Core/Common.hpp>
#include <NuMath/Core/StorageTypes.hpp>
#include <NuMath/Algebra/Vector/VectorAPI.hpp>
#include <NuMath/Algebra/Matrix/MatrixAPI.hpp>
#include <NuMath/Algebra/Matrix/Matrix2x2.hpp>
#include <NuMath/Algebra/Matrix/Matrix3x3.hpp>
#include <NuMath/Algebra/Matrix/Matrix4x4.hpp>
#include <NuMath/Batch/Common/BatchLoop.hpp>

namespace NuMath::Batch
{
	namespace MatImpl
	{
		struct LoadOp
		{
			NU_FORCEINLINE auto operator()(const auto& m) noexcept
			{
				return MatrixAPI::Load(m);
			}
		};

		struct StoreOp
		{
			NU_FORCEINLINE void operator()(auto&& dst, const auto& m) noexcept { MatrixAPI::Store(dst, m); }
		};

		struct StreamOp
		{
			NU_FORCEINLINE void operator()(auto& dst, const auto& m) noexcept { MatrixAPI::Stream(dst, m); }
		};

		struct VecLoadOp
		{
			NU_FORCEINLINE auto operator()(const float* ptr) noexcept { return VectorAPI::Load(ptr); }
		};

		struct VecStoreOp
		{
			NU_FORCEINLINE void operator()(float* dst, auto v) noexcept { VectorAPI::Store(dst, v); }
		};

		struct AddOp
		{
			NU_FORCEINLINE auto operator()(const auto& a, const auto& b) noexcept { return MatrixAPI::Add(a, b); }
			NU_FORCEINLINE float operator()(float a, float b) noexcept { return a + b; }
		};

		struct SubOp
		{
			NU_FORCEINLINE auto operator()(const auto& a, const auto& b) noexcept { return MatrixAPI::Sub(a, b); }
			NU_FORCEINLINE float operator()(float a, float b) noexcept { return a - b; }
		};

		struct VecAddOp
		{
			NU_FORCEINLINE auto operator()(auto a, auto b) noexcept { return VectorAPI::Add(a, b); }
			NU_FORCEINLINE float operator()(float a, float b) noexcept { return a + b; }
		};

		struct VecSubOp
		{
			NU_FORCEINLINE auto operator()(auto a, auto b) noexcept { return VectorAPI::Sub(a, b); }
			NU_FORCEINLINE float operator()(float a, float b) noexcept { return a - b; }
		};

		struct MulOp
		{
			NU_FORCEINLINE auto operator()(const auto& a, const auto& b) noexcept { return MatrixAPI::Mul(a, b); }
		};

		struct TransposeOp
		{
			NU_FORCEINLINE auto operator()(const auto& a) noexcept { return MatrixAPI::Transpose(a); }
		};

		struct InverseOp
		{
			NU_FORCEINLINE auto operator()(const auto& a) noexcept { return MatrixAPI::Inverse(a); }
		};
	} // namespace MatImpl

	// =============================================================
	// Binary Operations (Standard Cached Stores)
	// Safe for immediate consumption; writes directly to CPU cache.
	// =============================================================

	NU_FORCEINLINE void Add(Mat4Storage* NU_RESTRICT r, const Mat4Storage* NU_RESTRICT a, const Mat4Storage* NU_RESTRICT b, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopBinary(r, a, b, count, MatImpl::AddOp{}, MatImpl::LoadOp{}, MatImpl::StoreOp{});
	}

	NU_FORCEINLINE void Sub(Mat4Storage* NU_RESTRICT r, const Mat4Storage* NU_RESTRICT a, const Mat4Storage* NU_RESTRICT b, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopBinary(r, a, b, count, MatImpl::SubOp{}, MatImpl::LoadOp{}, MatImpl::StoreOp{});
	}

	NU_FORCEINLINE void Mul(Mat4Storage* NU_RESTRICT r, const Mat4Storage* NU_RESTRICT a, const Mat4Storage* NU_RESTRICT b, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopBinary(r, a, b, count, MatImpl::MulOp{}, MatImpl::LoadOp{}, MatImpl::StoreOp{});
	}

	// =============================================================
	// Streaming Operations (Non-Temporal Streaming Stores)
	// Bypasses CPU cache; use when data will not be read immediately.
	// =============================================================

	NU_FORCEINLINE void StreamAdd(Mat4Storage* NU_RESTRICT r, const Mat4Storage* NU_RESTRICT a, const Mat4Storage* NU_RESTRICT b, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopBinary(r, a, b, count, MatImpl::AddOp{}, MatImpl::LoadOp{}, MatImpl::StreamOp{});
		MatrixAPI::SFence();
	}

	NU_FORCEINLINE void StreamSub(Mat4Storage* NU_RESTRICT r, const Mat4Storage* NU_RESTRICT a, const Mat4Storage* NU_RESTRICT b, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopBinary(r, a, b, count, MatImpl::SubOp{}, MatImpl::LoadOp{}, MatImpl::StreamOp{});
		MatrixAPI::SFence();
	}

	NU_FORCEINLINE void StreamMul(Mat4Storage* NU_RESTRICT r, const Mat4Storage* NU_RESTRICT a, const Mat4Storage* NU_RESTRICT b, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopBinary(r, a, b, count, MatImpl::MulOp{}, MatImpl::LoadOp{}, MatImpl::StreamOp{});
		MatrixAPI::SFence();
	}

	// =============================================================
	// Unary Operations
	// =============================================================

	NU_FORCEINLINE void Transpose(Mat4Storage* NU_RESTRICT r, const Mat4Storage* NU_RESTRICT a, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, MatImpl::TransposeOp{}, MatImpl::LoadOp{}, MatImpl::StoreOp{});
	}

	NU_FORCEINLINE void StreamTranspose(Mat4Storage* NU_RESTRICT r, const Mat4Storage* NU_RESTRICT a, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, MatImpl::TransposeOp{}, MatImpl::LoadOp{}, MatImpl::StreamOp{});
		MatrixAPI::SFence();
	}

	NU_FORCEINLINE void Inverse(Mat4Storage* NU_RESTRICT r, const Mat4Storage* NU_RESTRICT a, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, MatImpl::InverseOp{}, MatImpl::LoadOp{}, MatImpl::StoreOp{});
	}

	NU_FORCEINLINE void StreamInverse(Mat4Storage* NU_RESTRICT r, const Mat4Storage* NU_RESTRICT a, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, MatImpl::InverseOp{}, MatImpl::LoadOp{}, MatImpl::StreamOp{});
		MatrixAPI::SFence();
	}

	NU_FORCEINLINE void Determinant(float* NU_RESTRICT r, const Mat4Storage* NU_RESTRICT a, size_t count) noexcept
	{
		NU_MATH_ASSERT((reinterpret_cast<uintptr_t>(a) % 16 == 0), "Input A must be aligned!");

		size_t i = 0;
		for (; i + 3 < count; i += 4)
		{
			r[i]     = MatrixAPI::Determinant(MatrixAPI::Load(a[i]));
			r[i + 1] = MatrixAPI::Determinant(MatrixAPI::Load(a[i + 1]));
			r[i + 2] = MatrixAPI::Determinant(MatrixAPI::Load(a[i + 2]));
			r[i + 3] = MatrixAPI::Determinant(MatrixAPI::Load(a[i + 3]));
		}
		for (; i < count; ++i)
		{
			r[i] = MatrixAPI::Determinant(MatrixAPI::Load(a[i]));
		}
	}

	// =============================================================
	// Overloads for Matrix4x4
	// =============================================================

	NU_FORCEINLINE void Add(Matrix4x4* NU_RESTRICT r, const Matrix4x4* NU_RESTRICT a, const Matrix4x4* NU_RESTRICT b, size_t count) noexcept
	{
		Add(reinterpret_cast<Mat4Storage*>(r), reinterpret_cast<const Mat4Storage*>(a), reinterpret_cast<const Mat4Storage*>(b), count);
	}

	NU_FORCEINLINE void StreamAdd(Matrix4x4* NU_RESTRICT r, const Matrix4x4* NU_RESTRICT a, const Matrix4x4* NU_RESTRICT b, size_t count) noexcept
	{
		StreamAdd(reinterpret_cast<Mat4Storage*>(r), reinterpret_cast<const Mat4Storage*>(a), reinterpret_cast<const Mat4Storage*>(b), count);
	}

	NU_FORCEINLINE void Sub(Matrix4x4* NU_RESTRICT r, const Matrix4x4* NU_RESTRICT a, const Matrix4x4* NU_RESTRICT b, size_t count) noexcept
	{
		Sub(reinterpret_cast<Mat4Storage*>(r), reinterpret_cast<const Mat4Storage*>(a), reinterpret_cast<const Mat4Storage*>(b), count);
	}

	NU_FORCEINLINE void StreamSub(Matrix4x4* NU_RESTRICT r, const Matrix4x4* NU_RESTRICT a, const Matrix4x4* NU_RESTRICT b, size_t count) noexcept
	{
		StreamSub(reinterpret_cast<Mat4Storage*>(r), reinterpret_cast<const Mat4Storage*>(a), reinterpret_cast<const Mat4Storage*>(b), count);
	}

	NU_FORCEINLINE void Mul(Matrix4x4* NU_RESTRICT r, const Matrix4x4* NU_RESTRICT a, const Matrix4x4* NU_RESTRICT b, size_t count) noexcept
	{
		Mul(reinterpret_cast<Mat4Storage*>(r), reinterpret_cast<const Mat4Storage*>(a), reinterpret_cast<const Mat4Storage*>(b), count);
	}

	NU_FORCEINLINE void StreamMul(Matrix4x4* NU_RESTRICT r, const Matrix4x4* NU_RESTRICT a, const Matrix4x4* NU_RESTRICT b, size_t count) noexcept
	{
		StreamMul(reinterpret_cast<Mat4Storage*>(r), reinterpret_cast<const Mat4Storage*>(a), reinterpret_cast<const Mat4Storage*>(b), count);
	}

	NU_FORCEINLINE void Transpose(Matrix4x4* NU_RESTRICT r, const Matrix4x4* NU_RESTRICT a, size_t count) noexcept
	{
		Transpose(reinterpret_cast<Mat4Storage*>(r), reinterpret_cast<const Mat4Storage*>(a), count);
	}

	NU_FORCEINLINE void StreamTranspose(Matrix4x4* NU_RESTRICT r, const Matrix4x4* NU_RESTRICT a, size_t count) noexcept
	{
		StreamTranspose(reinterpret_cast<Mat4Storage*>(r), reinterpret_cast<const Mat4Storage*>(a), count);
	}

	NU_FORCEINLINE void Inverse(Matrix4x4* NU_RESTRICT r, const Matrix4x4* NU_RESTRICT a, size_t count) noexcept
	{
		Inverse(reinterpret_cast<Mat4Storage*>(r), reinterpret_cast<const Mat4Storage*>(a), count);
	}

	NU_FORCEINLINE void StreamInverse(Matrix4x4* NU_RESTRICT r, const Matrix4x4* NU_RESTRICT a, size_t count) noexcept
	{
		StreamInverse(reinterpret_cast<Mat4Storage*>(r), reinterpret_cast<const Mat4Storage*>(a), count);
	}

	NU_FORCEINLINE void Determinant(float* NU_RESTRICT r, const Matrix4x4* NU_RESTRICT a, size_t count) noexcept
	{
		Determinant(r, reinterpret_cast<const Mat4Storage*>(a), count);
	}

	// =============================================================
	// Mat2Storage & Matrix2x2 Operations
	// =============================================================

	NU_FORCEINLINE void Add(Mat2Storage* NU_RESTRICT r, const Mat2Storage* NU_RESTRICT a, const Mat2Storage* NU_RESTRICT b, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopBinary(r, a, b, count, MatImpl::AddOp{}, MatImpl::LoadOp{}, MatImpl::StoreOp{});
	}

	NU_FORCEINLINE void Sub(Mat2Storage* NU_RESTRICT r, const Mat2Storage* NU_RESTRICT a, const Mat2Storage* NU_RESTRICT b, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopBinary(r, a, b, count, MatImpl::SubOp{}, MatImpl::LoadOp{}, MatImpl::StoreOp{});
	}

	NU_FORCEINLINE void Mul(Mat2Storage* NU_RESTRICT r, const Mat2Storage* NU_RESTRICT a, const Mat2Storage* NU_RESTRICT b, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopBinary(r, a, b, count, MatImpl::MulOp{}, MatImpl::LoadOp{}, MatImpl::StoreOp{});
	}

	NU_FORCEINLINE void Transpose(Mat2Storage* NU_RESTRICT r, const Mat2Storage* NU_RESTRICT a, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, MatImpl::TransposeOp{}, MatImpl::LoadOp{}, MatImpl::StoreOp{});
	}

	NU_FORCEINLINE void Inverse(Mat2Storage* NU_RESTRICT r, const Mat2Storage* NU_RESTRICT a, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, MatImpl::InverseOp{}, MatImpl::LoadOp{}, MatImpl::StoreOp{});
	}

	NU_FORCEINLINE void Determinant(float* NU_RESTRICT r, const Mat2Storage* NU_RESTRICT a, size_t count) noexcept
	{
		size_t i = 0;
		for (; i + 3 < count; i += 4)
		{
			r[i]     = MatrixAPI::Determinant(MatrixAPI::Load(a[i]));
			r[i + 1] = MatrixAPI::Determinant(MatrixAPI::Load(a[i + 1]));
			r[i + 2] = MatrixAPI::Determinant(MatrixAPI::Load(a[i + 2]));
			r[i + 3] = MatrixAPI::Determinant(MatrixAPI::Load(a[i + 3]));
		}
		for (; i < count; ++i)
		{
			r[i] = MatrixAPI::Determinant(MatrixAPI::Load(a[i]));
		}
	}

	NU_FORCEINLINE void Add(Matrix2x2* NU_RESTRICT r, const Matrix2x2* NU_RESTRICT a, const Matrix2x2* NU_RESTRICT b, size_t count) noexcept
	{
		Add(reinterpret_cast<Mat2Storage*>(r), reinterpret_cast<const Mat2Storage*>(a), reinterpret_cast<const Mat2Storage*>(b), count);
	}

	NU_FORCEINLINE void Sub(Matrix2x2* NU_RESTRICT r, const Matrix2x2* NU_RESTRICT a, const Matrix2x2* NU_RESTRICT b, size_t count) noexcept
	{
		Sub(reinterpret_cast<Mat2Storage*>(r), reinterpret_cast<const Mat2Storage*>(a), reinterpret_cast<const Mat2Storage*>(b), count);
	}

	NU_FORCEINLINE void Mul(Matrix2x2* NU_RESTRICT r, const Matrix2x2* NU_RESTRICT a, const Matrix2x2* NU_RESTRICT b, size_t count) noexcept
	{
		Mul(reinterpret_cast<Mat2Storage*>(r), reinterpret_cast<const Mat2Storage*>(a), reinterpret_cast<const Mat2Storage*>(b), count);
	}

	NU_FORCEINLINE void Transpose(Matrix2x2* NU_RESTRICT r, const Matrix2x2* NU_RESTRICT a, size_t count) noexcept
	{
		Transpose(reinterpret_cast<Mat2Storage*>(r), reinterpret_cast<const Mat2Storage*>(a), count);
	}

	NU_FORCEINLINE void Inverse(Matrix2x2* NU_RESTRICT r, const Matrix2x2* NU_RESTRICT a, size_t count) noexcept
	{
		Inverse(reinterpret_cast<Mat2Storage*>(r), reinterpret_cast<const Mat2Storage*>(a), count);
	}

	NU_FORCEINLINE void Determinant(float* NU_RESTRICT r, const Matrix2x2* NU_RESTRICT a, size_t count) noexcept
	{
		Determinant(r, reinterpret_cast<const Mat2Storage*>(a), count);
	}

	// =============================================================
	// Mat3Storage Operations
	// =============================================================

	NU_FORCEINLINE void Add(Mat3Storage* NU_RESTRICT r, const Mat3Storage* NU_RESTRICT a, const Mat3Storage* NU_RESTRICT b, size_t count) noexcept
	{
		Detail::Batch::ProcessFlatFloatsBinary(
			reinterpret_cast<float*>(r),
			reinterpret_cast<const float*>(a),
			reinterpret_cast<const float*>(b),
			count * 9,
			MatImpl::VecAddOp{},
			MatImpl::VecLoadOp{},
			MatImpl::VecStoreOp{}
		);
	}

	NU_FORCEINLINE void Sub(Mat3Storage* NU_RESTRICT r, const Mat3Storage* NU_RESTRICT a, const Mat3Storage* NU_RESTRICT b, size_t count) noexcept
	{
		Detail::Batch::ProcessFlatFloatsBinary(
			reinterpret_cast<float*>(r),
			reinterpret_cast<const float*>(a),
			reinterpret_cast<const float*>(b),
			count * 9,
			MatImpl::VecSubOp{},
			MatImpl::VecLoadOp{},
			MatImpl::VecStoreOp{}
		);
	}

	NU_FORCEINLINE void Mul(Mat3Storage* NU_RESTRICT r, const Mat3Storage* NU_RESTRICT a, const Mat3Storage* NU_RESTRICT b, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopBinary(r, a, b, count, MatImpl::MulOp{}, MatImpl::LoadOp{}, MatImpl::StoreOp{});
	}

	NU_FORCEINLINE void Transpose(Mat3Storage* NU_RESTRICT r, const Mat3Storage* NU_RESTRICT a, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, MatImpl::TransposeOp{}, MatImpl::LoadOp{}, MatImpl::StoreOp{});
	}

	NU_FORCEINLINE void Inverse(Mat3Storage* NU_RESTRICT r, const Mat3Storage* NU_RESTRICT a, size_t count) noexcept
	{
		Detail::Batch::ProcessLoopUnary(r, a, count, MatImpl::InverseOp{}, MatImpl::LoadOp{}, MatImpl::StoreOp{});
	}

	NU_FORCEINLINE void Determinant(float* NU_RESTRICT r, const Mat3Storage* NU_RESTRICT a, size_t count) noexcept
	{
		size_t i = 0;
		for (; i + 3 < count; i += 4)
		{
			r[i]     = MatrixAPI::Determinant(MatrixAPI::Load(a[i]));
			r[i + 1] = MatrixAPI::Determinant(MatrixAPI::Load(a[i + 1]));
			r[i + 2] = MatrixAPI::Determinant(MatrixAPI::Load(a[i + 2]));
			r[i + 3] = MatrixAPI::Determinant(MatrixAPI::Load(a[i + 3]));
		}
		for (; i < count; ++i)
		{
			r[i] = MatrixAPI::Determinant(MatrixAPI::Load(a[i]));
		}
	}
} // namespace NuMath::Batch

