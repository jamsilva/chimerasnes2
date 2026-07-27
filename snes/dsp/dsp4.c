#include "dsp.h"

#include "utils/math.h"

static const uint16_t div_lut[64] = /* Attention: This lookup table is not verified */
{0x0000, 0x8000, 0x4000, 0x2aaa, 0x2000, 0x1999, 0x1555, 0x1249,
 0x1000, 0x0e38, 0x0ccc, 0x0ba2, 0x0aaa, 0x09d8, 0x0924, 0x0888,
 0x0800, 0x0787, 0x071c, 0x06bc, 0x0666, 0x0618, 0x05d1, 0x0590,
 0x0555, 0x051e, 0x04ec, 0x04bd, 0x0492, 0x0469, 0x0444, 0x0421,
 0x0400, 0x03e0, 0x03c3, 0x03a8, 0x038e, 0x0375, 0x035e, 0x0348,
 0x0333, 0x031f, 0x030c, 0x02fa, 0x02e8, 0x02d8, 0x02c8, 0x02b9,
 0x02aa, 0x029c, 0x028f, 0x0282, 0x0276, 0x026a, 0x025e, 0x0253,
 0x0249, 0x023e, 0x0234, 0x022b, 0x0222, 0x0219, 0x0210, 0x0208};

static inline void DSP4ClearOut(void)
{
	DSP.v._4.out_count = 0;
	DSP.v._4.out_index = 0;
}

static inline void DSP4Write8s(int16_t word)
{
	Write16s(DSP.v._4.output + DSP.v._4.out_count, word & 0xff);
	DSP.v._4.out_count++;
}

static inline void DSP4Write16s(int16_t word)
{
	Write16s(DSP.v._4.output + DSP.v._4.out_count, word);
	DSP.v._4.out_count += 2;
}

static inline void DSP4Wait(uint8_t x) /* Used to wait for DSP I/O */
{
	DSP.v._4.in_index = 0;
	DSP.v._4.Logic = x;
}

static inline int32_t DSP4SignExtend8s(int32_t a) /* 1.7.8 -> 1.15.16 */
{
	return ShiftLeft32s(SignExtend16s(a),  8);
}

static inline int32_t DSP4SignExtend16s(int32_t a) /* 1.15.0 -> 1.15.16 */
{
	return ShiftLeft32s(SignExtend16s(a), 16);
}

static inline int16_t DSP4Read16s(void)
{
	int16_t out = Read16s(DSP.v._4.parameters + DSP.v._4.in_index);
	DSP.v._4.in_index += 2;
	return out;
}

static inline int32_t DSP4Read32s(void)
{
	int32_t out = Read32s(DSP.v._4.parameters + DSP.v._4.in_index);
	DSP.v._4.in_index += 4;
	return out;
}

static int16_t DSP4Inverse(int16_t value)
{
	/* saturate bounds */
	if (value < 0)
		value = 0;

	if (value > 63)
		value = 63;

	return div_lut[value];
}

static void DSP4Op01(void)
{
	DSP.v._4.waiting4command = false;

	switch (DSP.v._4.Logic) /* op flow control */
	{
		case 1:
			goto resume1;
			break;
		case 2:
			goto resume2;
			break;
		case 3:
			goto resume3;
			break;
	}

	/* process initial inputs */

	/* sort inputs */
	DSP.v._4.world_y           = DSP4Read32s();
	DSP.v._4.poly_bottom[0][0] = DSP4Read16s();
	DSP.v._4.poly_top[0][0]    = DSP4Read16s();
	DSP.v._4.poly_cx[1][0]     = DSP4Read16s();
	DSP.v._4.viewport_bottom   = DSP4Read16s();
	DSP.v._4.world_x           = DSP4Read32s();
	DSP.v._4.poly_cx[0][0]     = DSP4Read16s();
	DSP.v._4.poly_ptr[0][0]    = DSP4Read16s();
	DSP.v._4.world_yofs        = DSP4Read16s();
	DSP.v._4.world_dy          = DSP4Read32s();
	DSP.v._4.world_dx          = DSP4Read32s();
	DSP.v._4.distance          = DSP4Read16s();
	/* 0x0000 */             DSP4Read16s();
	DSP.v._4.world_xenv        = DSP4Read32s();
	DSP.v._4.world_ddy         = DSP4Read16s();
	DSP.v._4.world_ddx         = DSP4Read16s();
	DSP.v._4.view_yofsenv      = DSP4Read16s();

	/* initial (x, y, offset) at starting raster line */
	DSP.v._4.view_x1    = (int16_t) ShiftRight32s(DSP.v._4.world_x + DSP.v._4.world_xenv, 16);
	DSP.v._4.view_y1    = (int16_t) ShiftRight32s(DSP.v._4.world_y,                   16);
	DSP.v._4.view_xofs1 = (int16_t) ShiftRight32s(DSP.v._4.world_x,                   16);
	DSP.v._4.view_yofs1 = DSP.v._4.world_yofs;
	DSP.v._4.view_turnoff_x = 0;
	DSP.v._4.view_turnoff_dx = 0;

	/* first raster line */
	DSP.v._4.poly_raster[0][0] = DSP.v._4.poly_bottom[0][0];

	do
	{
		/* process one iteration of projection */

		/* perspective projection of world (x, y, scroll) points */
		/* based on the current projection lines */
		DSP.v._4.view_x2    = (int16_t) ShiftRight32s(ShiftRight32s(DSP.v._4.world_x + DSP.v._4.world_xenv, 16) * DSP.v._4.distance, 15) + ShiftRight32s(DSP.v._4.view_turnoff_x * DSP.v._4.distance, 15);
		DSP.v._4.view_y2    = (int16_t) ShiftRight32s(ShiftRight32s(DSP.v._4.world_y,                       16) * DSP.v._4.distance, 15);
		DSP.v._4.view_xofs2 = DSP.v._4.view_x2;
		DSP.v._4.view_yofs2 = (int16_t) ShiftRight32s(DSP.v._4.world_yofs * DSP.v._4.distance, 15) + DSP.v._4.poly_bottom[0][0] - DSP.v._4.view_y2;

		/* 1. World x-location before transformation */
		/* 2. Viewer x-position at the next */
		/* 3. World y-location before perspective projection */
		/* 4. Viewer y-position below the horizon */
		/* 5. Number of raster lines drawn in this iteration */
		DSP4ClearOut();
		DSP4Write16s((int16_t) ShiftRight32s(DSP.v._4.world_x + DSP.v._4.world_xenv, 16));
		DSP4Write16s(DSP.v._4.view_x2);
		DSP4Write16s((int16_t) ShiftRight32s(DSP.v._4.world_y,                       16));
		DSP4Write16s(DSP.v._4.view_y2);

		/* determine # of raster lines used */
		DSP.v._4.segments = DSP.v._4.poly_raster[0][0] - DSP.v._4.view_y2;

		/* prevent overdraw */
		if (DSP.v._4.view_y2 >= DSP.v._4.poly_raster[0][0])
			DSP.v._4.segments = 0;
		else
			DSP.v._4.poly_raster[0][0] = DSP.v._4.view_y2;

		if (DSP.v._4.view_y2 < DSP.v._4.poly_top[0][0]) /* don't draw outside the window */
		{
			DSP.v._4.segments = 0;

			if (DSP.v._4.view_y1 >= DSP.v._4.poly_top[0][0]) /* flush remaining raster lines */
				DSP.v._4.segments = DSP.v._4.view_y1 - DSP.v._4.poly_top[0][0];
		}

		DSP4Write16s(DSP.v._4.segments);

		if (DSP.v._4.segments) /* scan next command if no SR check needed */
		{
			int32_t px_dx, py_dy;
			int32_t x_scroll, y_scroll;

			/* linear interpolation (lerp) between projected points */
			px_dx = ShiftLeft32s((DSP.v._4.view_xofs2 - DSP.v._4.view_xofs1) * DSP4Inverse(DSP.v._4.segments), 1);
			py_dy = ShiftLeft32s((DSP.v._4.view_yofs2 - DSP.v._4.view_yofs1) * DSP4Inverse(DSP.v._4.segments), 1);

			/* starting step values */
			x_scroll = DSP4SignExtend16s(DSP.v._4.poly_cx[0][0] + DSP.v._4.view_xofs1);
			y_scroll = DSP4SignExtend16s(-DSP.v._4.viewport_bottom + DSP.v._4.view_yofs1 + DSP.v._4.view_yofsenv + DSP.v._4.poly_cx[1][0] - DSP.v._4.world_yofs);

			for (DSP.v._4.lcv = 0; DSP.v._4.lcv < DSP.v._4.segments; DSP.v._4.lcv++) /* rasterize line */
			{
				/* 1. HDMA memory pointer (bg1) */
				/* 2. vertical scroll offset ($210E) */
				/* 3. horizontal scroll offset ($210D) */
				DSP4Write16s(DSP.v._4.poly_ptr[0][0]);
				DSP4Write16s((int16_t) ShiftRight32s(y_scroll + 0x8000, 16));
				DSP4Write16s((int16_t) ShiftRight32s(x_scroll + 0x8000, 16));

				/* update memory address */
				DSP.v._4.poly_ptr[0][0] -= 4;

				/* update screen values */
				x_scroll += px_dx;
				y_scroll += py_dy;
			}
		}

		/* Post-update */

		/* update new viewer (x, y, scroll) to last raster line drawn */
		DSP.v._4.view_x1 = DSP.v._4.view_x2;
		DSP.v._4.view_y1 = DSP.v._4.view_y2;
		DSP.v._4.view_xofs1 = DSP.v._4.view_xofs2;
		DSP.v._4.view_yofs1 = DSP.v._4.view_yofs2;

		/* add deltas for projection lines */
		DSP.v._4.world_dx += DSP4SignExtend8s(DSP.v._4.world_ddx);
		DSP.v._4.world_dy += DSP4SignExtend8s(DSP.v._4.world_ddy);

		/* update projection lines */
		DSP.v._4.world_x += (DSP.v._4.world_dx + DSP.v._4.world_xenv);
		DSP.v._4.world_y += DSP.v._4.world_dy;

		/* update road turnoff position */
		DSP.v._4.view_turnoff_x += DSP.v._4.view_turnoff_dx;

		/* command check */

		/* scan next command */
		DSP.v._4.in_count = 2;
		DSP4Wait(1);
		return;

	resume1:
		/* check for termination */
		DSP.v._4.distance = DSP4Read16s();

		if (DSP.v._4.distance == -0x8000)
			break;

		if ((uint16_t) DSP.v._4.distance == 0x8001) /* road turnoff */
		{
			DSP.v._4.in_count = 6;
			DSP4Wait(2);
			return;

	resume2:
			DSP.v._4.distance        = DSP4Read16s();
			DSP.v._4.view_turnoff_x  = DSP4Read16s();
			DSP.v._4.view_turnoff_dx = DSP4Read16s();

			/* factor in new changes */
			DSP.v._4.view_x1    += (int16_t) ShiftRight32s(DSP.v._4.view_turnoff_x * DSP.v._4.distance, 15);
			DSP.v._4.view_xofs1 += (int16_t) ShiftRight32s(DSP.v._4.view_turnoff_x * DSP.v._4.distance, 15);

			/* update stepping values */
			DSP.v._4.view_turnoff_x += DSP.v._4.view_turnoff_dx;

			DSP.v._4.in_count = 2;
			DSP4Wait(1);
			return;
		}

		/* already have 2 bytes read */
		DSP.v._4.in_count = 6;
		DSP4Wait(3);
		return;

	resume3:
		/* inspect inputs */
		DSP.v._4.world_ddy    = DSP4Read16s();
		DSP.v._4.world_ddx    = DSP4Read16s();
		DSP.v._4.view_yofsenv = DSP4Read16s();

		/* no envelope here */
		DSP.v._4.world_xenv = 0;
	} while (1);

	/* terminate op */
	DSP.v._4.waiting4command = true;
}

