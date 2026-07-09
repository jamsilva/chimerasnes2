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
	#pragma intrinsic(_BitScanForward64)

	#define SAME_ENDIANNESS_AS_SNES 1
	#define SWAP16                  _byteswap_ushort
	#define SWAP32                  _byteswap_ulong

	#define BINARY_LOG(v)           \
		unsigned long    index;     \
		_BitScanReverse(&index, v); \
		return (uint8_t) index

	static inline uint8_t FindFirstSetBit(uint64_t v)
	{
		unsigned long index;
		_BitScanForward64(&index, v);
		return (uint8_t) index;
	}
#else
	#define SAME_ENDIANNESS_AS_SNES (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
	#define SWAP16                   __builtin_bswap16
	#define SWAP32                   __builtin_bswap32

	#define BINARY_LOG(v) \
		return (uint8_t) ((sizeof(unsigned int) << 3) - (uint8_t) __builtin_clz(v) - 1u)

	static inline uint8_t FindFirstSetBit(uint64_t v)
	{
		return (uint8_t) __builtin_ctzll(v);
	}
#endif

#if __STDC_VERSION__ >= 202000L
	#define fallthrough() [[fallthrough]]
#elif defined(_MSC_VER)
	#define fallthrough() /* fall through */
	#define unreachable() __assume(false)
#else
	#define fallthrough() __attribute__((fallthrough))
	#define unreachable() __builtin_unreachable()
#endif

#if SAME_ENDIANNESS_AS_SNES
	#define ENDIAN_DECL4(a, b, c, d) a, b, c, d
	#define ENDIAN_DECL2(a, b)       a, b
	#define SNES(bits, v)            v
	#define SNES_SWAPPED(bits, v)    Swap##bits##u(v)
#else
	#define ENDIAN_DECL4(a, b, c, d) d, c, b, a
	#define ENDIAN_DECL2(a, b)       b, a
	#define SNES(bits, v)            Swap##bits##u(v)
	#define SNES_SWAPPED(bits, v)    v
#endif

#define CONCAT_(a, b) a##b
#define CONCAT(a, b)  CONCAT_(a, b)

#define BITS(n, name)                      uint8_t name : n
#define BIT(name)                          bool    name : 1
#define BIT_ARRAY(bits, name)              uint##bits##_t name
#define BIT_AT(index)                      (((uint64_t) 1) << (index))
#define SET_VALUE_OF_BITS(var, cond, bits) ((cond) ? ((var) |= (bits)) : ((var) &= ~(bits)))

