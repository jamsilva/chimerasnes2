#pragma once
/* This header is intended to be included by everything else and defines useful/commonly-used stuff */

#include <stddef.h>  /* size_t */
#include <stdint.h>  /* (u)intN_t, intptr_t */
#include <stdbool.h> /* bool */
#include <stdlib.h>  /* malloc/free everywhere and _byteswap_ushort/_byteswap_ulong on Windows */
#include <string.h>  /* memset, memcpy, etc. are commonly used */

#ifdef _MSC_VER
	#include <intrin.h>
	#pragma intrinsic(_BitScanReverse)
	#define typeof(x) __typeof__(x)
#endif

#define BITS(n, name)                      uint8_t name : n
#define BIT(name)                          bool    name : 1
#define BIT_ARRAY(bits, name)              uint##bits##_t name
#define BIT_AT(index)                      (1 << (index))
#define SET_VALUE_OF_BITS(var, cond, bits) ((cond) ? ((var) |= (bits)) : ((var) &= ~(bits)))

#define CONCAT_(a, b) a##b
#define CONCAT(a, b)  CONCAT_(a, b)

#ifdef __BYTE_ORDER__
	#define SAME_ENDIANNESS_AS_SNES (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
#else
	#define SAME_ENDIANNESS_AS_SNES (1)

	#ifndef _WIN32
		#warning "Can't detect endianness for your platform - add correct SAME_ENDIANNESS_AS_SNES to utils/base.h! Assumming that your target is little endian..."
	#endif
#endif

#if SAME_ENDIANNESS_AS_SNES
	#define ENDIAN_DECL4(a, b, c, d) a, b, c, d
	#define ENDIAN_DECL2(a, b)       a, b
#else
	#define ENDIAN_DECL4(a, b, c, d) d, c, b, a
	#define ENDIAN_DECL2(a, b)       b, a
#endif

#define ABS(v)    ((v) <  0  ? -(v) : (v))
#define SIGN(v)   ((v) <  0  ? -(1) : (1))
#define MAX(a, b) ((a) > (b) ?  (a) : (b))
#define MIN(a, b) ((a) < (b) ?  (a) : (b))

#define SIGNED_SHIFT_LEFT(v, s)  ((typeof(v)) (((uint64_t) (v)) << (s)))
#define SIGNED_SHIFT_RIGHT(v, s) (((v) < 0) ? ~((~(v)) >> (s)) : (v) >> (s))

static inline uint8_t LeadingZeros16u(uint16_t v)
{
#if defined(__GNUC__) || defined(__clang__)
	return (uint8_t) (__builtin_clz(v) - 8 * (sizeof(unsigned int) - sizeof(uint16_t)));
#elif defined(_MSC_VER)
	unsigned long index;
	_BitScanReverse(&index, v);
	return (uint8_t) (15 - index);
#else
	uint8_t  nth;
	uint16_t bit;

	for (nth = 0, bit = 1 << 15; nth++, bit >>= 1)
		if (v & bit)
			return nth;

	return 0;
#endif
}

static inline uint16_t Swap16u(uint16_t v)
{
#if defined(__GNUC__) || defined(__clang__)
	return __builtin_bswap16(v);
#elif defined(_WIN32)
	return _byteswap_ushort(v);
#else
	return ((v << 8) & 0xff00) | (v & 0xff);
#endif
}

static inline uint32_t Swap32u(uint32_t v)
{
#if defined(__GNUC__) || defined(__clang__)
	return __builtin_bswap32(v);
#elif defined(_WIN32)
	return _byteswap_ulong(v);
#else
	return ((v << 24) & 0xff000000) | ((v << 16) & 0xff0000) | ((v << 8) & 0xff00) | (v & 0xff);
#endif
}

static inline uint16_t SNES16u(uint16_t v)
{
#if SAME_ENDIANNESS_AS_SNES
	return         v;
#else
	return Swap16u(v);
#endif
}

static inline uint16_t SNESSwapped16u(uint16_t v)
{
#if SAME_ENDIANNESS_AS_SNES
	return Swap16u(v);
#else
	return         v;
#endif
}

static inline uint32_t SNES32u(uint32_t v)
{
#if SAME_ENDIANNESS_AS_SNES
	return         v;
#else
	return Swap32u(v);
#endif
}

static inline uint16_t Read16u(void* mem)
{
	uint16_t v;
	memcpy(&v, mem, 2);
	return SNES16u(v);
}

static inline uint16_t ReadSwapped16u(void* mem)
{
	uint16_t v;
	memcpy(&v, mem, 2);
	return SNESSwapped16u(v);
}

static inline int16_t Read16s(void* mem)
{
	return (int16_t) Read16u(mem);
}

static inline int16_t ReadSwapped16s(void* mem)
{
	return (int16_t) ReadSwapped16u(mem);
}

static inline uint32_t Read32u(void* mem)
{
	uint32_t v;
	memcpy(&v, mem, 4);
	return SNES32u(v);
}

static inline int32_t Read32s(void* mem)
{
	return (int32_t) Read32u(mem);
}

static inline uint32_t Read24u(void* mem)
{
	uint32_t v = 0;
	memcpy(&v, mem, 3);
	return SNES32u(v);
}

static inline int32_t Read24s(void* mem)
{
	return (int32_t) Read24u(mem);
}

static inline void Write16u(void* mem, uint16_t v)
{
	v = SNES16u(v);
	memcpy(mem, &v, 2);
}

static inline void Write16s(void* mem, int16_t v)
{
	Write16u(mem, (uint16_t) v);
}

static inline void Write32u(void* mem, uint32_t v)
{
	v = SNES32u(v);
	memcpy(mem, &v, 4);
}

static inline void Write32s(void* mem, int32_t v)
{
	Write32u(mem, (uint32_t) v);
}

static inline void Write24u(void* mem, uint32_t v)
{
	v = SNES32u(v);
	memcpy(mem, &v, 3);
}

static inline void Write24s(void* mem, int32_t v)
{
	Write24u(mem, (uint32_t) v);
}

static inline int8_t Clamp8s(int32_t x)
{
	if (x > INT8_MAX)
		return INT8_MAX;

	if (x < INT8_MIN)
		return INT8_MIN;

	return (int8_t) x;
}

static inline int16_t Clamp16s(int32_t x)
{
	if (x > INT16_MAX)
		return INT16_MAX;

	if (x < INT16_MIN)
		return INT16_MIN;

	return (int16_t) x;
}

static inline int32_t SignExtend8s(int32_t v)
{
	return (int32_t) ((int8_t) v);
}

static inline int32_t SignExtend16s(int32_t v)
{
	return (int32_t) ((int16_t) v);
}

static inline int32_t SignExtend8u(int32_t v)
{
	return (int32_t) ((uint8_t) v);
}

static inline int32_t SignExtend16u(int32_t v)
{
	return (int32_t) ((uint16_t) v);
}
