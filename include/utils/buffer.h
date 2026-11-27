#pragma once

#include "utils/base.h"

#define SCAN(fsuffix, ssuffix, type)                                         \
	static inline size_t Scan##fsuffix(const char* str, int base, type* var) \
	{                                                                        \
		char* end;                                                           \
		*var = (type) strto##ssuffix(str, &end, base);                       \
		return (size_t) (end - str);                                         \
	}

SCAN(32u, ul, uint32_t)
SCAN(32s, l,  int32_t)

#undef SCAN

size_t Uint32ToDec(uint32_t v, char* out);
size_t Uint32ToHex(uint32_t v, char* out);

static inline size_t Int32ToDec(int32_t v, char* out)
{
	if (v >= 0)
		return Uint32ToDec((uint32_t) v, out);

	*out++ = '-';
	uint32_t u = ~v;
	return 1 + Uint32ToDec(u + 1, out); /* u + 1 = ~v + 1 = -v */
}

static inline size_t Int32ToHex(int32_t v, char* out)
{
	return Uint32ToHex((uint32_t) v, out);
}

#define Print32u(out, base, var) \
	(STATIC_ASSERT_EXPR((base) == 10 || (base) == 16), \
	(((base) == 10) ? Uint32ToDec : Uint32ToHex)((var), (out)))

#define Print32s(out, base, var) \
	(STATIC_ASSERT_EXPR((base) == 10 || (base) == 16), \
	(((base) == 10) ? Int32ToDec : Int32ToHex)((var), (out)))

static inline size_t PrintStrExactPlusNul(char* out, const char* str, size_t len)
{
	memcpy(out, str, len);
	out[len] = '\0';
	return len;
}

#define PrintStrLit(out, strlit) \
	PrintStrExactPlusNul(out, strlit, sizeof(strlit) - 1)

static inline size_t PrintStr(char* out, const char* str)
{
	return PrintStrExactPlusNul(out, str, strlen(str));
}

static inline size_t PrintStrN(char* out, const char* str, size_t buf_size)
{
	size_t len = strlen(str);

	if (len >= buf_size)
		len = buf_size - 1;

	return PrintStrExactPlusNul(out, str, len);
}

static inline size_t LPadded(char* out, char pad, size_t len, size_t print)
{
	if (print >= len)
		return len;

	size_t padLen = len - print;
	memmove(out + padLen, out, print + 1);
	memset(out, pad, padLen);
	return len;
}

static inline bool IsDigit(char c)
{
	return c >= '0' && c <= '9';
}

static inline bool IsXDigit(char c)
{
	return IsDigit(c)             ||
	(c >= 'a' && c <= 'f') ||
	(c >= 'A' && c <= 'F');
}

static inline bool IsAlpha(char c)
{
	return (c >= 'a' && c <= 'z') ||
	(c >= 'A' && c <= 'Z');
}

static inline bool IsAlNum(char c)
{
	return IsDigit(c) ||  IsAlpha(c);
}

static inline bool IsSpace(char c)
{
	return c == ' ' || c == '\t' || c == '\n';
}

static inline bool IsPrint(char c)
{
	return c >= ' ' && c <= '~';
}

static inline char ToUpper(char c)
{
	if (c >= 'a' && c <= 'z')
		return c - 'a' + 'A';

	return c;
}