static void DSP4Op03(void)
{
	DSP.v._4.OAM_RowMax = 33;
	memset(DSP.v._4.OAM_Row, 0, 64);
}

static void DSP4Op05(void)
{
	DSP.v._4.OAM_index = 0;
	DSP.v._4.OAM_bits = 0;
	memset(DSP.v._4.OAM_attr, 0, 32);
	DSP.v._4.sprite_count = 0;
}

static void DSP4Op06(void)
{
	DSP4ClearOut();

	for (int32_t p = 0; p < 16; p++)
		DSP4Write16s(DSP.v._4.OAM_attr[p]);
}

static void DSP4Op07(void)
{
	DSP.v._4.waiting4command = false;

	switch (DSP.v._4.Logic) /* op flow control */
	{
		case 1:
			goto resume1;
			break;
		case 2:
			goto resume2;
			break;
	}

	/* sort inputs */

	DSP.v._4.world_y           = DSP4Read32s();
	DSP.v._4.poly_bottom[0][0] = DSP4Read16s();
	DSP.v._4.poly_top[0][0]    = DSP4Read16s();
	DSP.v._4.poly_cx[1][0]     = DSP4Read16s();
	DSP.v._4.viewport_bottom   = DSP4Read16s();
	DSP.v._4.world_x           = DSP4Read32s();
	DSP.v._4.poly_cx[0][0]     = DSP4Read16s();
	DSP.v._4.poly_ptr[0][0]    = DSP4Read16s();
	DSP.v._4.world_yofs        = DSP4Read16s();
	DSP.v._4.distance          = DSP4Read16s();
	DSP.v._4.view_y2           = DSP4Read16s();
	DSP.v._4.view_dy           = (int16_t) ShiftRight32s(DSP4Read16s() * DSP.v._4.distance, 15);
	DSP.v._4.view_x2           = DSP4Read16s();
	DSP.v._4.view_dx           = (int16_t) ShiftRight32s(DSP4Read16s() * DSP.v._4.distance, 15);
	DSP.v._4.view_yofsenv      = DSP4Read16s();

	/* initial (x, y, offset) at starting raster line */
	DSP.v._4.view_x1    = (int16_t) ShiftRight32s(DSP.v._4.world_x, 16);
	DSP.v._4.view_y1    = (int16_t) ShiftRight32s(DSP.v._4.world_y, 16);
	DSP.v._4.view_xofs1 = DSP.v._4.view_x1;
	DSP.v._4.view_yofs1 = DSP.v._4.world_yofs;

	/* first raster line */
	DSP.v._4.poly_raster[0][0] = DSP.v._4.poly_bottom[0][0];

	do
	{
		/* process one iteration of projection */

		/* add shaping */
		DSP.v._4.view_x2 += DSP.v._4.view_dx;
		DSP.v._4.view_y2 += DSP.v._4.view_dy;

		/* vertical scroll calculation */
		DSP.v._4.view_xofs2 = DSP.v._4.view_x2;
		DSP.v._4.view_yofs2 = (int16_t) ShiftRight32s(DSP.v._4.world_yofs * DSP.v._4.distance, 15) + DSP.v._4.poly_bottom[0][0] - DSP.v._4.view_y2;

		/* 1. Viewer x-position at the next */
		/* 2. Viewer y-position below the horizon */
		/* 3. Number of raster lines drawn in this iteration */
		DSP4ClearOut();
		DSP4Write16s(DSP.v._4.view_x2);
		DSP4Write16s(DSP.v._4.view_y2);

		/* determine # of raster lines used */
		DSP.v._4.segments = DSP.v._4.view_y1 - DSP.v._4.view_y2;

		/* prevent overdraw */
		if (DSP.v._4.view_y2 >= DSP.v._4.poly_raster[0][0])
			DSP.v._4.segments = 0;
		else
			DSP.v._4.poly_raster[0][0] = DSP.v._4.view_y2;

		if (DSP.v._4.view_y2 < DSP.v._4.poly_top[0][0]) /* don't draw outside the window */
		{
			DSP.v._4.segments = 0;

			if (DSP.v._4.view_y1 >= DSP.v._4.poly_top[0][0]) /* flush remaining raster lines */
				DSP.v._4.segments = DSP.v._4.view_y1 - DSP.v._4.poly_top[0][0];
		}

		DSP4Write16s(DSP.v._4.segments);

		if (DSP.v._4.segments) /* scan next command if no SR check needed */
		{
			int32_t px_dx, py_dy;
			int32_t x_scroll, y_scroll;

			/* linear interpolation (lerp) between projected points */
			px_dx = ShiftLeft32s((DSP.v._4.view_xofs2 - DSP.v._4.view_xofs1) * DSP4Inverse(DSP.v._4.segments), 1);
			py_dy = ShiftLeft32s((DSP.v._4.view_yofs2 - DSP.v._4.view_yofs1) * DSP4Inverse(DSP.v._4.segments), 1);

			/* starting step values */
			x_scroll = DSP4SignExtend16s(DSP.v._4.poly_cx[0][0] + DSP.v._4.view_xofs1);
			y_scroll = DSP4SignExtend16s(-DSP.v._4.viewport_bottom + DSP.v._4.view_yofs1 + DSP.v._4.view_yofsenv + DSP.v._4.poly_cx[1][0] - DSP.v._4.world_yofs);

			for (DSP.v._4.lcv = 0; DSP.v._4.lcv < DSP.v._4.segments; DSP.v._4.lcv++) /* rasterize line */
			{
				/* 1. HDMA memory pointer (bg2) */
				/* 2. vertical scroll offset ($2110) */
				/* 3. horizontal scroll offset ($210F) */
				DSP4Write16s(DSP.v._4.poly_ptr[0][0]);
				DSP4Write16s((int16_t) ShiftRight32s(y_scroll + 0x8000, 16));
				DSP4Write16s((int16_t) ShiftRight32s(x_scroll + 0x8000, 16));

				/* update memory address */
				DSP.v._4.poly_ptr[0][0] -= 4;

				/* update screen values */
				x_scroll += px_dx;
				y_scroll += py_dy;
			}
		}

		/* Post-update */

		/* update new viewer (x, y, scroll) to last raster line drawn */
		DSP.v._4.view_x1 = DSP.v._4.view_x2;
		DSP.v._4.view_y1 = DSP.v._4.view_y2;
		DSP.v._4.view_xofs1 = DSP.v._4.view_xofs2;
		DSP.v._4.view_yofs1 = DSP.v._4.view_yofs2;

		/* command check */

		/* scan next command */
		DSP.v._4.in_count = 2;
		DSP4Wait(1);
		return;

	resume1:
		/* check for opcode termination */
		DSP.v._4.distance = DSP4Read16s();

		if (DSP.v._4.distance == -0x8000)
			break;

		/* already have 2 bytes in queue */
		DSP.v._4.in_count = 10;
		DSP4Wait(2);
		return;

	resume2:
		/* inspect inputs */
		DSP.v._4.view_y2 = DSP4Read16s();
		DSP.v._4.view_dy = (int16_t) ShiftRight32s(DSP4Read16s() * DSP.v._4.distance, 15);
		DSP.v._4.view_x2 = DSP4Read16s();
		DSP.v._4.view_dx = (int16_t) ShiftRight32s(DSP4Read16s() * DSP.v._4.distance, 15);
		DSP.v._4.view_yofsenv = DSP4Read16s();
	} while (1);

	DSP.v._4.waiting4command = true;
}

