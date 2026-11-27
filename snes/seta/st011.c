#include "new/seta.h"

#include "memmap.h"

typedef struct
{
	int8_t x : 4;
	int8_t y : 4;
} SCoordinates;

enum
{
	ST011_STATE_COMMAND = 0,
	ST011_STATE_OP01A,
	ST011_STATE_OP02,
	ST011_STATE_OP02A
};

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

	ST011.RunState = ST011_STATE_COMMAND;
	ST011.RunST011 = ST011Command;
	ST011.SR = 0xc4;
}

static void ST011Op01(void)
{
	ST011.DMACount = 128;
	ST011.DMAIndex = 21;
	ST011.RunState = ST011_STATE_OP01A;
	ST011.RunST011 = ST011Op01A;
	ST011.SR = 0xa4;
}

static void ST011Op02A(void)
{
	if (ST011.DMACount--)
		ST011.DR = Memory->SRAM[ST011.DMAIndex--];

	if (ST011.DMACount != 0)
		return;

	ST011.RunState = ST011_STATE_COMMAND;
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
			ST011.RunState = ST011_STATE_OP02A;
			ST011.RunST011 = ST011Op02A;
			ST011.SR = 0xa4;
			break;
	}
}

static bool ST011IsKingSafe(uint8_t color, uint8_t king_pos)
{
	static const int8_t   StepX[]     = {  1,  0, -1,  1, -1,  1,  0, -1 };
	static const int8_t   StepY[]     = {  1,  1,  1,  0,  0, -1, -1, -1 };
	static const uint16_t StepMask[]  = { 0x7BEA, 0x7BEF, 0x7BEA, 0x7BAA, 0x7BAA, 0x6C40, 0x7800, 0x6C40 };
	static const uint16_t SlideMask[] = { 0x0C00, 0x3004, 0x0C00, 0x3000, 0x3000, 0x0C00, 0x3000, 0x0C00 };

	uint8_t  enemy = (color == 0x20) ? 0x40 : 0x20;
	int8_t   dir   = (color == 0x20) ? 1 : -1;
	uint8_t  kx8, d;
	uint32_t ky32;
	int8_t   kx, ky, dx;

	if (!king_pos)
		return true;

	divmod(king_pos - 21, 10, &ky32, &kx8);
	kx = (int8_t) kx8;
	ky = (int8_t) ky32;

	for (dx = -1; dx <= 1; dx += 2)
	{
		int8_t nx = kx + dx;
		int8_t ny = ky + 2 * dir;

		if (nx >= 0 && nx <= 8 && ny >= 0 && ny <= 8)
		{
			uint8_t p = ST011.Board[ny * 10 + nx + 21];

			if (p && (p & ~0x1f) == enemy && ((p >> 1) & 0xf) == 4)
				return false;
		}
	}

	for (d = 0; d < 8; d++)
	{
		int8_t  x = kx;
		int8_t  y = ky;
		uint8_t step;

		for (step = 1; step <= 8; step++)
		{
			uint8_t p;
			x += StepX[d];
			y += StepY[d] * dir;

			if (x < 0 || x > 8 || y < 0 || y > 8)
				break;

			p = ST011.Board[y * 10 + x + 21];

			if (!p)
				continue;

			if ((p & ~0x1f) == enemy)
			{
				uint16_t bit = BIT_AT((p >> 1) & 0xf);

				if (step == 1 ? (StepMask[d] & bit) : (SlideMask[d] & bit))
					return false;
			}

			break;
		}
	}

	return true;
}

static uint16_t ST011ProjectMoves(uint8_t color, bool valid)
{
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

	uint16_t index;
	uint8_t  row, col;
	uint8_t  king_pos = 0;
	int8_t   dir;

	if (!valid)
	{
		memset(Memory->SRAM + 0x9f, 0, 0x83);
		index = 0x121 - 21;
	}
	else
	{
		uint8_t i;
		index = 0x556;

		for (i = 21; i < 111; i++)
		{
			uint8_t p = ST011.Board[i];

			if (p && (p & ~0x1f) == color && ((p >> 1) & 0xf) == 14)
			{
				king_pos = i;
				break;
			}
		}
	}

	if (color == 0x20)
		dir =  1;
	else
		dir = -1;

	for (row = 0; row < 9; row++)
	{
		for (col = 0; col < 10; col++)
		{
			uint8_t      lcv_move    = 0;
			uint8_t      src_idx     = row * 10 + col + 21;
			uint8_t      shogi_piece = ST011.Board[src_idx];
			uint8_t      piece_type  = (shogi_piece >> 1) & 0xf;
			SCoordinates move_list[9];

			if (col == 9 || shogi_piece == 0x00 || (shogi_piece & ~0x1f) != color)
				continue;

			memcpy(move_list,     MoveTable[piece_type], sizeof(SCoordinates) * 8);
			memset(move_list + 8, 0,                     sizeof(SCoordinates));

			while (move_list[lcv_move].x || move_list[lcv_move].y)
			{
				int8_t  pos_x, pos_y;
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
					uint8_t dst_idx, target;
					pos_x +=  move_list[lcv_move].x;
					pos_y += (move_list[lcv_move].y * dir);

					if (valid)
					{
						if (pos_x < 0 || pos_x > 8 || pos_y < 0 || pos_y > 8)
							break;

						dst_idx = pos_y * 10 + pos_x + 21;
						target  = ST011.Board[dst_idx];

						if ((target & ~0x1f) == color)
							break;

						ST011.Board[dst_idx] = shogi_piece;
						ST011.Board[src_idx] = 0;

						if (ST011IsKingSafe(color, (piece_type == 14) ? dst_idx : king_pos))
						{
							Write16u(Memory->SRAM + index,         src_idx);
							Write16u(Memory->SRAM + index + 0x418, dst_idx);

							if (pos_y >= 6)
								Memory->SRAM[index + 0x418] |= 0x80;

							index += 2;
						}

						ST011.Board[src_idx] = shogi_piece;
						ST011.Board[dst_idx] = target;

						if (target)
							break;
					}
					else
					{
						Memory->SRAM[index - pos_y * 10 - pos_x] = 0x80;

						if (ST011.Board[pos_y * 10 + pos_x + 21])
							break;
					}
				}

				lcv_move++;
			}
		}
	}

	return (index - 0x556) >> 1;
}

static void ST011UnknownOpOutputs(void)
{
	Write32u(Memory->SRAM + 0x12c, 0);
	ST011.RunState = ST011_STATE_COMMAND;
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
	ST011.RunState = ST011_STATE_COMMAND;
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
			ST011.RunState = ST011_STATE_OP02;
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
	if (!load)
		ST011.RunState = ST011_STATE_COMMAND;

	switch (ST011.RunState)
	{
		case ST011_STATE_OP01A:
			ST011.RunST011 = ST011Op01A;
			return;
		case ST011_STATE_OP02:
			ST011.RunST011 = ST011Op02;
			return;
		case ST011_STATE_OP02A:
			ST011.RunST011 = ST011Op02A;
			return;
		default:
			ST011.RunST011 = ST011Command;
			return;
	}
}
