#include "new/seta.h"

#include "memmap.h"

typedef struct
{
	int8_t x : 4;
	int8_t y : 4;
} SCoordinates;

static const SCoordinates MoveTable[8 * 2][8] = /* {x, y} pairs; {0, 0} marks end of list */
{{{ 0,  1}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}},  /* Pawn: one forward */
 {{ 1,  1}, { 0,  1}, {-1,  1}, { 1,  0}, {-1,  0}, { 0, -1}, { 0,  0}, { 0,  0}},  /* - Promoted: same as Gold general */
 {{ 0,  3}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}},  /* Lance: any forward */
 {{ 1,  1}, { 0,  1}, {-1,  1}, { 1,  0}, {-1,  0}, { 0, -1}, { 0,  0}, { 0,  0}},  /* - Promoted: same as Gold general */
 {{ 1,  2}, {-1,  2}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}},  /* Knight: one sideways, two forward */
 {{ 1,  1}, { 0,  1}, {-1,  1}, { 1,  0}, {-1,  0}, { 0, -1}, { 0,  0}, { 0,  0}},  /* - Promoted: same as Gold general */
 {{ 1,  1}, { 0,  1}, {-1,  1}, { 1, -1}, {-1, -1}, { 0,  0}, { 0,  0}, { 0,  0}},  /* Silver general: one diagonal, one forward */
 {{ 1,  1}, { 0,  1}, {-1,  1}, { 1,  0}, {-1,  0}, { 0, -1}, { 0,  0}, { 0,  0}},  /* - Promoted: same as Gold general */
 {{ 1,  1}, { 0,  1}, {-1,  1}, { 1,  0}, {-1,  0}, { 0, -1}, { 0,  0}, { 0,  0}},  /* Gold general: one forward, one sideways or one backward */
 {{ 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}},  /* - Promoted: N/A */
 {{ 3,  3}, {-3,  3}, { 3, -3}, {-3, -3}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}},  /* Bishop: any diagonal */
 {{ 3,  3}, { 0,  1}, {-3,  3}, { 1,  0}, {-1,  0}, { 3, -3}, { 0, -1}, {-3, -3}},  /* - Promoted: Bishop + King */
 {{ 0,  3}, { 3,  0}, {-3,  0}, { 0, -3}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}},  /* Rook: any vertical, horizontal */
 {{ 1,  1}, { 0,  3}, {-1,  1}, { 3,  0}, {-3,  0}, { 1, -1}, { 0, -3}, {-1, -1}},  /* - Promoted: Rook + King */
 {{ 1,  1}, { 0,  1}, {-1,  1}, { 1,  0}, {-1,  0}, { 1, -1}, { 0, -1}, {-1, -1}},  /* King: one any direction */
 {{ 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}}}; /* - Promoted: N/A */

static void ST011Command(void);

static void ST011Op01A(void)
{
	uint8_t lcv;

	if (ST011.DMACount--)
		ST011.Board[ST011.DMAIndex++] = ST011.DR;

	if (ST011.DMACount != 0)
		return;

	for (lcv = 0; lcv < 11; lcv++)
		ST011.Board[lcv] = 0;

	for (lcv = 11; lcv < 21; lcv++)
		ST011.Board[lcv] = 0x80;

	ST011.King1 = ST011.Board[126 + 21];
	ST011.King2 = ST011.Board[127 + 21];
	ST011.RunST011 = ST011Command;
	ST011.SR = 0xc4;
}

static void ST011Op01(void)
{
	ST011.DMACount = 128;
	ST011.DMAIndex = 21;
	ST011.RunST011 = ST011Op01A;
	ST011.SR = 0xa4;
}

static void ST011Op02A(void)
{
	if (ST011.DMACount--)
		ST011.DR = Memory->SRAM[ST011.DMAIndex--];

	if (ST011.DMACount != 0)
		return;

	ST011.RunST011 = ST011Command;
	ST011.SR = 0xc4;
}

static void ST011Op02(void)
{
	switch (ST011.InputLength--)
	{
		case 4:
			ST011.DMAIndex = ST011.DR;
			break;
		case 3:
			ST011.DMAIndex |= ST011.DR << 8;
			break;
		case 2:
			ST011.DMACount = ST011.DR;
			break;
		case 1:
			ST011.DMACount |= ST011.DR << 8;
			ST011.RunST011 = ST011Op02A;
			ST011.SR = 0xa4;
			break;
	}
}