static void DSP4Op08(void)
{
	int16_t win_left, win_right;
	int16_t view_x[2], view_y[2];
	int16_t envelope[2][2];
	DSP.v._4.waiting4command = false;

	switch (DSP.v._4.Logic) /* op flow control */
	{
		case 1:
			goto resume1;
			break;
		case 2:
			goto resume2;
			break;
	}

	/* process initial inputs for two polygons */

	/* clip values */
	DSP.v._4.poly_clipRt[0][0] = DSP4Read16s();
	DSP.v._4.poly_clipRt[0][1] = DSP4Read16s();
	DSP.v._4.poly_clipRt[1][0] = DSP4Read16s();
	DSP.v._4.poly_clipRt[1][1] = DSP4Read16s();
	DSP.v._4.poly_clipLf[0][0] = DSP4Read16s();
	DSP.v._4.poly_clipLf[0][1] = DSP4Read16s();
	DSP.v._4.poly_clipLf[1][0] = DSP4Read16s();
	DSP.v._4.poly_clipLf[1][1] = DSP4Read16s();

	/* unknown (constant) (ex. 1P/2P = $00A6, $00A6, $00A6, $00A6) */
	DSP4Read16s();
	DSP4Read16s();
	DSP4Read16s();
	DSP4Read16s();

	/* unknown (constant) (ex. 1P/2P = $00A5, $00A5, $00A7, $00A7) */
	DSP4Read16s();
	DSP4Read16s();
	DSP4Read16s();
	DSP4Read16s();

	/* polygon centering (left, right) */
	DSP.v._4.poly_cx[0][0] = DSP4Read16s();
	DSP.v._4.poly_cx[0][1] = DSP4Read16s();
	DSP.v._4.poly_cx[1][0] = DSP4Read16s();
	DSP.v._4.poly_cx[1][1] = DSP4Read16s();

	/* HDMA pointer locations */
	DSP.v._4.poly_ptr[0][0] = DSP4Read16s();
	DSP.v._4.poly_ptr[0][1] = DSP4Read16s();
	DSP.v._4.poly_ptr[1][0] = DSP4Read16s();
	DSP.v._4.poly_ptr[1][1] = DSP4Read16s();

	/* starting raster line below the horizon */
	DSP.v._4.poly_bottom[0][0] = DSP4Read16s();
	DSP.v._4.poly_bottom[0][1] = DSP4Read16s();
	DSP.v._4.poly_bottom[1][0] = DSP4Read16s();
	DSP.v._4.poly_bottom[1][1] = DSP4Read16s();

	/* top boundary line to clip */
	DSP.v._4.poly_top[0][0] = DSP4Read16s();
	DSP.v._4.poly_top[0][1] = DSP4Read16s();
	DSP.v._4.poly_top[1][0] = DSP4Read16s();
	DSP.v._4.poly_top[1][1] = DSP4Read16s();

	/* unknown */
	/* (ex. 1P = $2FC8, $0034, $FF5C, $0035) */
	/* (ex. 2P = $3178, $0034, $FFCC, $0035) */
	/* (ex. 2P = $2FC8, $0034, $FFCC, $0035) */
	DSP4Read16s();
	DSP4Read16s();
	DSP4Read16s();
	DSP4Read16s();

	/* look at guidelines for both polygon shapes */
	DSP.v._4.distance = DSP4Read16s();
	view_x[0]     = DSP4Read16s();
	view_y[0]     = DSP4Read16s();
	view_x[1]     = DSP4Read16s();
	view_y[1]     = DSP4Read16s();

	/* envelope shaping guidelines (one frame only) */
	envelope[0][0] = DSP4Read16s();
	envelope[0][1] = DSP4Read16s();
	envelope[1][0] = DSP4Read16s();
	envelope[1][1] = DSP4Read16s();

	/* starting base values to project from */
	DSP.v._4.poly_start[0] = view_x[0];
	DSP.v._4.poly_start[1] = view_x[1];

	/* starting raster lines to begin drawing */
	DSP.v._4.poly_raster[0][0] = view_y[0];
	DSP.v._4.poly_raster[0][1] = view_y[0];
	DSP.v._4.poly_raster[1][0] = view_y[1];
	DSP.v._4.poly_raster[1][1] = view_y[1];

	/* starting distances */
	DSP.v._4.poly_plane[0] = DSP.v._4.distance;
	DSP.v._4.poly_plane[1] = DSP.v._4.distance;

	/* re-center coordinates */
	win_left = DSP.v._4.poly_cx[0][0] - view_x[0] + envelope[0][0];
	win_right = DSP.v._4.poly_cx[0][1] - view_x[0] + envelope[0][1];

	/* saturate offscreen data for polygon #1 */
	if (win_left < DSP.v._4.poly_clipLf[0][0])
		win_left = DSP.v._4.poly_clipLf[0][0];

	if (win_left > DSP.v._4.poly_clipRt[0][0])
		win_left = DSP.v._4.poly_clipRt[0][0];

	if (win_right < DSP.v._4.poly_clipLf[0][1])
		win_right = DSP.v._4.poly_clipLf[0][1];

	if (win_right > DSP.v._4.poly_clipRt[0][1])
		win_right = DSP.v._4.poly_clipRt[0][1];

	/* initial output for polygon #1 */
	DSP4ClearOut();
	DSP4Write8s(win_left);
	DSP4Write8s(win_right);

	do
	{
		int16_t polygon;

		/* command check */

		/* scan next command */
		DSP.v._4.in_count = 2;
		DSP4Wait(1);
		return;

	resume1:
		/* terminate op */
		DSP.v._4.distance = DSP4Read16s();

		if (DSP.v._4.distance == -0x8000)
			break;

		/* already have 2 bytes in queue */
		DSP.v._4.in_count = 16;
		DSP4Wait(2);
		return;

	resume2:
		/* look at guidelines for both polygon shapes */
		view_x[0] = DSP4Read16s();
		view_y[0] = DSP4Read16s();
		view_x[1] = DSP4Read16s();
		view_y[1] = DSP4Read16s();

		/* envelope shaping guidelines (one frame only) */
		envelope[0][0] = DSP4Read16s();
		envelope[0][1] = DSP4Read16s();
		envelope[1][0] = DSP4Read16s();
		envelope[1][1] = DSP4Read16s();

		/* projection begins */

		/* init */
		DSP4ClearOut();

		for (polygon = 0; polygon < 2; polygon++) /* solid polygon renderer - 2 shapes */
		{
			int16_t poly;

			/* # raster lines to draw */
			DSP.v._4.segments = DSP.v._4.poly_raster[polygon][0] - view_y[polygon];

			if (DSP.v._4.segments > 0) /* prevent overdraw */
			{
				/* bump drawing cursor */
				DSP.v._4.poly_raster[polygon][0] = view_y[polygon];
				DSP.v._4.poly_raster[polygon][1] = view_y[polygon];
			}
			else
				DSP.v._4.segments = 0;

			if (view_y[polygon] < DSP.v._4.poly_top[polygon][0]) /* don't draw outside the window */
			{
				DSP.v._4.segments = 0;

				if (view_y[polygon] >= DSP.v._4.poly_top[polygon][0]) /* flush remaining raster lines */
					DSP.v._4.segments = view_y[polygon] - DSP.v._4.poly_top[polygon][0];
			}

			/* tell user how many raster structures to read in */
			DSP4Write16s(DSP.v._4.segments);

			/* normal parameters */
			poly = polygon;

			/* scan next command if no SR check needed */
			if (DSP.v._4.segments)
			{
				int16_t x1_final, x2_final;
				int32_t left_inc, right_inc;
				int32_t w_left, w_right;
				int16_t env[2][2];

				/* road turnoff selection */
				if ((uint16_t) envelope[polygon][0] == (uint16_t) 0xc001)
					poly = 1;
				else if (envelope[polygon][1] == 0x3fff)
					poly = 1;

				/* left side of polygon */

				/* perspective correction on additional shaping parameters */
				env[0][0] = (int16_t) ShiftRight32s(envelope[polygon][0] * DSP.v._4.poly_plane[poly], 15);
				env[0][1] = (int16_t) ShiftRight32s(envelope[polygon][0] * DSP.v._4.distance,         15);

				/* project new shapes (left side) */
				x1_final = view_x[poly] + env[0][0];
				x2_final = DSP.v._4.poly_start[poly] + env[0][1];

				/* interpolate between projected points with shaping */
				left_inc = ShiftLeft32s((x2_final - x1_final) * DSP4Inverse(DSP.v._4.segments), 1);

				if (DSP.v._4.segments == 1)
					left_inc = -left_inc;

				/* right side of polygon */

				/* perspective correction on additional shaping parameters */
				env[1][0] = (int16_t) ShiftRight32s(envelope[polygon][1] * DSP.v._4.poly_plane[poly], 15);
				env[1][1] = (int16_t) ShiftRight32s(envelope[polygon][1] * DSP.v._4.distance,         15);

				/* project new shapes (right side) */
				x1_final = view_x[poly] + env[1][0];
				x2_final = DSP.v._4.poly_start[poly] + env[1][1];

				/* interpolate between projected points with shaping */
				right_inc = ShiftLeft32s((x2_final - x1_final) * DSP4Inverse(DSP.v._4.segments), 1);

				if (DSP.v._4.segments == 1)
					right_inc = -right_inc;

				/* update each point on the line */

				w_left  = DSP4SignExtend16s(DSP.v._4.poly_cx[polygon][0] - DSP.v._4.poly_start[poly] + env[0][0]);
				w_right = DSP4SignExtend16s(DSP.v._4.poly_cx[polygon][1] - DSP.v._4.poly_start[poly] + env[1][0]);

				/* update distance drawn into world */
				DSP.v._4.poly_plane[polygon] = DSP.v._4.distance;

				for (DSP.v._4.lcv = 0; DSP.v._4.lcv < DSP.v._4.segments; DSP.v._4.lcv++) /* rasterize line */
				{
					int16_t x_left, x_right;

					/* project new coordinates */
					w_left += left_inc;
					w_right += right_inc;

					/* grab integer portion, drop fraction (no rounding) */
					x_left  = (int16_t) ShiftRight32s(w_left,  16);
					x_right = (int16_t) ShiftRight32s(w_right, 16);

					/* saturate offscreen data */
					if (x_left < DSP.v._4.poly_clipLf[polygon][0])
						x_left = DSP.v._4.poly_clipLf[polygon][0];

					if (x_left > DSP.v._4.poly_clipRt[polygon][0])
						x_left = DSP.v._4.poly_clipRt[polygon][0];

					if (x_right < DSP.v._4.poly_clipLf[polygon][1])
						x_right = DSP.v._4.poly_clipLf[polygon][1];

					if (x_right > DSP.v._4.poly_clipRt[polygon][1])
						x_right = DSP.v._4.poly_clipRt[polygon][1];

					/* 1. HDMA memory pointer */
					/* 2. Left window position  ($2126/$2128) */
					/* 3. Right window position ($2127/$2129) */
					DSP4Write16s(DSP.v._4.poly_ptr[polygon][0]);
					DSP4Write8s(x_left);
					DSP4Write8s(x_right);

					/* update memory pointers */
					DSP.v._4.poly_ptr[polygon][0] -= 4;
					DSP.v._4.poly_ptr[polygon][1] -= 4;
				} /* end rasterize line */
			}

			/* Post-update */

			/* new projection spot to continue rasterizing from */
			DSP.v._4.poly_start[polygon] = view_x[poly];
		} /* end polygon rasterizer */
	} while (1);

	/* unknown output */
	DSP4ClearOut();
	DSP4Write16s(0);
	DSP.v._4.waiting4command = true;
}

