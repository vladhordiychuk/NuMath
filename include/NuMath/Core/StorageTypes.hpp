// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Core/Common.hpp>

#include <array>

namespace NuMath
{
	/**
	 * @brief Four-component vector storage.
	 */
	struct alignas(16) Vec4Storage
	{
		float x; ///< X component.
		float y; ///< Y component.
		float z; ///< Z component.
		float w; ///< W component.
	};

	static_assert(sizeof(Vec4Storage) == 16, "Vec4Storage must be exactly 16 bytes");
	static_assert(alignof(Vec4Storage) == 16, "Vec4Storage alignment must be 16 bytes");

	/**
	 * @brief Three-component vector storage (compact 12 bytes).
	 */
	struct alignas(4) Vec3Storage
	{
		float x; ///< X component.
		float y; ///< Y component.
		float z; ///< Z component.
	};

	static_assert(sizeof(Vec3Storage) == 12, "Vec3Storage must be exactly 12 bytes");
	static_assert(alignof(Vec3Storage) == 4, "Vec3Storage alignment must be 4 bytes");

	/**
	 * @brief Two-component vector storage (compact 8 bytes).
	 */
	struct alignas(4) Vec2Storage
	{
		float x; ///< X component.
		float y; ///< Y component.
	};

	static_assert(sizeof(Vec2Storage) == 8, "Vec2Storage must be exactly 8 bytes");
	static_assert(alignof(Vec2Storage) == 4, "Vec2Storage alignment must be 4 bytes");

	/**
	 * @brief Quaternion storage.
	 */
	struct alignas(16) QuatStorage
	{
		float x; ///< X component.
		float y; ///< Y component.
		float z; ///< Z component.
		float w; ///< W component.
	};

	/**
	 * @brief RGBA color storage.
	 */
	struct alignas(16) ColorStorage
	{
		float r; ///< Red channel.
		float g; ///< Green channel.
		float b; ///< Blue channel.
		float a; ///< Alpha channel.
	};

	/**
	 * @brief 4x4 matrix storage (column-major).
	 */
	struct alignas(16) Mat4Storage
	{
		Vec4Storage cols[4]; ///< Matrix columns (column-major).
	};

	/**
	 * @brief 3x3 matrix storage (column-major).
	 */
	struct Mat3Storage
	{
		Vec3Storage cols[3]; ///< Matrix columns (column-major).
	};

	static_assert(sizeof(Mat3Storage) == 36, "Mat3Storage must be exactly 36 bytes");
	static_assert(alignof(Mat3Storage) == 4, "Mat3Storage alignment must be 4 bytes");

	/**
	 * @brief 2x2 matrix storage (column-major).
	 */
	struct Mat2Storage
	{
		Vec2Storage cols[2]; ///< Matrix columns (column-major).
	};

	static_assert(sizeof(Mat2Storage) == 16, "Mat2Storage must be exactly 16 bytes");
	static_assert(alignof(Mat2Storage) == 4, "Mat2Storage alignment must be 4 bytes");

	/**
	 * @brief Read-only Structure-of-Arrays view.
	 *
	 * @tparam N Number of component streams.
	 */
	template <size_t N>
	struct SoAViewConst
	{
		/// Number of component streams in this view.
		static constexpr size_t Size = N;

		/// Pointers to read-only contiguous component arrays.
		std::array<const float* NU_RESTRICT, N> streams{};

		/// Returns the X component stream pointer.
		[[nodiscard]] NU_FORCEINLINE const float* X() const noexcept
		{
			static_assert(N >= 1, "SoAView must contain at least one stream to access X().");

			return streams[0];
		}

		/// Returns the Y component stream pointer.
		[[nodiscard]] NU_FORCEINLINE const float* Y() const noexcept
		{
			static_assert(N >= 2, "SoAView must contain at least two streams to access Y().");

			return streams[1];
		}

		/// Returns the Z component stream pointer.
		[[nodiscard]] NU_FORCEINLINE const float* Z() const noexcept
		{
			static_assert(N >= 3, "SoAView must contain at least three streams to access Z().");

			return streams[2];
		}

		/// Returns the W component stream pointer.
		[[nodiscard]] NU_FORCEINLINE const float* W() const noexcept
		{
			static_assert(N >= 4, "SoAView must contain at least four streams to access W().");

			return streams[3];
		}

		/// Returns the read-only component stream at the given index.
		[[nodiscard]] NU_FORCEINLINE const float* operator[](size_t index) const noexcept
		{
			NU_MATH_ASSERT(index < N, "SoAView stream index out of bounds.");
			return streams[index];
		}
	};

	/**
	 * @brief Mutable Structure-of-Arrays view.
	 *
	 * @tparam N Number of component streams.
	 */
	template <size_t N>
	struct SoAView
	{
		/// Number of component streams in this view.
		static constexpr size_t Size = N;

		/// Pointers to mutable contiguous component arrays.
		std::array<float* NU_RESTRICT, N> streams{};

		/// Returns the mutable X component stream pointer.
		[[nodiscard]] NU_FORCEINLINE float* X() const noexcept
		{
			static_assert(N >= 1, "SoAView must contain at least one stream to access X().");

			return streams[0];
		}

		/// Returns the mutable Y component stream pointer.
		[[nodiscard]] NU_FORCEINLINE float* Y() const noexcept
		{
			static_assert(N >= 2, "SoAView must contain at least two streams to access Y().");

			return streams[1];
		}

		/// Returns the mutable Z component stream pointer.
		[[nodiscard]] NU_FORCEINLINE float* Z() const noexcept
		{
			static_assert(N >= 3, "SoAView must contain at least three streams to access Z().");

			return streams[2];
		}

		/// Returns the mutable W component stream pointer.
		[[nodiscard]] NU_FORCEINLINE float* W() const noexcept
		{
			static_assert(N >= 4, "SoAView must contain at least four streams to access W().");

			return streams[3];
		}

		/// Returns the mutable component stream at the given index.
		[[nodiscard]] NU_FORCEINLINE float* operator[](size_t index) noexcept
		{
			NU_MATH_ASSERT(index < N, "SoAView stream index out of bounds.");
			return streams[index];
		}

		/// Returns the read-only component stream at the given index.
		[[nodiscard]] NU_FORCEINLINE const float* operator[](size_t index) const noexcept
		{
			NU_MATH_ASSERT(index < N, "SoAView stream index out of bounds.");
			return streams[index];
		}

		/// Converts this mutable view to a read-only SoAViewConst.
		[[nodiscard]] explicit operator SoAViewConst<N>() const noexcept
		{
			SoAViewConst<N> result{};

			for (size_t i = 0; i < N; ++i)
			{
				result.streams[i] = streams[i];
			}

			return result;
		}
	};

	using SoAVec4 = SoAView<4>;
	using SoAVec3 = SoAView<3>;
	using SoAVec2 = SoAView<2>;

	using SoAVec4Const = SoAViewConst<4>;
	using SoAVec3Const = SoAViewConst<3>;
	using SoAVec2Const = SoAViewConst<2>;

	using SoAMat4 = SoAView<16>;
	using SoAMat3 = SoAView<9>;
	using SoAMat2 = SoAView<4>;

	using SoAMat4Const = SoAViewConst<16>;
	using SoAMat3Const = SoAViewConst<9>;
	using SoAMat2Const = SoAViewConst<4>;

} // namespace NuMath
