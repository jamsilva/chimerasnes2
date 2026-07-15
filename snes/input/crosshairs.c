#include "new/input.h"

#include "gfx.h"

/* Pack a character of a line into 2 bits using (c & 3) >> 1 mapping
 * 0 = '\0', ' ', '`'; 1 = unused; 2 = '.'; 3 = '#' */
#define __(line, i) ((uint32_t) ((line)[i] & 3) << (i << 1))

#define _(line)                                                 \
	__(line,  0) | __(line,  1) | __(line,  2) | __(line,  3) | \
	__(line,  4) | __(line,  5) | __(line,  6) | __(line,  7) | \
	__(line,  8) | __(line,  9) | __(line, 10) | __(line, 11) | \
	__(line, 12) | __(line, 13) | __(line, 14) | __(line, 15)

static const uint32_t crosshairs[17][15] =
{// Crosshair 1 (the classic small dot)
 {_("`              "),
  _("               "),
  _("               "),
  _("               "),
  _("               "),
  _("               "),
  _("               "),
  _("       #.      "),
  _("               "),
  _("               "),
  _("               "),
  _("               "),
  _("               "),
  _("               "),
  _("               ")},
 // Crosshair 2 (a standard cross)
 {_("`              "),
  _("               "),
  _("               "),
  _("      .#.      "),
  _("      .#.      "),
  _("    ...#...    "),
  _("    #######    "),
  _("    ...#...    "),
  _("      .#.      "),
  _("      .#.      "),
  _("               "),
  _("               "),
  _("               "),
  _("               "),
  _("               ")},
 // Crosshair 3 (a standard cross)
 {_("`     .#.      "),
  _("      .#.      "),
  _("      .#.      "),
  _("      .#.      "),
  _("      .#.      "),
  _("      .#.      "),
  _(".......#......."),
  _("###############"),
  _(".......#......."),
  _("      .#.      "),
  _("      .#.      "),
  _("      .#.      "),
  _("      .#.      "),
  _("      .#.      "),
  _("      .#.      ")},
 // Crosshair 4 (an X)
 {_("`              "),
  _("               "),
  _("               "),
  _("    .     .    "),
  _("   .#.   .#.   "),
  _("    .#. .#.    "),
  _("     .#.#.     "),
  _("      .#.      "),
  _("     .#.#.     "),
  _("    .#. .#.    "),
  _("   .#.   .#.   "),
  _("    .     .    "),
  _("               "),
  _("               "),
  _("               ")},
 // Crosshair 5 (an X)
 {_("`.           . "),
  _(".#.         .#."),
  _(" .#.       .#. "),
  _("  .#.     .#.  "),
  _("   .#.   .#.   "),
  _("    .#. .#.    "),
  _("     .#.#.     "),
  _("      .#.      "),
  _("     .#.#.     "),
  _("    .#. .#.    "),
  _("   .#.   .#.   "),
  _("  .#.     .#.  "),
  _(" .#.       .#. "),
  _(".#.         .#."),
  _(" .           . ")},
 // Crosshair 6 (a combo)
 {_("`              "),
  _("               "),
  _("               "),
  _("               "),
  _("    #  .  #    "),
  _("     # . #     "),
  _("      #.#      "),
  _("    ...#...    "),
  _("      #.#      "),
  _("     # . #     "),
  _("    #  .  #    "),
  _("               "),
  _("               "),
  _("               "),
  _("               ")},
 // Crosshair 7 (a combo)
 {_("`      .       "),
  _(" #     .     # "),
  _("  #    .    #  "),
  _("   #   .   #   "),
  _("    #  .  #    "),
  _("     # . #     "),
  _("      #.#      "),
  _(".......#......."),
  _("      #.#      "),
  _("     # . #     "),
  _("    #  .  #    "),
  _("   #   .   #   "),
  _("  #    .    #  "),
  _(" #     .     # "),
  _("       .       ")},
 // Crosshair 8 (a diamond cross)
 {_("`      #       "),
  _("      #.#      "),
  _("     # . #     "),
  _("    #  .  #    "),
  _("   #   .   #   "),
  _("  #    .    #  "),
  _(" #     .     # "),
  _("#......#......#"),
  _(" #     .     # "),
  _("  #    .    #  "),
  _("   #   .   #   "),
  _("    #  .  #    "),
  _("     # . #     "),
  _("      #.#      "),
  _("       #       ")},
 // Crosshair 9 (a circle cross)
 {_("`     ###      "),
  _("    ## . ##    "),
  _("   #   .   #   "),
  _("  #    .    #  "),
  _(" #     .     # "),
  _(" #     .     # "),
  _("#      .      #"),
  _("#......#......#"),
  _("#      .      #"),
  _(" #     .     # "),
  _(" #     .     # "),
  _("  #    .    #  "),
  _("   #   .   #   "),
  _("    ## . ##    "),
  _("      ###      ")},
 // Crosshair 10 (a square cross)
 {_("`     .#.      "),
  _("      .#.      "),
  _("      .#.      "),
  _("   ....#....   "),
  _("   .#######.   "),
  _("   .#     #.   "),
  _("....#     #...."),
  _("#####     #####"),
  _("....#     #...."),
  _("   .#     #.   "),
  _("   .#######.   "),
  _("   ....#....   "),
  _("      .#.      "),
  _("      .#.      "),
  _("      .#.      ")},
 // Crosshair 11 (an interrupted cross)
 {_("`     .#.      "),
  _("      .#.      "),
  _("      .#.      "),
  _("      .#.      "),
  _("      .#.      "),
  _("               "),
  _(".....     ....."),
  _("#####     #####"),
  _(".....     ....."),
  _("               "),
  _("      .#.      "),
  _("      .#.      "),
  _("      .#.      "),
  _("      .#.      "),
  _("      .#.      ")},
 // Crosshair 12 (an interrupted X)
 {_("`.           . "),
  _(".#.         .#."),
  _(" .#.       .#. "),
  _("  .#.     .#.  "),
  _("   .#.   .#.   "),
  _("               "),
  _("               "),
  _("               "),
  _("               "),
  _("               "),
  _("   .#.   .#.   "),
  _("  .#.     .#.  "),
  _(" .#.       .#. "),
  _(".#.         .#."),
  _(" .           . ")},
 // Crosshair 13 (an interrupted combo)
 {_("`      .       "),
  _(" #     .     # "),
  _("  #    .    #  "),
  _("   #   .   #   "),
  _("    #  .  #    "),
  _("               "),
  _("               "),
  _(".....     ....."),
  _("               "),
  _("               "),
  _("    #  .  #    "),
  _("   #   .   #   "),
  _("  #    .    #  "),
  _(" #     .     # "),
  _("       .       ")},
 // Crosshair 14
 {_("`####     #### "),
  _("#....     ....#"),
  _("#.           .#"),
  _("#.           .#"),
  _("#.           .#"),
  _("       #       "),
  _("       #       "),
  _("     #####     "),
  _("       #       "),
  _("       #       "),
  _("#.           .#"),
  _("#.           .#"),
  _("#.           .#"),
  _("#....     ....#"),
  _(" ####     #### ")},
 // Crosshair 15
 {_("`  .#     #.   "),
  _("   .#     #.   "),
  _("   .#     #.   "),
  _("....#     #...."),
  _("#####     #####"),
  _("               "),
  _("               "),
  _("               "),
  _("               "),
  _("               "),
  _("#####     #####"),
  _("....#     #...."),
  _("   .#     #.   "),
  _("   .#     #.   "),
  _("   .#     #.   ")},
 // Crosshair 16
 {_("`      #       "),
  _("       #       "),
  _("       #       "),
  _("   ....#....   "),
  _("   .   #   .   "),
  _("   .   #   .   "),
  _("   .   #   .   "),
  _("###############"),
  _("   .   #   .   "),
  _("   .   #   .   "),
  _("   .   #   .   "),
  _("   ....#....   "),
  _("       #       "),
  _("       #       "),
  _("       #       ")}};