static void DSP4Op0b(int16_t sp_x, int16_t sp_y, int16_t sp_attr, bool size, bool stop)
{
	/* align to nearest 8-pixel row */
	bool draw = true;
	int16_t Row1 = ShiftRight16s(sp_y, 3) & 0x1f;
	int16_t Row2 = (Row1 + 1)             & 0x1f;

	if (!((sp_y < 0) || ((sp_y & 0x01ff) < 0x00eb))) /* check boundaries */
		draw = false;

	if (size)
	{
		if (DSP.v._4.OAM_Row[Row1] + 1 >= DSP.v._4.OAM_RowMax)
			draw = false;

		if (DSP.v._4.OAM_Row[Row2] + 1 >= DSP.v._4.OAM_RowMax)
			draw = false;
	}
	else if (DSP.v._4.OAM_Row[Row1] >= DSP.v._4.OAM_RowMax)
		draw = false;

	/* emulator fail-safe (unknown if this really exists) */
	if (DSP.v._4.sprite_count >= 128)
		draw = false;

	if (!draw)
	{
		if (stop) /* yield no OAM output */
			DSP4Write16s(0);

		return;
	}

	if (size) /* Row tiles */
	{
		DSP.v._4.OAM_Row[Row1] += 2;
		DSP.v._4.OAM_Row[Row2] += 2;
	}
	else
		DSP.v._4.OAM_Row[Row1]++;

	/* yield OAM output */
	DSP4Write16s(1);

	/* pack OAM data: x, y, name, attr */
	DSP4Write8s(sp_x);
	DSP4Write8s(sp_y);
	DSP4Write16s(sp_attr);
	DSP.v._4.sprite_count++;

	/* OAM: size, msb data */
	/* save post-oam table data for future retrieval */
	DSP.v._4.OAM_attr[DSP.v._4.OAM_index] |= ShiftLeft16s(sp_x < 0 || sp_x > 255, DSP.v._4.OAM_bits);
	DSP.v._4.OAM_bits++;
	DSP.v._4.OAM_attr[DSP.v._4.OAM_index] |= ShiftLeft16s(size,                   DSP.v._4.OAM_bits);

	if (DSP.v._4.OAM_bits == 15) /* move to next byte in buffer */
	{
		DSP.v._4.OAM_bits = 0;
		DSP.v._4.OAM_index++;
	}
	else
		DSP.v._4.OAM_bits++;
}

