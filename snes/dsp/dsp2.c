#include "chisnes.h"
#include "dsp.h"
#include "memmap.h"

static void DSP2_Op01(void) /* convert bitmap to bitplane tile */
{
	/* Op01 size is always 32 bytes input and output. The hardware does strange things if you vary the size */
	const uint8_t* p1 = DSP.v._2.parameters;
	int32_t j;
	uint8_t* p2a = DSP.v._2.output;
	uint8_t* p2b = DSP.v._2.output + 16; /* halfway */

	for (j = 0; j < 8; j++) /* Process 8 blocks of 4 bytes each */
	{
		uint8_t c0 = *p1++;
		uint8_t c1 = *p1++;
		uint8_t c2 = *p1++;
		uint8_t c3 = *p1++;
		*p2a++ = (c0 & 0x10) << 3 | (c0 & 0x01) << 6 | (c1 & 0x10) << 1 | (c1 & 0x01) << 4 | (c2 & 0x10) >> 1 | (c2 & 0x01) << 2 | (c3 & 0x10) >> 3 | (c3 & 0x01);
		*p2a++ = (c0 & 0x20) << 2 | (c0 & 0x02) << 5 | (c1 & 0x20) | (c1 & 0x02) << 3 | (c2 & 0x20) >> 2 | (c2 & 0x02) << 1 | (c3 & 0x20) >> 4 | (c3 & 0x02) >> 1;
		*p2b++ = (c0 & 0x40) << 1 | (c0 & 0x04) << 4 | (c1 & 0x40) >> 1 | (c1 & 0x04) << 2 | (c2 & 0x40) >> 3 | (c2 & 0x04) | (c3 & 0x40) >> 5 | (c3 & 0x04) >> 2;
		*p2b++ = (c0 & 0x80) | (c0 & 0x08) << 3 | (c1 & 0x80) >> 2 | (c1 & 0x08) << 1 | (c2 & 0x80) >> 4 | (c2 & 0x08) >> 1 | (c3 & 0x80) >> 6 | (c3 & 0x08) >> 3;
	}
}

static void DSP2_Op05(void) /* replace bitmap using transparent color */
{
	/* Overlay bitmap with transparency.
	 * Input:
	 *   Bitmap 1:  i[0] <=> i[size-1]
	 *   Bitmap 2:  i[size] <=> i[2*size-1]
	 *
	 * Output:
	 *   Bitmap 3:  o[0] <=> o[size-1]
	 *
	 * Processing: Process all 4-bit pixels (nibbles) in the bitmap
	 *   if ( BM2_pixel == transparent_color )
	 *      pixelout = BM1_pixel
	 *   else
	 *      pixelout = BM2_pixel */

	/* The max size bitmap is limited to 255 because the size parameter is a byte
	 * I think size=0 is an error.  The behavior of the chip on size=0 is to
	 * return the last value written to DR if you read DR on Op05 with
	 * size = 0.  I don't think it's worth implementing this quirk unless it's
	 * proven necessary. */
	const uint8_t* p1 = DSP.v._2.parameters;
	const uint8_t* p2 = DSP.v._2.parameters + DSP.v._2.Op05Len;
	uint8_t* p3 = DSP.v._2.output;
	int32_t n;

	for (n = 0; n < DSP.v._2.Op05Len; n++)
	{
		uint8_t c1 = *p1++;
		uint8_t c2 = *p2++;
		uint8_t color = DSP.v._2.Op05Transparent & 0x0f;
		*p3++ = (((c2 >> 4) == color) ? c1 & 0xf0 : c2 & 0xf0) | (((c2 & 0x0f) == color) ? c1 & 0x0f : c2 & 0x0f);
	}
}

static void DSP2_Op0D(void) /* scale bitmap */
{
	int32_t i;

	for (i = 0; i < DSP.v._2.Op0DOutLen; i++) /* (Modified) Overload's algorithm */
	{
		int32_t j = i << 1;
		int32_t pixel_offset_low = QDIVL(int32_t, j * DSP.v._2.Op0DInLen, DSP.v._2.Op0DOutLen) >> 1;
		int32_t pixel_offset_high = QDIVL(int32_t, (j + 1) * DSP.v._2.Op0DInLen, DSP.v._2.Op0DOutLen) >> 1;
		uint8_t pixel_low = DSP.v._2.parameters[pixel_offset_low] >> 4;
		uint8_t pixel_high = DSP.v._2.parameters[pixel_offset_high] & 0x0f;
		DSP.v._2.output[i] = (pixel_low << 4) | pixel_high;
	}
}