#undef _
#undef __

static uint16_t GetCrosshairColor(uint8_t color)
{
	switch (color)
	{
		case CROSSHAIR_BLACK:
			return BUILD_PIXEL(0,  0,  0);
		case CROSSHAIR_DARK_GRAY:
			return BUILD_PIXEL(8,  8,  8);
		case CROSSHAIR_GRAY:
			return BUILD_PIXEL(16, 16, 16);
		case CROSSHAIR_LIGHT_GRAY:
			return BUILD_PIXEL(23, 23, 23);
		case CROSSHAIR_WHITE:
			return BUILD_PIXEL(31, 31, 31);
		case CROSSHAIR_RED:
			return BUILD_PIXEL(31, 0,  0);
		case CROSSHAIR_ORANGE:
			return BUILD_PIXEL(31, 16, 0);
		case CROSSHAIR_YELLOW:
			return BUILD_PIXEL(31, 31, 0);
		case CROSSHAIR_GREEN:
			return BUILD_PIXEL(0,  31, 0);
		case CROSSHAIR_CYAN:
			return BUILD_PIXEL(0,  31, 31);
		case CROSSHAIR_SKY:
			return BUILD_PIXEL(0,  23, 31);
		case CROSSHAIR_BLUE:
			return BUILD_PIXEL(0,  0,  31);
		case CROSSHAIR_VIOLET:
			return BUILD_PIXEL(23, 0,  31);
		case CROSSHAIR_MAGENTA:
			return BUILD_PIXEL(31, 0,  31);
		case CROSSHAIR_PURPLE:
			return BUILD_PIXEL(31, 0,  16);
		case CROSSHAIR_TRANSPARENT:
		default:
			return 0;
	}
}