static void DSP4Op09(void)
{
	DSP.v._4.waiting4command = false;

	switch (DSP.v._4.Logic) /* op flow control */
	{
		case 1:
			goto resume1;
		case 2:
			goto resume2;
		case 3:
			goto resume3;
		case 4:
			goto resume4;
		case 5:
			goto resume5;
		case 6:
			goto resume6;
	}

	/* process initial inputs */

	/* grab screen information */
	DSP.v._4.viewport_cx     = DSP4Read16s();
	DSP.v._4.viewport_cy     = DSP4Read16s();
	/* 0x0000 */           DSP4Read16s();
	DSP.v._4.viewport_left   = DSP4Read16s();
	DSP.v._4.viewport_right  = DSP4Read16s();
	DSP.v._4.viewport_top    = DSP4Read16s();
	DSP.v._4.viewport_bottom = DSP4Read16s();

	/* starting raster line below the horizon */
	DSP.v._4.poly_bottom[0][0] = DSP.v._4.viewport_bottom - DSP.v._4.viewport_cy;
	DSP.v._4.poly_raster[0][0] = 0x100;

	do
	{
		/* check for new sprites */
		DSP.v._4.in_count = 4;
		DSP4Wait(1);
		return;

	resume1:
		/* raster overdraw check */
		DSP.v._4.raster = DSP4Read16s();

		/* continue updating the raster line where overdraw begins */
		if (DSP.v._4.raster < DSP.v._4.poly_raster[0][0])
		{
			DSP.v._4.sprite_clipy = DSP.v._4.viewport_bottom - (DSP.v._4.poly_bottom[0][0] - DSP.v._4.raster);
			DSP.v._4.poly_raster[0][0] = DSP.v._4.raster;
		}

		/* identify sprite */

		/* op termination */
		DSP.v._4.distance = DSP4Read16s();

		if (DSP.v._4.distance == -0x8000)
		{
			DSP.v._4.waiting4command = true;
			return;
		}

		/* no sprite */
		if (DSP.v._4.distance == 0x0000)
			continue;

		/* process projection information */

		if ((uint16_t) DSP.v._4.distance == 0x9000) /* vehicle sprite */
		{
			int16_t car_left, car_right, car_back;
			int16_t impact_left, impact_back;
			int16_t world_spx, world_spy;
			int16_t view_spx, view_spy;
			uint16_t energy;

			/* we already have 4 bytes we want */
			DSP.v._4.in_count = 14;
			DSP4Wait(2);
			return;

		resume2: /* filter inputs */
			energy        = DSP4Read16s();
			impact_back   = DSP4Read16s();
			car_back      = DSP4Read16s();
			impact_left   = DSP4Read16s();
			car_left      = DSP4Read16s();
			DSP.v._4.distance = DSP4Read16s();
			car_right     = DSP4Read16s();

			/* calculate car's world (x, y) values */
			world_spx = car_right - car_left;
			world_spy = car_back;

			/* add in collision vector [needs bit-twiddling] */
			world_spx -= (int16_t) ShiftRight32s(energy * (impact_left - car_left), 16);
			world_spy -= (int16_t) ShiftRight32s(energy * (car_back - impact_back), 16);

			/* perspective correction for world (x, y) */
			view_spx = (int16_t) ShiftRight32s(world_spx * DSP.v._4.distance, 15);
			view_spy = (int16_t) ShiftRight32s(world_spy * DSP.v._4.distance, 15);

			/* convert to screen values */
			DSP.v._4.sprite_x = DSP.v._4.viewport_cx + view_spx;
			DSP.v._4.sprite_y = DSP.v._4.viewport_bottom - (DSP.v._4.poly_bottom[0][0] - view_spy);

			/* make the car's (x)-coordinate available */
			DSP4ClearOut();
			DSP4Write16s(world_spx);

			/* grab a few remaining vehicle values */
			DSP.v._4.in_count = 4;
			DSP4Wait(3);
			return;

		resume3: /* add vertical lift factor */
			DSP.v._4.sprite_y += DSP4Read16s();
		}
		else /* terrain sprite */
		{
			int16_t world_spx, world_spy;
			int16_t view_spx, view_spy;

			/* we already have 4 bytes we want */
			DSP.v._4.in_count = 10;
			DSP4Wait(4);
			return;

		resume4: /* sort loop inputs */
			DSP.v._4.poly_cx[0][0]     = DSP4Read16s();
			DSP.v._4.poly_raster[0][1] = DSP4Read16s();
			world_spx              = DSP4Read16s();
			world_spy              = DSP4Read16s();

			/* compute base raster line from the bottom */
			DSP.v._4.segments = DSP.v._4.poly_bottom[0][0] - DSP.v._4.raster;

			/* perspective correction for world (x, y) */
			view_spx = (int16_t) ShiftRight32s(world_spx * DSP.v._4.distance, 15);
			view_spy = (int16_t) ShiftRight32s(world_spy * DSP.v._4.distance, 15);

			/* convert to screen values */
			DSP.v._4.sprite_x = DSP.v._4.viewport_cx + view_spx - DSP.v._4.poly_cx[0][0];
			DSP.v._4.sprite_y = DSP.v._4.viewport_bottom - DSP.v._4.segments + view_spy;
		}

		/* default sprite size: 16x16 */
		DSP.v._4.sprite_size = 1;
		DSP.v._4.sprite_attr = DSP4Read16s();

		/* convert tile data to SNES OAM format */

		do
		{
			int16_t  sp_x, sp_y, sp_attr, sp_dattr, sp_dx, sp_dy, pixels;
			uint16_t header;
			DSP.v._4.in_count = 2;
			DSP4Wait(5);
			return;

		resume5: /* opcode termination */
			DSP.v._4.raster = DSP4Read16s();

			if (DSP.v._4.raster == -0x8000)
			{
				DSP.v._4.waiting4command = true;
				return;
			}

			if (DSP.v._4.raster == 0x0000 && !DSP.v._4.sprite_size) /* stop code */
				break;

			if (DSP.v._4.raster == 0x0000) /* toggle sprite size */
			{
				DSP.v._4.sprite_size = !DSP.v._4.sprite_size;
				continue;
			}

			header = ((uint16_t) DSP.v._4.raster) >> 8; /* check for valid sprite header */

			if (header != 0x20 && header != 0x2e && /* This is for attractor sprite */
			    header != 0x40 && header != 0x60 && header != 0xa0 && header != 0xc0 && header != 0xe0)
				break;

			/* read in rest of sprite data */
			DSP.v._4.in_count = 4;
			DSP4Wait(6);
			return;

		resume6: /* process tile data */
			/* sprite deltas */
			sp_dattr = DSP.v._4.raster;
			sp_dy = DSP4Read16s();
			sp_dx = DSP4Read16s();

			/* update coordinates to screen space */
			sp_x = DSP.v._4.sprite_x + sp_dx;
			sp_y = DSP.v._4.sprite_y + sp_dy;

			/* update sprite nametable/attribute information */
			sp_attr = DSP.v._4.sprite_attr + sp_dattr;

			/* allow partially visibile tiles */
			pixels = DSP.v._4.sprite_size ? 15 : 7;
			DSP4ClearOut();

			/* transparent tile to clip off parts of a sprite (overdraw) */
			if (DSP.v._4.sprite_clipy - pixels <= sp_y && sp_y <= DSP.v._4.sprite_clipy && sp_x >= DSP.v._4.viewport_left - pixels && sp_x <= DSP.v._4.viewport_right && DSP.v._4.sprite_clipy >= DSP.v._4.viewport_top - pixels && DSP.v._4.sprite_clipy <= DSP.v._4.viewport_bottom)
				DSP4Op0b(sp_x, DSP.v._4.sprite_clipy, 0x00EE, DSP.v._4.sprite_size, 0);

			/* normal sprite tile */
			if (sp_x >= DSP.v._4.viewport_left - pixels && sp_x <= DSP.v._4.viewport_right && sp_y >= DSP.v._4.viewport_top - pixels && sp_y <= DSP.v._4.viewport_bottom && sp_y <= DSP.v._4.sprite_clipy)
				DSP4Op0b(sp_x, sp_y, sp_attr, DSP.v._4.sprite_size, 0);

			/* no following OAM data */
			DSP4Op0b(0, 0x0100, 0, 0, 1);
		} while (1);
	} while (1);
}

static void DSP4Op0a(int16_t n2, int16_t* o1, int16_t* o2, int16_t* o3, int16_t* o4)
{
	static const uint16_t op0aValues[16] =
	{
		0x0000, 0x0030, 0x0060, 0x0090, 0x00c0, 0x00f0, 0x0120, 0x0150,
		0xfe80, 0xfeb0, 0xfee0, 0xff10, 0xff40, 0xff70, 0xffa0, 0xffd0
	};

	*o4 = op0aValues[              n2 & 0x000f];
	*o3 = op0aValues[ShiftRight16s(n2 & 0x00f0,  4)];
	*o2 = op0aValues[ShiftRight16s(n2 & 0x0f00,  8)];
	*o1 = op0aValues[ShiftRight16s(n2 & 0xf000, 12)];
}

static void DSP4Op0d(void)
{
	DSP.v._4.waiting4command = false;

	switch (DSP.v._4.Logic) /* op flow control */
	{
		case 1:
			goto resume1;
			break;
		case 2:
			goto resume2;
			break;
	}

	/* process initial inputs */

	/* sort inputs */
	DSP.v._4.world_y           = DSP4Read32s();
	DSP.v._4.poly_bottom[0][0] = DSP4Read16s();
	DSP.v._4.poly_top[0][0]    = DSP4Read16s();
	DSP.v._4.poly_cx[1][0]     = DSP4Read16s();
	DSP.v._4.viewport_bottom   = DSP4Read16s();
	DSP.v._4.world_x           = DSP4Read32s();
	DSP.v._4.poly_cx[0][0]     = DSP4Read16s();
	DSP.v._4.poly_ptr[0][0]    = DSP4Read16s();
	DSP.v._4.world_yofs        = DSP4Read16s();
	DSP.v._4.world_dy          = DSP4Read32s();
	DSP.v._4.world_dx          = DSP4Read32s();
	DSP.v._4.distance          = DSP4Read16s();
	/* 0x0000 */             DSP4Read16s();
	DSP.v._4.world_xenv        = DSP4SignExtend8s(DSP4Read16s());
	DSP.v._4.world_ddy         = DSP4Read16s();
	DSP.v._4.world_ddx         = DSP4Read16s();
	DSP.v._4.view_yofsenv      = DSP4Read16s();

	/* initial (x, y, offset) at starting raster line */
	DSP.v._4.view_x1    = (int16_t) ShiftRight32s(DSP.v._4.world_x + DSP.v._4.world_xenv, 16);
	DSP.v._4.view_y1    = (int16_t) ShiftRight32s(DSP.v._4.world_y,                   16);
	DSP.v._4.view_xofs1 = (int16_t) ShiftRight32s(DSP.v._4.world_x,                   16);
	DSP.v._4.view_yofs1 = DSP.v._4.world_yofs;

	/* first raster line */
	DSP.v._4.poly_raster[0][0] = DSP.v._4.poly_bottom[0][0];

	do
	{
		/* process one iteration of projection */

		/* perspective projection of world (x, y, scroll) points */
		/* based on the current projection lines */
		DSP.v._4.view_x2    = (int16_t) ShiftRight32s(ShiftRight32s(DSP.v._4.world_x + DSP.v._4.world_xenv, 16) * DSP.v._4.distance, 15) + ShiftRight32s(DSP.v._4.view_turnoff_x * DSP.v._4.distance, 15);
		DSP.v._4.view_y2    = (int16_t) ShiftRight32s(ShiftRight32s(DSP.v._4.world_y,                   16) * DSP.v._4.distance, 15);
		DSP.v._4.view_xofs2 = DSP.v._4.view_x2;
		DSP.v._4.view_yofs2 = (int16_t) ShiftRight32s(DSP.v._4.world_yofs * DSP.v._4.distance, 15) + DSP.v._4.poly_bottom[0][0] - DSP.v._4.view_y2;

		/* 1. World x-location before transformation */
		/* 2. Viewer x-position at the current */
		/* 3. World y-location before perspective projection */
		/* 4. Viewer y-position below the horizon */
		/* 5. Number of raster lines drawn in this iteration */
		DSP4ClearOut();
		DSP4Write16s((int16_t) ShiftRight32s(DSP.v._4.world_x + DSP.v._4.world_xenv, 16));
		DSP4Write16s(DSP.v._4.view_x2);
		DSP4Write16s((int16_t) ShiftRight32s(DSP.v._4.world_y,                   16));
		DSP4Write16s(DSP.v._4.view_y2);

		/* determine # of raster lines used */
		DSP.v._4.segments = DSP.v._4.view_y1 - DSP.v._4.view_y2;

		/* prevent overdraw */
		if (DSP.v._4.view_y2 >= DSP.v._4.poly_raster[0][0])
			DSP.v._4.segments = 0;
		else
			DSP.v._4.poly_raster[0][0] = DSP.v._4.view_y2;

		if (DSP.v._4.view_y2 < DSP.v._4.poly_top[0][0]) /* don't draw outside the window */
		{
			DSP.v._4.segments = 0;

			if (DSP.v._4.view_y1 >= DSP.v._4.poly_top[0][0]) /* flush remaining raster lines */
				DSP.v._4.segments = DSP.v._4.view_y1 - DSP.v._4.poly_top[0][0];
		}

		DSP4Write16s(DSP.v._4.segments);

		if (DSP.v._4.segments) /* scan next command if no SR check needed */
		{
			int32_t px_dx, py_dy;
			int32_t x_scroll, y_scroll;

			/* linear interpolation (lerp) between projected points */
			px_dx = ShiftLeft32s((DSP.v._4.view_xofs2 - DSP.v._4.view_xofs1) * DSP4Inverse(DSP.v._4.segments), 1);
			py_dy = ShiftLeft32s((DSP.v._4.view_yofs2 - DSP.v._4.view_yofs1) * DSP4Inverse(DSP.v._4.segments), 1);

			/* starting step values */
			x_scroll = DSP4SignExtend16s(DSP.v._4.poly_cx[0][0] + DSP.v._4.view_xofs1);
			y_scroll = DSP4SignExtend16s(-DSP.v._4.viewport_bottom + DSP.v._4.view_yofs1 + DSP.v._4.view_yofsenv + DSP.v._4.poly_cx[1][0] - DSP.v._4.world_yofs);

			for (DSP.v._4.lcv = 0; DSP.v._4.lcv < DSP.v._4.segments; DSP.v._4.lcv++) /* rasterize line */
			{
				/* 1. HDMA memory pointer (bg1) */
				/* 2. vertical scroll offset ($210E) */
				/* 3. horizontal scroll offset ($210D) */
				DSP4Write16s(DSP.v._4.poly_ptr[0][0]);
				DSP4Write16s((int16_t) ShiftRight32s(y_scroll + 0x8000, 16));
				DSP4Write16s((int16_t) ShiftRight32s(x_scroll + 0x8000, 16));

				/* update memory address */
				DSP.v._4.poly_ptr[0][0] -= 4;

				/* update screen values */
				x_scroll += px_dx;
				y_scroll += py_dy;
			}
		}

		/* Post-update */

		/* update new viewer (x, y, scroll) to last raster line drawn */
		DSP.v._4.view_x1 = DSP.v._4.view_x2;
		DSP.v._4.view_y1 = DSP.v._4.view_y2;
		DSP.v._4.view_xofs1 = DSP.v._4.view_xofs2;
		DSP.v._4.view_yofs1 = DSP.v._4.view_yofs2;

		/* add deltas for projection lines */
		DSP.v._4.world_dx += DSP4SignExtend8s(DSP.v._4.world_ddx);
		DSP.v._4.world_dy += DSP4SignExtend8s(DSP.v._4.world_ddy);

		/* update projection lines */
		DSP.v._4.world_x += (DSP.v._4.world_dx + DSP.v._4.world_xenv);
		DSP.v._4.world_y += DSP.v._4.world_dy;

		/* command check */

		/* scan next command */
		DSP.v._4.in_count = 2;
		DSP4Wait(1);
		return;

	resume1:
		/* inspect input */
		DSP.v._4.distance = DSP4Read16s();

		if (DSP.v._4.distance == -0x8000) /* terminate op */
			break;

		/* already have 2 bytes in queue */
		DSP.v._4.in_count = 6;
		DSP4Wait(2);
		return;

	resume2:
		/* inspect inputs */
		DSP.v._4.world_ddy    = DSP4Read16s();
		DSP.v._4.world_ddx    = DSP4Read16s();
		DSP.v._4.view_yofsenv = DSP4Read16s();

		/* no envelope here */
		DSP.v._4.world_xenv = 0;
	} while (1);

	DSP.v._4.waiting4command = true;
}

