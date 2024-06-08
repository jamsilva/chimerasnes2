#include "new/seta.h"

#include "memmap.h"

/* (x, y) */
#define MOVE_UUL   -1, -20
#define MOVE_UL    -1, -10
#define MOVE_ULAll -9,  -9
#define MOVE_U      0, -10
#define MOVE_UAll   0,  -9
#define MOVE_UR     1, -10
#define MOVE_URAll  9,  -9
#define MOVE_UUR    1, -20
#define MOVE_L     -1,   0
#define MOVE_LAll  -9,   0
#define MOVE_R      1,   0
#define MOVE_RAll   9,   0
#define MOVE_DDL   -1,  20
#define MOVE_DL    -1,  10
#define MOVE_DLAll -9,   9
#define MOVE_D      0,  10
#define MOVE_DAll   0,   9
#define MOVE_DR     1,  10
#define MOVE_DRAll  9,   9
#define MOVE_DDR    1,  20
#define MOVE_NONE 127, 127

static const int8_t MoveTable[8 * 2][9 * 2] =
{
	{ MOVE_D,     MOVE_NONE,  MOVE_NONE,  MOVE_NONE,  MOVE_NONE, MOVE_NONE,  MOVE_NONE, MOVE_NONE,  MOVE_NONE }, /* Pawn: one forward */
	{ MOVE_DR,    MOVE_D,     MOVE_DL,    MOVE_R,     MOVE_L,    MOVE_U,     MOVE_NONE, MOVE_NONE,  MOVE_NONE }, /* - Promoted: same as Gold general */
	{ MOVE_DAll,  MOVE_NONE,  MOVE_NONE,  MOVE_NONE,  MOVE_NONE, MOVE_NONE,  MOVE_NONE, MOVE_NONE,  MOVE_NONE }, /* Lance: any forward */
	{ MOVE_DR,    MOVE_D,     MOVE_DL,    MOVE_R,     MOVE_L,    MOVE_U,     MOVE_NONE, MOVE_NONE,  MOVE_NONE }, /* - Promoted: same as Gold general */
	{ MOVE_DDR,   MOVE_DDL,   MOVE_NONE,  MOVE_NONE,  MOVE_NONE, MOVE_NONE,  MOVE_NONE, MOVE_NONE,  MOVE_NONE }, /* Knight: one sideways, two forward */
	{ MOVE_DR,    MOVE_D,     MOVE_DL,    MOVE_R,     MOVE_L,    MOVE_U,     MOVE_NONE, MOVE_NONE,  MOVE_NONE }, /* - Promoted: same as Gold general */
	{ MOVE_DR,    MOVE_D,     MOVE_DL,    MOVE_UR,    MOVE_UL,   MOVE_NONE,  MOVE_NONE, MOVE_NONE,  MOVE_NONE }, /* Silver general: one diagonal, one forward */
	{ MOVE_DR,    MOVE_D,     MOVE_DL,    MOVE_R,     MOVE_L,    MOVE_U,     MOVE_NONE, MOVE_NONE,  MOVE_NONE }, /* - Promoted: same as Gold general */
	{ MOVE_DR,    MOVE_D,     MOVE_DL,    MOVE_R,     MOVE_L,    MOVE_U,     MOVE_NONE, MOVE_NONE,  MOVE_NONE }, /* Gold general: one forward, one sideways or one backward */
	{ MOVE_NONE,  MOVE_NONE,  MOVE_NONE,  MOVE_NONE,  MOVE_NONE, MOVE_NONE,  MOVE_NONE, MOVE_NONE,  MOVE_NONE }, /* - Promoted: N/A */
	{ MOVE_DRAll, MOVE_DLAll, MOVE_URAll, MOVE_ULAll, MOVE_NONE, MOVE_NONE,  MOVE_NONE, MOVE_NONE,  MOVE_NONE }, /* Bishop: any diagonal */
	{ MOVE_DRAll, MOVE_D,     MOVE_DLAll, MOVE_R,     MOVE_L,    MOVE_URAll, MOVE_U,    MOVE_ULAll, MOVE_NONE }, /* - Promoted: Bishop + King */
	{ MOVE_DAll,  MOVE_RAll,  MOVE_LAll,  MOVE_UAll,  MOVE_NONE, MOVE_NONE,  MOVE_NONE, MOVE_NONE,  MOVE_NONE }, /* Rook: any vertical, horizontal */
	{ MOVE_DR,    MOVE_DAll,  MOVE_DL,    MOVE_RAll,  MOVE_LAll, MOVE_UR,    MOVE_UAll, MOVE_UL,    MOVE_NONE }, /* - Promoted: Rook + King */
	{ MOVE_DR,    MOVE_D,     MOVE_DL,    MOVE_R,     MOVE_L,    MOVE_UR,    MOVE_U,    MOVE_UL,    MOVE_NONE }, /* King: one any direction */
	{ MOVE_NONE,  MOVE_NONE,  MOVE_NONE,  MOVE_NONE,  MOVE_NONE, MOVE_NONE,  MOVE_NONE, MOVE_NONE,  MOVE_NONE }, /* - Promoted: N/A */
};