void DrawCrosshair(SCrosshairInfo* crosshair, int16_t x, int16_t y)
{
	const uint32_t* crosshairData;
	int16_t r, rShift, c, cShift, rowWidth;
	uint16_t fg, bg, w, h;

	if (!crosshair->index || !IPPU.RenderThisFrame)
		return;

	crosshairData = crosshairs[crosshair->index - 1];
	w = SNES_WIDTH;
	h = PPU.ScreenHeight;
	x -= 7;
	y -= 7;

	if (IPPU.DoubleWidthPixels)
	{
		cShift = 1;
		x <<= 1;
		w <<= 1;
	}
	else
		cShift = 0;

	if (IPPU.DoubleHeightPixels)
	{
		rShift = 1;
		y <<= 1;
		h <<= 1;
	}
	else
		rShift = 0;

	if (crosshair->fgColor == 0 && crosshair->bgColor == 0) /* If both are transparent, nothing to draw */
		return;

	fg = GetCrosshairColor(crosshair->fgColor);
	bg = GetCrosshairColor(crosshair->bgColor);
	rowWidth = 15 << cShift;

	for (r = 0; r < (15 << rShift); r++)
	{
		uint16_t* s;
		uint32_t line;

		if (y + r < 0)
			continue;

		if (y + r >= h)
			break;

		s = (uint16_t*) (GFX.Screen + (y + r) * GFX.RealPPL) + x;
		line = crosshairData[r >> rShift];

		for (c = 0; c < rowWidth; c++, s++)
		{
			uint8_t pixel;

			if (x + c < 0 || s < (uint16_t*) GFX.Screen)
				continue;

			if (x + c >= w)
				break;

			pixel = (line >> ((c >> cShift) << 1)) & 3;

			if (pixel == ('#' & 3) && crosshair->fgColor)
				*s = fg;
			else if (pixel == ('.' & 3) && crosshair->bgColor)
				*s = bg;
		}
	}
}