static void DSP4Op0e(void)
{
	DSP.v._4.OAM_RowMax = 16;
	memset(DSP.v._4.OAM_Row, 0, 64);
}

static void DSP4Op0f(void)
{
	int16_t tmp;
	DSP.v._4.waiting4command = false;

	switch (DSP.v._4.Logic) /* op flow control */
	{
		case 1:
			goto resume1;
			break;
		case 2:
			goto resume2;
			break;
		case 3:
			goto resume3;
			break;
		case 4:
			goto resume4;
			break;
	}

	/* process initial inputs */

	/* sort inputs */
	/* 0x0000 */             DSP4Read16s();
	DSP.v._4.world_y           = DSP4Read32s();
	DSP.v._4.poly_bottom[0][0] = DSP4Read16s();
	DSP.v._4.poly_top[0][0]    = DSP4Read16s();
	DSP.v._4.poly_cx[1][0]     = DSP4Read16s();
	DSP.v._4.viewport_bottom   = DSP4Read16s();
	DSP.v._4.world_x           = DSP4Read32s();
	DSP.v._4.poly_cx[0][0]     = DSP4Read16s();
	DSP.v._4.poly_ptr[0][0]    = DSP4Read16s();
	DSP.v._4.world_yofs        = DSP4Read16s();
	DSP.v._4.world_dy          = DSP4Read32s();
	DSP.v._4.world_dx          = DSP4Read32s();
	DSP.v._4.distance          = DSP4Read16s();
	/* 0x0000 */             DSP4Read16s();
	DSP.v._4.world_xenv        = DSP4Read32s();
	DSP.v._4.world_ddy         = DSP4Read16s();
	DSP.v._4.world_ddx         = DSP4Read16s();
	DSP.v._4.view_yofsenv      = DSP4Read16s();

	/* initial (x, y, offset) at starting raster line */
	DSP.v._4.view_x1    = (int16_t) ShiftRight32s(DSP.v._4.world_x + DSP.v._4.world_xenv, 16);
	DSP.v._4.view_y1    = (int16_t) ShiftRight32s(DSP.v._4.world_y,                   16);
	DSP.v._4.view_xofs1 = (int16_t) ShiftRight32s(DSP.v._4.world_x,                   16);
	DSP.v._4.view_yofs1 = DSP.v._4.world_yofs;
	DSP.v._4.view_turnoff_x  = 0;
	DSP.v._4.view_turnoff_dx = 0;

	/* first raster line */
	DSP.v._4.poly_raster[0][0] = DSP.v._4.poly_bottom[0][0];

	do
	{
		/* process one iteration of projection */

		/* perspective projection of world (x, y, scroll) points */
		/* based on the current projection lines */
		DSP.v._4.view_x2    = (int16_t) ShiftRight32s(ShiftRight32s(DSP.v._4.world_x + DSP.v._4.world_xenv, 16) * DSP.v._4.distance, 15);
		DSP.v._4.view_y2    = (int16_t) ShiftRight32s(ShiftRight32s(DSP.v._4.world_y,                   16) * DSP.v._4.distance, 15);
		DSP.v._4.view_xofs2 = DSP.v._4.view_x2;
		DSP.v._4.view_yofs2 = (int16_t) ShiftRight32s(DSP.v._4.world_yofs * DSP.v._4.distance, 15) + DSP.v._4.poly_bottom[0][0] - DSP.v._4.view_y2;

		/* 1. World x-location before transformation */
		/* 2. Viewer x-position at the next */
		/* 3. World y-location before perspective projection */
		/* 4. Viewer y-position below the horizon */
		/* 5. Number of raster lines drawn in this iteration */
		DSP4ClearOut();
		DSP4Write16s((int16_t) ShiftRight32s(DSP.v._4.world_x + DSP.v._4.world_xenv, 16));
		DSP4Write16s(DSP.v._4.view_x2);
		DSP4Write16s((int16_t) ShiftRight32s(DSP.v._4.world_y,                   16));
		DSP4Write16s(DSP.v._4.view_y2);

		/* determine # of raster lines used */
		DSP.v._4.segments = DSP.v._4.poly_raster[0][0] - DSP.v._4.view_y2;

		/* prevent overdraw */
		if (DSP.v._4.view_y2 >= DSP.v._4.poly_raster[0][0])
			DSP.v._4.segments = 0;
		else
			DSP.v._4.poly_raster[0][0] = DSP.v._4.view_y2;

		if (DSP.v._4.view_y2 < DSP.v._4.poly_top[0][0]) /* don't draw outside the window */
		{
			DSP.v._4.segments = 0;

			if (DSP.v._4.view_y1 >= DSP.v._4.poly_top[0][0]) /* flush remaining raster lines */
				DSP.v._4.segments = DSP.v._4.view_y1 - DSP.v._4.poly_top[0][0];
		}

		DSP4Write16s(DSP.v._4.segments);

		if (DSP.v._4.segments) /* scan next command if no SR check needed */
		{
			int32_t px_dx, py_dy;
			int32_t x_scroll, y_scroll;

			for (DSP.v._4.lcv = 0; DSP.v._4.lcv < 4; DSP.v._4.lcv++)
			{
				int16_t dist;
				int16_t color, red, green, blue;

				/* grab inputs */
				DSP.v._4.in_count = 4;
				DSP4Wait(1);
				return;

			resume1:
				dist = DSP4Read16s();
				color = DSP4Read16s();

				/* U1+B5+G5+R5 */
				red   =               color      & 0x1f;
				green = ShiftRight16s(color,  5) & 0x1f;
				blue  = ShiftRight16s(color, 10) & 0x1f;

				/* dynamic lighting */
				red   = (int16_t) ShiftRight32s(red   * dist, 15) & 0x1f;
				green = (int16_t) ShiftRight32s(green * dist, 15) & 0x1f;
				blue  = (int16_t) ShiftRight32s(blue  * dist, 15) & 0x1f;
				color = red | ShiftLeft16s(green, 5) | ShiftLeft16s(blue, 10);
				DSP4ClearOut();
				DSP4Write16s(color);
			}

			/* linear interpolation (lerp) between projected points */
			px_dx = ShiftLeft32s((DSP.v._4.view_xofs2 - DSP.v._4.view_xofs1) * DSP4Inverse(DSP.v._4.segments), 1);
			py_dy = ShiftLeft32s((DSP.v._4.view_yofs2 - DSP.v._4.view_yofs1) * DSP4Inverse(DSP.v._4.segments), 1);

			/* starting step values */
			x_scroll = DSP4SignExtend16s(DSP.v._4.poly_cx[0][0] + DSP.v._4.view_xofs1);
			y_scroll = DSP4SignExtend16s(-DSP.v._4.viewport_bottom + DSP.v._4.view_yofs1 + DSP.v._4.view_yofsenv + DSP.v._4.poly_cx[1][0] - DSP.v._4.world_yofs);

			for (DSP.v._4.lcv = 0; DSP.v._4.lcv < DSP.v._4.segments; DSP.v._4.lcv++) /* rasterize line */
			{
				/* 1. HDMA memory pointer */
				/* 2. vertical scroll offset ($210E) */
				/* 3. horizontal scroll offset ($210D) */
				DSP4Write16s(DSP.v._4.poly_ptr[0][0]);
				DSP4Write16s((int16_t) ShiftRight32s(y_scroll + 0x8000, 16));
				DSP4Write16s((int16_t) ShiftRight32s(x_scroll + 0x8000, 16));

				/* update memory address */
				DSP.v._4.poly_ptr[0][0] -= 4;

				/* update screen values */
				x_scroll += px_dx;
				y_scroll += py_dy;
			}
		}

		/* Post-update */

		/* update new viewer (x, y, scroll) to last raster line drawn */
		DSP.v._4.view_x1 = DSP.v._4.view_x2;
		DSP.v._4.view_y1 = DSP.v._4.view_y2;
		DSP.v._4.view_xofs1 = DSP.v._4.view_xofs2;
		DSP.v._4.view_yofs1 = DSP.v._4.view_yofs2;

		/* add deltas for projection lines */
		DSP.v._4.world_dx += DSP4SignExtend8s(DSP.v._4.world_ddx);
		DSP.v._4.world_dy += DSP4SignExtend8s(DSP.v._4.world_ddy);

		/* update projection lines */
		DSP.v._4.world_x += (DSP.v._4.world_dx + DSP.v._4.world_xenv);
		DSP.v._4.world_y += DSP.v._4.world_dy;

		/* update road turnoff position */
		DSP.v._4.view_turnoff_x += DSP.v._4.view_turnoff_dx;

		/* command check */

		/* scan next command */
		DSP.v._4.in_count = 2;
		DSP4Wait(2);
		return;

	resume2:
		/* check for termination */
		DSP.v._4.distance = DSP4Read16s();

		if (DSP.v._4.distance == -0x8000)
			break;

		if ((uint16_t) DSP.v._4.distance == 0x8001) /* road splice */
		{
			DSP.v._4.in_count = 6;
			DSP4Wait(3);
			return;

		resume3:
			DSP.v._4.distance        = DSP4Read16s();
			DSP.v._4.view_turnoff_x  = DSP4Read16s();
			DSP.v._4.view_turnoff_dx = DSP4Read16s();

			/* factor in new changes */
			tmp = (int16_t) ShiftRight32s(DSP.v._4.view_turnoff_x * DSP.v._4.distance, 15);
			DSP.v._4.view_x1    += tmp;
			DSP.v._4.view_xofs1 += tmp;

			/* update stepping values */
			DSP.v._4.view_turnoff_x += DSP.v._4.view_turnoff_dx;

			DSP.v._4.in_count = 2;
			DSP4Wait(2);
			return;
		}

		/* already have 2 bytes in queue */
		DSP.v._4.in_count = 6;
		DSP4Wait(4);
		return;

	resume4:
		/* inspect inputs */
		DSP.v._4.world_ddy    = DSP4Read16s();
		DSP.v._4.world_ddx    = DSP4Read16s();
		DSP.v._4.view_yofsenv = DSP4Read16s();

		/* no envelope here */
		DSP.v._4.world_xenv = 0;
	} while (1);

	/* terminate op */
	DSP.v._4.waiting4command = true;
}

