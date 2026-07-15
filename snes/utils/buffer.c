#include "utils/buffer.h"

size_t Uint32ToDec(uint32_t v, char* out)
{
    uint32_t n;
    uint8_t i;

    if (v == 0)
    {
        memcpy(out, "0", 2);
        return 1;
    }

    for (i = 0, n = v; n > 0; i++) /* Write digits, lowest to highest */
    {
        uint32_t q = (uint32_t) ((n * 0xCCCCCCCDULL) >> 35); /* Fast / 10 (Lemire et al) */
        out[i] = '0' + (uint8_t) (n - q * 10);               /* Fast % 10 (Lemire et al) */
        n = q;
    }

    out[i] = '\0';
    char* left = out;
    char* right = out + i - 1;

    while (left < right) /* Reverse the digits we wrote */
    {
        char tmp = *left;
        *left++ = *right;
        *right-- = tmp;
    }

    return i;
}

size_t Uint32ToHex(uint32_t v, char* out)
{
    static const char hexLUT[] = "0123456789ABCDEF";
    uint32_t swapped = Swap32u(v);
    char* p = out;
    uint8_t i;

    if (v == 0)
    {
        memcpy(p, "00", 3);
        return 2;
    }

    for (i = 0; i < 4; i++)
    {
        uint8_t byte = swapped & 0xff;
        swapped >>= 8;

        if (byte == 0)
            continue;

        *p++ = hexLUT[byte >> 4];
        *p++ = hexLUT[byte & 0xf];
    }

    *p = '\0';
    return p - out;
}
