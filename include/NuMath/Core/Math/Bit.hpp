// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <NuMath/Core/Common.hpp>

#include <bit>
#include <concepts>
#include <cstdint>
#include <type_traits>

#if defined(_MSC_VER)
#include <cstdlib>
#endif

namespace NuMath
{
	/**
	 * @brief Checks whether a value is a power of two.
	 */
	template<std::unsigned_integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr bool IsPowerOfTwo(T value) noexcept
	{
		return std::has_single_bit(value);
	}

	/**
	 * @brief Returns the next power of two greater than or equal to the input.
	 */
	template<std::unsigned_integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr T NextPowerOfTwo(T value) noexcept
	{
		if (value <= 1)
		{
			return 1;
		}

		return std::bit_ceil(value);
	}

	/**
	 * @brief Returns the previous power of two less than or equal to the input.
	 */
	template<std::unsigned_integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr T PreviousPowerOfTwo(T value) noexcept
	{
		NU_MATH_ASSERT(value != 0, "PreviousPowerOfTwo: value must not be zero.");

		return std::bit_floor(value);
	}

	/**
	 * @brief Returns the number of bits required to represent the value.
	 */
	template<std::unsigned_integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr int BitWidth(T value) noexcept
	{
		return std::bit_width(value);
	}

	/**
	 * @brief Counts leading zero bits.
	 */
	template<std::unsigned_integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr int CountLeadingZeros(T value) noexcept
	{
		return std::countl_zero(value);
	}

	/**
	 * @brief Counts leading one bits.
	 */
	template<std::unsigned_integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr int CountLeadingOnes(T value) noexcept
	{
		return std::countl_one(value);
	}

	/**
	 * @brief Counts trailing zero bits.
	 */
	template<std::unsigned_integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr int CountTrailingZeros(T value) noexcept
	{
		return std::countr_zero(value);
	}

	/**
	 * @brief Counts trailing one bits.
	 */
	template<std::unsigned_integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr int CountTrailingOnes(T value) noexcept
	{
		return std::countr_one(value);
	}

	/**
	 * @brief Counts the number of bits set to one.
	 */
	template<std::unsigned_integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr int PopCount(T value) noexcept
	{
		return std::popcount(value);
	}

	/**
	 * @brief Rotates bits to the left.
	 */
	template<std::unsigned_integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr T RotateLeft(T value, int shift) noexcept
	{
		return std::rotl(value, shift);
	}

	/**
	 * @brief Rotates bits to the right.
	 */
	template<std::unsigned_integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr T RotateRight(T value, int shift) noexcept
	{
		return std::rotr(value, shift);
	}

	/**
	 * @brief Reverses the byte order of the value.
	 *
	 * Uses hardware byte-swap intrinsics at runtime (MSVC `_byteswap_*`, GCC/Clang `__builtin_bswap*`)
	 * and a portable bit-shifting fallback during `constexpr` evaluation.
	 */
	template<std::integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr T ByteSwap(T value) noexcept
	{
		if constexpr (sizeof(T) == 1)
		{
			return value;
		}
		else
		{
			using U = std::make_unsigned_t<T>;
			U uvalue = static_cast<U>(value);

			if (!std::is_constant_evaluated())
			{
#if defined(_MSC_VER)
				if constexpr (sizeof(T) == 2)
				{
					return static_cast<T>(_byteswap_ushort(static_cast<unsigned short>(uvalue)));
				}
				else if constexpr (sizeof(T) == 4)
				{
					return static_cast<T>(_byteswap_ulong(static_cast<unsigned long>(uvalue)));
				}
				else if constexpr (sizeof(T) == 8)
				{
					return static_cast<T>(_byteswap_uint64(static_cast<unsigned long long>(uvalue)));
				}
#elif defined(__GNUC__) || defined(__clang__)
				if constexpr (sizeof(T) == 2)
				{
					return static_cast<T>(__builtin_bswap16(static_cast<uint16_t>(uvalue)));
				}
				else if constexpr (sizeof(T) == 4)
				{
					return static_cast<T>(__builtin_bswap32(static_cast<uint32_t>(uvalue)));
				}
				else if constexpr (sizeof(T) == 8)
				{
					return static_cast<T>(__builtin_bswap64(static_cast<uint64_t>(uvalue)));
				}
#endif
			}

			U result = 0;

			for (size_t i = 0; i < sizeof(T); ++i)
			{
				result = static_cast<U>(result << 8) | static_cast<U>((uvalue >> (i * 8)) & 0xFFu);
			}

			return static_cast<T>(result);
		}
	}

	/**
	 * @brief Tests whether the specified bit is set.
	 */
	template<std::unsigned_integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr bool TestBit(T value, unsigned int bitIndex) noexcept
	{
		NU_MATH_ASSERT(bitIndex < sizeof(T) * 8, "TestBit: bit index out of range.");

		return (value & (T(1) << bitIndex)) != 0;
	}

	/**
	 * @brief Sets the specified bit.
	 */
	template<std::unsigned_integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr T SetBit(T value, unsigned int bitIndex) noexcept
	{
		NU_MATH_ASSERT(bitIndex < sizeof(T) * 8, "SetBit: bit index out of range.");

		return value | (T(1) << bitIndex);
	}

	/**
	 * @brief Clears the specified bit.
	 */
	template<std::unsigned_integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr T ClearBit(T value, unsigned int bitIndex) noexcept
	{
		NU_MATH_ASSERT(bitIndex < sizeof(T) * 8, "ClearBit: bit index out of range.");

		return value & ~(T(1) << bitIndex);
	}

	/**
	 * @brief Toggles the specified bit.
	 */
	template<std::unsigned_integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr T ToggleBit(T value, unsigned int bitIndex) noexcept
	{
		NU_MATH_ASSERT(bitIndex < sizeof(T) * 8, "ToggleBit: bit index out of range.");

		return value ^ (T(1) << bitIndex);
	}

	/**
	 * @brief Creates a bit mask containing the specified number of lower bits.
	 */
	template<std::unsigned_integral T>
	[[nodiscard]] NU_FORCEINLINE constexpr T BitMask(unsigned int bits) noexcept
	{
		NU_MATH_ASSERT(bits <= sizeof(T) * 8, "BitMask: invalid bit count.");

		if (bits == 0)
		{
			return 0;
		}

		if (bits == sizeof(T) * 8)
		{
			return ~T(0);
		}

		return (T(1) << bits) - 1;
	}

} // namespace NuMath