static void DSP4Op10(void)
{
	DSP.v._4.waiting4command = false;

	switch (DSP.v._4.Logic) /* op flow control */
	{
		case 1:
			goto resume1;
			break;
		case 2:
			goto resume2;
			break;
		case 3:
			goto resume3;
			break;
	}

	/* sort inputs */
	/* 0x0000 */             DSP4Read16s();
	DSP.v._4.world_y           = DSP4Read32s();
	DSP.v._4.poly_bottom[0][0] = DSP4Read16s();
	DSP.v._4.poly_top[0][0]    = DSP4Read16s();
	DSP.v._4.poly_cx[1][0]     = DSP4Read16s();
	DSP.v._4.viewport_bottom   = DSP4Read16s();
	DSP.v._4.world_x           = DSP4Read32s();
	DSP.v._4.poly_cx[0][0]     = DSP4Read16s();
	DSP.v._4.poly_ptr[0][0]    = DSP4Read16s();
	DSP.v._4.world_yofs        = DSP4Read16s();
	DSP.v._4.distance          = DSP4Read16s();
	DSP.v._4.view_y2           = DSP4Read16s();
	DSP.v._4.view_dy           = (int16_t) ShiftRight32s(DSP4Read16s() * DSP.v._4.distance, 15);
	DSP.v._4.view_x2           = DSP4Read16s();
	DSP.v._4.view_dx           = (int16_t) ShiftRight32s(DSP4Read16s() * DSP.v._4.distance, 15);
	DSP.v._4.view_yofsenv      = DSP4Read16s();

	/* initial (x, y, offset) at starting raster line */
	DSP.v._4.view_x1    = (int16_t) ShiftRight32s(DSP.v._4.world_x, 16);
	DSP.v._4.view_y1    = (int16_t) ShiftRight32s(DSP.v._4.world_y, 16);
	DSP.v._4.view_xofs1 = DSP.v._4.view_x1;
	DSP.v._4.view_yofs1 = DSP.v._4.world_yofs;

	/* first raster line */
	DSP.v._4.poly_raster[0][0] = DSP.v._4.poly_bottom[0][0];

	do
	{
		/* process one iteration of projection */

		/* add shaping */
		DSP.v._4.view_x2 += DSP.v._4.view_dx;
		DSP.v._4.view_y2 += DSP.v._4.view_dy;

		/* vertical scroll calculation */
		DSP.v._4.view_xofs2 = DSP.v._4.view_x2;
		DSP.v._4.view_yofs2 = (int16_t) ShiftRight32s(DSP.v._4.world_yofs * DSP.v._4.distance, 15) + DSP.v._4.poly_bottom[0][0] - DSP.v._4.view_y2;

		/* 1. Viewer x-position at the next */
		/* 2. Viewer y-position below the horizon */
		/* 3. Number of raster lines drawn in this iteration */
		DSP4ClearOut();
		DSP4Write16s(DSP.v._4.view_x2);
		DSP4Write16s(DSP.v._4.view_y2);

		/* determine # of raster lines used */
		DSP.v._4.segments = DSP.v._4.view_y1 - DSP.v._4.view_y2;

		/* prevent overdraw */
		if (DSP.v._4.view_y2 >= DSP.v._4.poly_raster[0][0])
			DSP.v._4.segments = 0;
		else
			DSP.v._4.poly_raster[0][0] = DSP.v._4.view_y2;

		if (DSP.v._4.view_y2 < DSP.v._4.poly_top[0][0]) /* don't draw outside the window */
		{
			DSP.v._4.segments = 0;

			if (DSP.v._4.view_y1 >= DSP.v._4.poly_top[0][0]) /* flush remaining raster lines */
				DSP.v._4.segments = DSP.v._4.view_y1 - DSP.v._4.poly_top[0][0];
		}

		DSP4Write16s(DSP.v._4.segments);

		if (DSP.v._4.segments) /* scan next command if no SR check needed */
		{
			for (DSP.v._4.lcv = 0; DSP.v._4.lcv < 4; DSP.v._4.lcv++)
			{
				int16_t dist;
				int16_t color, red, green, blue;

				/* grab inputs */
				DSP.v._4.in_count = 4;
				DSP4Wait(1);
				return;

			resume1:
				dist = DSP4Read16s();
				color = DSP4Read16s();

				/* U1+B5+G5+R5 */
				red   =               color      & 0x1f;
				green = ShiftRight16s(color,  5) & 0x1f;
				blue  = ShiftRight16s(color, 10) & 0x1f;

				/* dynamic lighting */
				red   = (int16_t) ShiftRight32s(red   * dist, 15) & 0x1f;
				green = (int16_t) ShiftRight32s(green * dist, 15) & 0x1f;
				blue  = (int16_t) ShiftRight32s(blue  * dist, 15) & 0x1f;
				color = red | ShiftLeft16s(green, 5) | ShiftLeft16s(blue, 10);
				DSP4ClearOut();
				DSP4Write16s(color);
			}
		}

		if (DSP.v._4.segments) /* scan next command if no SR check needed */
		{
			int32_t px_dx, py_dy;
			int32_t x_scroll, y_scroll;

			/* linear interpolation (lerp) between projected points */
			px_dx = ShiftLeft32s((DSP.v._4.view_xofs2 - DSP.v._4.view_xofs1) * DSP4Inverse(DSP.v._4.segments), 1);
			py_dy = ShiftLeft32s((DSP.v._4.view_yofs2 - DSP.v._4.view_yofs1) * DSP4Inverse(DSP.v._4.segments), 1);

			/* starting step values */
			x_scroll = DSP4SignExtend16s(DSP.v._4.poly_cx[0][0] + DSP.v._4.view_xofs1);
			y_scroll = DSP4SignExtend16s(-DSP.v._4.viewport_bottom + DSP.v._4.view_yofs1 + DSP.v._4.view_yofsenv + DSP.v._4.poly_cx[1][0] - DSP.v._4.world_yofs);

			for (DSP.v._4.lcv = 0; DSP.v._4.lcv < DSP.v._4.segments; DSP.v._4.lcv++) /* rasterize line */
			{
				/* 1. HDMA memory pointer (bg2) */
				/* 2. vertical scroll offset ($2110) */
				/* 3. horizontal scroll offset ($210F) */
				DSP4Write16s(DSP.v._4.poly_ptr[0][0]);
				DSP4Write16s((int16_t) ShiftRight32s(y_scroll + 0x8000, 16));
				DSP4Write16s((int16_t) ShiftRight32s(x_scroll + 0x8000, 16));

				/* update memory address */
				DSP.v._4.poly_ptr[0][0] -= 4;

				/* update screen values */
				x_scroll += px_dx;
				y_scroll += py_dy;
			}
		}

		/* Post-update */

		/* update new viewer (x, y, scroll) to last raster line drawn */
		DSP.v._4.view_x1 = DSP.v._4.view_x2;
		DSP.v._4.view_y1 = DSP.v._4.view_y2;
		DSP.v._4.view_xofs1 = DSP.v._4.view_xofs2;
		DSP.v._4.view_yofs1 = DSP.v._4.view_yofs2;

		/* command check */

		/* scan next command */
		DSP.v._4.in_count = 2;
		DSP4Wait(2);
		return;

	resume2:
		/* check for opcode termination */
		DSP.v._4.distance = DSP4Read16s();

		if (DSP.v._4.distance == -0x8000)
			break;

		/* already have 2 bytes in queue */
		DSP.v._4.in_count = 10;
		DSP4Wait(3);
		return;

	resume3:
		/* inspect inputs */
		DSP.v._4.view_y2 = DSP4Read16s();
		DSP.v._4.view_dy = (int16_t) ShiftRight32s(DSP4Read16s() * DSP.v._4.distance, 15);
		DSP.v._4.view_x2 = DSP4Read16s();
		DSP.v._4.view_dx = (int16_t) ShiftRight32s(DSP4Read16s() * DSP.v._4.distance, 15);
	} while (1);

	DSP.v._4.waiting4command = true;
}