static uint16_t ST011ProjectMoves(uint8_t color, bool valid)
{
	uint16_t index;
	uint8_t  row, col;
	int8_t   dir;

	if (!valid)
	{
		memset(Memory->SRAM + 0x9f, 0, 0x83);
		index = 0x121 - 21;
	}
	else
		index = 0x556;

	if (color == 0x20)
		dir =  1;
	else
		dir = -1;

	for (row = 0; row < 9; row++)
	{
		for (col = 0; col < 10; col++)
		{
			uint8_t lcv_move = 0;
			uint8_t shogi_piece = ST011.Board[row * 10 + col + 21];
			SCoordinates move_list[9];

			if (col == 9 || shogi_piece == 0x00 || (shogi_piece & ~0x1f) != color)
				continue;

			memcpy(move_list,     MoveTable[(shogi_piece >> 1) & 0xf], sizeof(SCoordinates) * 8);
			memset(move_list + 8, 0,                                   sizeof(SCoordinates));

			while (move_list[lcv_move].x || move_list[lcv_move].y)
			{
				int8_t pos_x, pos_y;
				uint8_t lcv_steps = 1;

				if (Abs8s(move_list[lcv_move].x) == 3)
				{
					lcv_steps = 9;
					move_list[lcv_move].x = Sign8s(move_list[lcv_move].x);
				}

				if (Abs8s(move_list[lcv_move].y) == 3)
				{
					lcv_steps = 9;
					move_list[lcv_move].y = Sign8s(move_list[lcv_move].y);
				}

				pos_x = col;
				pos_y = row;

				while (lcv_steps--)
				{
					pos_x +=  move_list[lcv_move].x;
					pos_y += (move_list[lcv_move].y * dir);

					if (valid)
					{
						if (pos_x < 0 || pos_x > 8 || pos_y < 0 || pos_y > 8)
							break;

						if ((ST011.Board[pos_y * 10 + pos_x + 21] & ~0x1f) == color)
							break;

						Write16u(Memory->SRAM + index,         21 + row   * 10 + col);
						Write16u(Memory->SRAM + index + 0x418, 21 + pos_y * 10 + pos_x);

						if (pos_y >= 6)
							Memory->SRAM[index + 0x418] |= 0x80;

						index += 2;
					}
					else
						Memory->SRAM[index - pos_y * 10 - pos_x] = 0x80;

					if (ST011.Board[pos_y * 10 + pos_x + 21])
						break;
				}

				lcv_move += 2;
			}
		}
	}

	return (index - 0x556) >> 1;
}

static void ST011UnknownOpOutputs(void)
{
	Write32u(Memory->SRAM + 0x12c, 0);
	ST011.RunST011 = ST011Command;
	ST011.SR = 0xc4;
}

static void ST011Op04(void)
{
	ST011ProjectMoves(0x40, false);
	ST011UnknownOpOutputs();
}

static void ST011Op05(void)
{
	ST011ProjectMoves(0x20, false);
	ST011UnknownOpOutputs();
}

static void ST011Op0e(void)
{
	Write16u(Memory->SRAM + 0x12c, ST011ProjectMoves(0x20, true));
	ST011.RunST011 = ST011Command;
	ST011.SR = 0xc4;
}

static void ST011Command(void)
{
	ST011.SR = 0x84; /* busy */

	switch (ST011.DR)
	{
		case 0x01: /* Download shogi playboard to on-board memory */
			ST011Op01();
			break;
		case 0x02: /* Upload shogi analysis data to outside memory */
			ST011.InputLength = 4;
			ST011.RunST011 = ST011Op02;
			break;
		case 0x04: /* Project all moves of player color $40 */
			ST011Op04();
			break;
		case 0x05: /* Project all moves of player color $20 */
			ST011Op05();
			break;
		case 0x0E: /* List valid moves of player color $20 */
			ST011Op0e();
			break;
		default:   /* Unknown ops */
			ST011UnknownOpOutputs();
			break;
	}
}

uint8_t ST011Get(uint32_t address)
{
	address &= 0xffff;

	if (address == 0)
		ST011.RunST011();

	if (address == 0x01)
		return ST011.SR;
	else if (address < 0x1000)
		ST011.DR = Memory->SRAM[address & 0xfff];

	return ST011.DR;
}

void ST011Set(uint8_t byte, uint32_t address)
{
	address &= 0xffff;
	ST011.DR = byte;

	if (address == 0)
		ST011.RunST011();

	if (address < 0x1000)
		Memory->SRAM[address & 0xfff] = byte;
}

void ST011ResetRun(bool load)
{
	ST011.RunST011 = ST011Command;

	if (!load)
		return;

	switch ((ST011.DR << 8) | ST011.SR)
	{
		case 0x01a4:
			ST011.RunST011 = ST011Op01A;
			return;
		case 0x0284:
			ST011.RunST011 = ST011Op02;
			return;
		case 0x02a4:
			ST011.RunST011 = ST011Op02A;
			return;
		default:
			return;
	}
}