void DSP2SetByte(uint8_t byte, uint16_t address)
{
	if ((address & 0xf000) != 0x6000 && (address < 0x8000 || address >= 0xc000))
		return;

	if (DSP.v._2.waiting4command)
	{
		DSP.v._2.command = byte;
		DSP.v._2.in_index = 0;
		DSP.v._2.waiting4command = false;

		switch (byte)
		{
			case 0x03:
			case 0x05:
			case 0x06:
				DSP.v._2.in_count = 1;
				break;
			case 0x0D:
				DSP.v._2.in_count = 2;
				break;
			case 0x09:
				DSP.v._2.in_count = 4;
				break;
			case 0x01:
				DSP.v._2.in_count = 32;
				break;
			default:
				DSP.v._2.in_count = 0;
				break;
		}
	}
	else
	{
		DSP.v._2.parameters[DSP.v._2.in_index] = byte;
		DSP.v._2.in_index++;
	}

	if (DSP.v._2.in_count != DSP.v._2.in_index)
		return;

	DSP.v._2.waiting4command = true;
	DSP.v._2.out_index = 0;

	switch (DSP.v._2.command)
	{
		case 0x01:
			DSP.v._2.out_count = 32;
			DSP2_Op01();
			break;
		case 0x03:
			DSP.v._2.Op05Transparent = DSP.v._2.parameters[0]; /* set transparent color */
			break;
		case 0x05:
			if (DSP.v._2.Op05HasLen)
			{
				DSP.v._2.Op05HasLen = false;
				DSP.v._2.out_count = DSP.v._2.Op05Len;
				DSP2_Op05();
			}
			else
			{
				DSP.v._2.Op05Len = DSP.v._2.parameters[0];
				DSP.v._2.in_index = 0;
				DSP.v._2.in_count = 2 * DSP.v._2.Op05Len;
				DSP.v._2.Op05HasLen = true;

				if (byte)
					DSP.v._2.waiting4command = false;
			}

			break;
		case 0x06:
			if (DSP.v._2.Op06HasLen)
			{
				int32_t i, j;
				DSP.v._2.Op06HasLen = false;
				DSP.v._2.out_count = DSP.v._2.Op06Len;

				for (i = 0, j = DSP.v._2.Op06Len - 1; i < DSP.v._2.Op06Len; i++, j--) /* Reverse bitmap. Input: size, bitmap */
					DSP.v._2.output[j] = (DSP.v._2.parameters[i] << 4) | (DSP.v._2.parameters[i] >> 4);
			}
			else
			{
				DSP.v._2.Op06Len = DSP.v._2.parameters[0];
				DSP.v._2.in_index = 0;
				DSP.v._2.in_count = DSP.v._2.Op06Len;
				DSP.v._2.Op06HasLen = true;

				if (byte)
					DSP.v._2.waiting4command = false;
			}

			break;
		case 0x09: /* Multiply */
			DSP.v._2.Op09Word1 = Read16u(DSP.v._2.parameters);
			DSP.v._2.Op09Word2 = Read16u(DSP.v._2.parameters + 2);
			DSP.v._2.out_count = 4;
			Write32u(DSP.v._2.output, DSP.v._2.Op09Word1 * DSP.v._2.Op09Word2);
			break;
		case 0x0D:
			if (DSP.v._2.Op0DHasLen)
			{
				DSP.v._2.Op0DHasLen = false;
				DSP.v._2.out_count = DSP.v._2.Op0DOutLen;
				DSP2_Op0D();
			}
			else
			{
				DSP.v._2.Op0DInLen = DSP.v._2.parameters[0];
				DSP.v._2.Op0DOutLen = DSP.v._2.parameters[1];
				DSP.v._2.in_index = 0;
				DSP.v._2.in_count = (DSP.v._2.Op0DInLen + 1) >> 1;
				DSP.v._2.Op0DHasLen = true;

				if (byte)
					DSP.v._2.waiting4command = false;
			}

			break;
		default:
			break;
	}
}

uint8_t DSP2GetByte(uint16_t address)
{
	uint8_t t;

	if ((address & 0xf000) != 0x6000 && (address < 0x8000 || address >= 0xc000))
		return 0x80;

	if (!DSP.v._2.out_count)
		return 0xff;

	t = (uint8_t) DSP.v._2.output[DSP.v._2.out_index];
	DSP.v._2.out_index++;

	if (DSP.v._2.out_count == DSP.v._2.out_index)
		DSP.v._2.out_count = 0;

	return t;
}