static void ST011Op01A(void)
{
	int32_t lcv;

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
	ST011.RunST011 = &ST011Command;
	ST011.SR = 0xc4;
}

static void ST011Op01(void)
{
	ST011.DMACount = 128;
	ST011.DMAIndex = 0 + 21;
	ST011.RunST011 = &ST011Op01A;
	ST011.SR = 0xa4;
}

static void ST011Op02A(void)
{
	if (ST011.DMACount--)
		ST011.DR = Memory->SRAM[ST011.DMAIndex--];

	if (ST011.DMACount != 0)
		return;

	ST011.RunST011 = &ST011Command;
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
			ST011.RunST011 = &ST011Op02A;
			ST011.SR = 0xa4;
			break;
	}
}

static int32_t ST011ProjectMoves(int32_t color, bool valid)
{
	int32_t row, col, lcv, dir, index;

	if (!valid)
	{
		index = 0x121;

		for (lcv = 0; lcv < 0x83; lcv++)
			Memory->SRAM[index--] = 0;

		index = 0x121 - 21;
	}
	else
		index = 0x556;

	if (color == 0x20)
		dir = 1;
	else
		dir = -1;

	for (row = 0; row < 9; row++)
	{
		for (col = 0; col < 10; col++)
		{
			int32_t lcv_steps;
			int32_t lcv_move;
			int32_t move_list[9 * 2];
			int32_t shogi_piece = ST011.Board[row * 10 + col + 21];
			int32_t piece_id = shogi_piece & 0x1f;

			if (col == 9 || shogi_piece == 0x00 || (shogi_piece & ~0x1f) != color)
				continue;

			for (lcv = 0; lcv < 9 * 2; lcv++)
				move_list[lcv] = MoveTable[piece_id >> 1][lcv];

			lcv_move = 0;

			while (move_list[lcv_move] != 127)
			{
				int32_t pos_x, pos_y;
				lcv_steps = 1;

				if (move_list[lcv_move] == 9 || move_list[lcv_move] == -9)
				{
					lcv_steps = 9;

					if (move_list[lcv_move] == 9)
						move_list[lcv_move] = 1;
					else
						move_list[lcv_move] = -1;
				}

				if (move_list[lcv_move + 1] == 9 || move_list[lcv_move + 1] == -9)
				{
					lcv_steps = 9;

					if (move_list[lcv_move + 1] == 9)
						move_list[lcv_move + 1] = 1;
					else
						move_list[lcv_move + 1] = -1;
				}
				else
					move_list[lcv_move + 1] /= 10;

				pos_x = col;
				pos_y = row;

				while (lcv_steps--)
				{
					pos_x += move_list[lcv_move + 0];
					pos_y += (move_list[lcv_move + 1] * dir);

					if (valid)
					{
						if (pos_x < 0 || pos_x > 8 || pos_y < 0 || pos_y > 8)
							break;

						if ((ST011.Board[pos_y * 10 + pos_x + 21] & ~0x1f) == color)
							break;

						Memory->SRAM[index + 0x000] = 21 + row * 10 + col;
						Memory->SRAM[index + 0x001] = 0;
						Memory->SRAM[index + 0x418] = 21 + pos_y * 10 + pos_x;
						Memory->SRAM[index + 0x419] = 0;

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
	Memory->SRAM[0x12c] = 0;
	Memory->SRAM[0x12d] = 0;
	Memory->SRAM[0x12e] = 0;
	Memory->SRAM[0x12f] = 0;
	ST011.RunST011 = &ST011Command;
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
	int32_t valid_moves = ST011ProjectMoves(0x20, true);
	Memory->SRAM[0x12c] = valid_moves & 0xff;
	Memory->SRAM[0x12d] = (valid_moves >> 8) & 0xff;
	ST011.RunST011 = &ST011Command;
	ST011.SR = 0xc4;
}

void ST011Command(void)
{
	ST011.SR = 0x84; /* busy */

	switch (ST011.DR)
	{
		case 0x01: /* Download shogi playST011.Board to on-ST011.Board memory */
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
		default: /* Unknown ops */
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
