// Copyright (c) 2026 Vladyslav Hordiychuk
// All rights reserved.
// Unauthorized copying or use of this file is strictly prohibited.

#pragma once

#include <cstdint>
#include <cstddef>
#include <limits>
#include <cstdlib>
#include <cstdio>

// ------------------------------------------------------------------------
// Compiler specific attributes
// ------------------------------------------------------------------------

#if defined(_MSC_VER)
	#define NU_FORCEINLINE __forceinline
	#define NU_NO_INLINE __declspec(noinline)
	#define NU_RESTRICT __restrict
	#define NU_DEPRECATED(msg) __declspec(deprecated(msg))
	#define NU_DEBUG_BREAK() __debugbreak()
	#define NU_NORETURN __declspec(noreturn)
	#define NU_VECTORCALL __vectorcall
#elif defined(__clang__)
	#define NU_FORCEINLINE inline __attribute__((always_inline))
	#define NU_NO_INLINE __attribute__((noinline))
	#define NU_RESTRICT __restrict__
	#define NU_DEPRECATED(msg) __attribute__((deprecated(msg)))
	#define NU_DEBUG_BREAK() __builtin_trap()
	#define NU_NORETURN __attribute__((noreturn))
	#define NU_VECTORCALL
#elif defined(__GNUC__)
	#define NU_FORCEINLINE inline __attribute__((always_inline))
	#define NU_NO_INLINE __attribute__((noinline))
	#define NU_RESTRICT __restrict__
	#define NU_DEPRECATED(msg) __attribute__((deprecated(msg)))
	#define NU_DEBUG_BREAK() __builtin_trap()
	#define NU_NORETURN __attribute__((noreturn))
	#define NU_VECTORCALL
#else
	#define NU_FORCEINLINE inline
	#define NU_NO_INLINE
	#define NU_RESTRICT
	#define NU_DEPRECATED(msg)
	#define NU_DEBUG_BREAK()
	#define NU_NORETURN
	#define NU_VECTORCALL
#endif

// ------------------------------------------------------------------------
// SIMD Backend Selection (NU_USE_*)
// ------------------------------------------------------------------------
#if defined(__ARM_NEON) || defined(__aarch64__)
	#include <arm_neon.h>
	#define NU_USE_NEON 1
#elif defined(__AVX__) || defined(__AVX2__) || defined(_M_AVX) || defined(_M_AVX2)
	#include <immintrin.h>
	#define NU_USE_AVX 1
	#define NU_USE_SSE 1
#elif defined(__SSE2__) || defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2)
	#include <immintrin.h>
	#define NU_USE_SSE 1

#endif

// ------------------------------------------------------------------------
// SIMD Feature Detection (NU_HAS_*)
// ------------------------------------------------------------------------

#ifndef NU_HAS_SSE41
	#if defined(__SSE4_1__) || defined(__AVX__) || defined(_M_AVX) || defined(__AVX2__) || defined(_M_AVX2) || (defined(_MSC_VER) && defined(_M_X64))
		#define NU_HAS_SSE41 1
	#else
		#define NU_HAS_SSE41 0
	#endif
#endif

#ifndef NU_HAS_AVX
	#if defined(__AVX__) || defined(_M_AVX) || defined(__AVX2__) || defined(_M_AVX2)
		#define NU_HAS_AVX 1
	#else
		#define NU_HAS_AVX 0
	#endif
#endif

#ifndef NU_HAS_AVX2
	#if defined(__AVX2__) || defined(_M_AVX2)
		#define NU_HAS_AVX2 1
	#else
		#define NU_HAS_AVX2 0
	#endif
#endif

#ifndef NU_HAS_FMA
	#if defined(__FMA__) || (defined(_MSC_VER) && (defined(__AVX2__) || defined(_M_AVX2)))
		#define NU_HAS_FMA 1
	#else
		#define NU_HAS_FMA 0
	#endif
#endif

// ------------------------------------------------------------------------
// Assertions
// ------------------------------------------------------------------------

namespace NuMath::Detail
{
	/**
	 * @brief Reports a failed assertion and terminates the application.
	 *
	 * @param expression Assertion expression.
	 * @param message Optional diagnostic message.
	 * @param file Source file.
	 * @param line Source line.
	 *
	 * @note This function never returns.
	 */
	NU_NORETURN NU_FORCEINLINE void AssertHandler(const char* expression, const char* message, const char* file, int line) noexcept
	{
		std::fprintf(stderr,
			"=========================================\n"
			"        NuMath ASSERTION FAILED\n"
			"=========================================\n"
			"Expr:    %s\n"
			"Message: %s\n"
			"File:    %s\n"
			"Line:    %d\n"
			"=========================================\n",
			expression, message ? message : "N/A", file, line);
		NU_DEBUG_BREAK();
		std::abort();
	}

} // namespace NuMath::Detail

#if !defined(NDEBUG) || defined(NU_ENABLE_ASSERTS)
#define NU_MATH_ASSERT(expr, msg)                                               \
		do {                                                                    \
			if (!(expr))                                                        \
			{                                                                   \
				NuMath::Detail::AssertHandler(#expr, msg, __FILE__, __LINE__);  \
			}                                                                   \
		} while (0)
#else
#define NU_MATH_ASSERT(expr, msg) do { (void)sizeof(expr); } while(0)
#endif