#define ABS_DECL(bits)                                         \
	static inline uint##bits##_t Abs##bits##s(int##bits##_t v) \
	{                                                          \
		return (uint##bits##_t) (v < 0 ? -v : v);              \
	}

#define SIGN_DECL(bits)                                        \
	static inline int##bits##_t Sign##bits##s(int##bits##_t v) \
	{                                                          \
		return (int##bits##_t) (v < 0 ? -1 : 1);               \
	}

#define MAX_DECL(bits, suffix, prefix)                                                                      \
	static inline prefix##int##bits##_t Max##bits##suffix(prefix##int##bits##_t a, prefix##int##bits##_t b) \
	{                                                                                                       \
		return a > b ? a : b;                                                                               \
	}

#define MIN_DECL(bits, suffix, prefix)                                                                      \
	static inline prefix##int##bits##_t Min##bits##suffix(prefix##int##bits##_t a, prefix##int##bits##_t b) \
	{                                                                                                       \
		return a < b ? a : b;                                                                               \
	}

#define SHIFT_LEFT_DECL(bits, castBits)                                            \
	static inline int##bits##_t ShiftLeft##bits##s(int##bits##_t v, uint8_t shift) \
	{                                                                              \
		return (int##bits##_t) (((uint##castBits##_t) v) << shift);                \
	}

#define SHIFT_RIGHT_DECL(bits)                                                                                                    \
	static inline int##bits##_t ShiftRight##bits##s(int##bits##_t v, uint8_t shift)                                               \
	{                                                                                                                             \
		return (v < 0 ? ~((int##bits##_t) (((uint##bits##_t) (~v)) >> shift)) : (int##bits##_t) (((uint##bits##_t) v) >> shift)); \
	}

#define SWAP_DECL(bits, tbits)                                     \
	static inline uint##tbits##_t Swap##bits##u(uint##tbits##_t v) \
	{                                                              \
		return SWAP##tbits(v << (tbits - bits));                   \
	}

#define BINARY_LOG_DECL(bits)                                  \
	static inline uint8_t BinaryLog##bits##u(uint##bits##_t v) \
	{                                                          \
		BINARY_LOG(v);                                         \
	}

#define SNES_DECL(bits, tbits)                                     \
	static inline uint##tbits##_t SNES##bits##u(uint##tbits##_t v) \
	{                                                              \
		return SNES(bits, v);                                      \
	}

#define SNES_SWAPPED_DECL(bits, tbits)                                    \
	static inline uint##tbits##_t SNESSwapped##bits##u(uint##tbits##_t v) \
	{                                                                     \
		return SNES_SWAPPED(bits, v);                                     \
	}

#define CLAMP_DECL(bits, tbits, bottom, top)                    \
	static inline int##tbits##_t Clamp##bits##s(int32_t v)      \
	{                                                           \
		return (int##tbits##_t) Min32s(top, Max32s(bottom, v)); \
	}

#define READ_DECL(bits, tbits, suffix)                                   \
	static inline uint##tbits##_t Read##suffix##bits##u(const void* mem) \
	{                                                                    \
		uint##tbits##_t v;                                               \
		memcpy(&v, mem, bits >> 3);                                      \
		return SNES##suffix##bits##u(v);                                 \
	}                                                                    \
	                                                                     \
	static inline int##tbits##_t Read##suffix##bits##s(const void* mem)  \
	{                                                                    \
		return (int##tbits##_t) Read##suffix##bits##u(mem);              \
	}

#define WRITE_DECL(bits, tbits, suffix)                                     \
	static inline void Write##suffix##bits##u(void* mem, uint##tbits##_t v) \
	{                                                                       \
		v = SNES##suffix##bits##u(v);                                       \
		memcpy(mem, &v, bits >> 3);                                         \
	}                                                                       \
	                                                                        \
	static inline void Write##suffix##bits##s(void* mem, int##tbits##_t v)  \
	{                                                                       \
		Write##suffix##bits##u(mem, (uint##tbits##_t) v);                   \
	}

#define SIGN_EXTEND_DECL(bits, suffix, prefix)                \
	static inline int32_t SignExtend##bits##suffix(int32_t v) \
	{                                                         \
		return (int32_t) ((prefix##int##bits##_t) v);         \
	}

ABS_DECL(          8)
ABS_DECL(         16)
ABS_DECL(         32)
SIGN_DECL(         8)
SIGN_DECL(        16)
SIGN_DECL(        32)
MAX_DECL(          8, u, u)
MAX_DECL(          8, s,)
MAX_DECL(         16, u, u)
MAX_DECL(         16, s,)
MAX_DECL(         32, u, u)
MAX_DECL(         32, s,)
MIN_DECL(          8, u, u)
MIN_DECL(          8, s,)
MIN_DECL(         16, u, u)
MIN_DECL(         16, s,)
MIN_DECL(         32, u, u)
MIN_DECL(         32, s,)
SHIFT_LEFT_DECL(   8, 16)
SHIFT_LEFT_DECL(  16, 32)
SHIFT_LEFT_DECL(  32, 64)
SHIFT_RIGHT_DECL(  8)
SHIFT_RIGHT_DECL( 16)
SHIFT_RIGHT_DECL( 32)
SWAP_DECL(        16, 16)
SWAP_DECL(        24, 32)
SWAP_DECL(        32, 32)
BINARY_LOG_DECL(   8)
BINARY_LOG_DECL(  16)
BINARY_LOG_DECL(  32)
SNES_DECL(        16, 16)
SNES_DECL(        24, 32)
SNES_DECL(        32, 32)
SNES_SWAPPED_DECL(16, 16)
SNES_SWAPPED_DECL(24, 32)
SNES_SWAPPED_DECL(32, 32)
CLAMP_DECL(        8,  8,     -128,     127)
CLAMP_DECL(       16, 16,   -32768,   32767)
CLAMP_DECL(       24, 32, -8388608, 8388607)
READ_DECL(        16, 16,)
READ_DECL(        16, 16, Swapped)
READ_DECL(        24, 32,)
READ_DECL(        24, 32, Swapped)
READ_DECL(        32, 32,)
READ_DECL(        32, 32, Swapped)
WRITE_DECL(       16, 16,)
WRITE_DECL(       16, 16, Swapped)
WRITE_DECL(       24, 32,)
WRITE_DECL(       24, 32, Swapped)
WRITE_DECL(       32, 32,)
WRITE_DECL(       32, 32, Swapped)
SIGN_EXTEND_DECL(  8, u, u)
SIGN_EXTEND_DECL(  8, s,)
SIGN_EXTEND_DECL( 16, u, u)
SIGN_EXTEND_DECL( 16, s,)

static inline int32_t SignExtend24u(int32_t v)
{
	return (int32_t) (((uint32_t) v) & 0xffffff);
}

static inline int32_t SignExtend24s(int32_t v)
{
	uint32_t tmp = (((uint32_t) v) & 0xffffff);
	tmp |= (tmp & 0x800000) ? 0xff000000 : 0;
	return (int32_t) tmp;
}

#undef ABS_DECL
#undef SIGN_DECL
#undef MAX_DECL
#undef MIN_DECL
#undef SHIFT_LEFT_DECL
#undef SHIFT_RIGHT_DECL
#undef SWAP16
#undef SWAP32
#undef SWAP_DECL
#undef BINARY_LOG
#undef BINARY_LOG_DECL
#undef SNES
#undef SNES_SWAPPED
#undef SNES_DECL
#undef SNES_SWAPPED_DECL
#undef CLAMP_DECL
#undef READ_DECL
#undef WRITE_DECL
#undef SIGN_EXTEND_DECL