static void DSP4Op11(int16_t A, int16_t B, int16_t C, int16_t D, int16_t* M)
{
	/* 0x155 = 341 = Horizontal Width of the Screen */
	*M = (int16_t) ((ShiftRight32s(A * 0x0155, 2) & 0xf000) | (ShiftRight32s(B * 0x0155, 6) & 0x0f00) | (ShiftRight32s(C * 0x0155, 10) & 0x00f0) | (ShiftRight32s(D * 0x0155, 14) & 0x000f));
}

static void DSP4SetByteInternal(void)
{
	/* clear pending read */
	if (DSP.v._4.out_index < DSP.v._4.out_count)
	{
		DSP.v._4.out_index++;
		return;
	}

	if (DSP.v._4.waiting4command)
	{
		if (DSP.v._4.half_command)
		{
			DSP.v._4.command |= (DSP.v._4.byte << 8);
			DSP.v._4.in_index = 0;
			DSP.v._4.waiting4command = false;
			DSP.v._4.half_command = false;
			DSP.v._4.out_count = 0;
			DSP.v._4.out_index = 0;
			DSP.v._4.Logic = 0;

			switch (DSP.v._4.command)
			{
				case 0x0003:
				case 0x0005:
				case 0x0006:
				case 0x000e:
					DSP.v._4.in_count = 0;
					break;
				case 0x0000:
					DSP.v._4.in_count = 4;
					break;
				case 0x000a:
				case 0x000b:
					DSP.v._4.in_count = 6;
					break;
				case 0x0011:
					DSP.v._4.in_count = 8;
					break;
				case 0x0009:
					DSP.v._4.in_count = 14;
					break;
				case 0x0007:
					DSP.v._4.in_count = 34;
					break;
				case 0x0010:
					DSP.v._4.in_count = 36;
					break;
				case 0x000d:
					DSP.v._4.in_count = 42;
					break;
				case 0x0001:
					DSP.v._4.in_count = 44;
					break;
				case 0x000f:
					DSP.v._4.in_count = 46;
					break;
				case 0x0008:
					DSP.v._4.in_count = 90;
					break;
				default:
					DSP.v._4.waiting4command = true;
					break;
			}
		}
		else
		{
			DSP.v._4.command = DSP.v._4.byte;
			DSP.v._4.half_command = true;
		}
	}
	else
	{
		DSP.v._4.parameters[DSP.v._4.in_index] = DSP.v._4.byte;
		DSP.v._4.in_index++;
	}

	if (DSP.v._4.waiting4command || DSP.v._4.in_count != DSP.v._4.in_index)
		return;

	/* Actually execute the command */
	DSP.v._4.waiting4command = true;
	DSP.v._4.out_index = 0;
	DSP.v._4.in_index = 0;

	switch (DSP.v._4.command)
	{
		case 0x0000: /* 16-bit multiplication */
		{
			int16_t multiplier = DSP4Read16s();
			int16_t multiplicand = DSP4Read16s();
			int32_t product = ShiftRight32s(ShiftLeft32s(multiplicand * multiplier, 1), 1);
			DSP4ClearOut();
			DSP4Write16s(product);
			DSP4Write16s((int16_t) ShiftRight32s(product, 16));
			break;
		}
		case 0x0001: /* single-player track projection */
			DSP4Op01();
			break;
		case 0x0003: /* single-player selection */
			DSP4Op03();
			break;
		case 0x0005: /* clear OAM */
			DSP4Op05();
			break;
		case 0x0006: /* transfer OAM */
			DSP4Op06();
			break;
		case 0x0007: /* single-player track turnoff projection */
			DSP4Op07();
			break;
		case 0x0008: /* solid polygon projection */
			DSP4Op08();
			break;
		case 0x0009: /* sprite projection */
			DSP4Op09();
			break;
		case 0x000A: /* unknown */
		{
			int16_t in2a, out1a, out2a, out3a, out4a;
			DSP4Read16s();
			in2a = DSP4Read16s();
			DSP4Read16s();
			DSP4Op0a(in2a, &out2a, &out1a, &out4a, &out3a);
			DSP4ClearOut();
			DSP4Write16s(out1a);
			DSP4Write16s(out2a);
			DSP4Write16s(out3a);
			DSP4Write16s(out4a);
			break;
		}
		case 0x000B: /* set OAM */
		{
			int16_t sp_x    = DSP4Read16s();
			int16_t sp_y    = DSP4Read16s();
			int16_t sp_attr = DSP4Read16s();
			DSP4ClearOut();
			DSP4Op0b(sp_x, sp_y, sp_attr, 0, 1);
			break;
		}
		case 0x000D: /* multi-player track projection */
			DSP4Op0d();
			break;
		case 0x000E: /* multi-player selection */
			DSP4Op0e();
			break;
		case 0x000F: /* single-player track projection with lighting */
			DSP4Op0f();
			break;
		case 0x0010: /* single-player track turnoff projection with lighting */
			DSP4Op10();
			break;
		case 0x0011: /* unknown: horizontal mapping command */
		{
			int16_t m;
			int16_t d = DSP4Read16s();
			int16_t c = DSP4Read16s();
			int16_t b = DSP4Read16s();
			int16_t a = DSP4Read16s();
			DSP4Op11(a, b, c, d, &m);
			DSP4ClearOut();
			DSP4Write16s(m);
			break;
		}
		default:
			break;
	}
}

static void DSP4GetByteInternal(void)
{
	if (!DSP.v._4.out_count)
	{
		DSP.v._4.byte = 0xff;
		return;
	}

	DSP.v._4.byte = (uint8_t) DSP.v._4.output[DSP.v._4.out_index & 0x1ff];
	DSP.v._4.out_index++;

	if (DSP.v._4.out_count == DSP.v._4.out_index)
		DSP.v._4.out_count = 0;
}

void DSP4SetByte(uint8_t byte, uint16_t address)
{
	if (address >= DSP.boundary)
		return;

	DSP.v._4.byte = byte;
	DSP.v._4.address = address;
	DSP4SetByteInternal();
}

uint8_t DSP4GetByte(uint16_t address)
{
	if (address >= DSP.boundary)
		return 0x80;

	DSP.v._4.address = address;
	DSP4GetByteInternal();
	return DSP.v._4.byte;
}
