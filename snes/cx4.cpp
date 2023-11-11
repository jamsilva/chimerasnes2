#include <math.h>
#include "chisnes.h"
#include "memmap.h"

#define CX4_PI 3.14159265

int16_t CX4WFXVal;
int16_t CX4WFYVal;
int16_t CX4WFZVal;
int16_t CX4WFX2Val;
int16_t CX4WFY2Val;
int16_t CX4WFDist;
int16_t CX4WFScale;
int16_t CX41FXVal;
int16_t CX41FYVal;
int16_t CX41FAngleRes;
int16_t CX41FDist;
int16_t CX41FDistVal;

static double tanval;
static double cx4x, cx4y, cx4z;
static double cx4x2, cx4y2, cx4z2;

void CX4TransfWireFrame()
{
	cx4x = (double) CX4WFXVal;
	cx4y = (double) CX4WFYVal;
	cx4z = (double) CX4WFZVal - 0x95;

	// Rotate X
	tanval = -(double) CX4WFX2Val * CX4_PI * 2 / 128;
	cx4y2   = cx4y * cos(tanval) - cx4z * sin(tanval);
	cx4z2   = cx4y * sin(tanval) + cx4z * cos(tanval);

	// Rotate Y
	tanval = -(double) CX4WFY2Val * CX4_PI * 2 / 128;
	cx4x2   = cx4x * cos(tanval) + cx4z2 * sin(tanval);
	cx4z    = cx4x * -sin(tanval) + cx4z2 * cos(tanval);

	// Rotate Z
	tanval = -(double) CX4WFDist * CX4_PI * 2 / 128;
	cx4x    = cx4x2 * cos(tanval) - cx4y2 * sin(tanval);
	cx4y    = cx4x2 * sin(tanval) + cx4y2 * cos(tanval);

	// Scale
	CX4WFXVal = (int16_t) (cx4x * (double) CX4WFScale / (0x90 * (cx4z + 0x95)) * 0x95);
	CX4WFYVal = (int16_t) (cx4y * (double) CX4WFScale / (0x90 * (cx4z + 0x95)) * 0x95);
}

void CX4TransfWireFrame2()
{
	cx4x = (double) CX4WFXVal;
	cx4y = (double) CX4WFYVal;
	cx4z = (double) CX4WFZVal;

	// Rotate X
	tanval = -(double) CX4WFX2Val * CX4_PI * 2 / 128;
	cx4y2   = cx4y * cos(tanval) - cx4z * sin(tanval);
	cx4z2   = cx4y * sin(tanval) + cx4z * cos(tanval);

	// Rotate Y
	tanval = -(double) CX4WFY2Val * CX4_PI * 2 / 128;
	cx4x2   = cx4x * cos(tanval) + cx4z2 * sin(tanval);
	cx4z    = cx4x * -sin(tanval) + cx4z2 * cos(tanval);

	// Rotate Z
	tanval = -(double) CX4WFDist * CX4_PI * 2 / 128;
	cx4x    = cx4x2 * cos(tanval) - cx4y2 * sin(tanval);
	cx4y    = cx4x2 * sin(tanval) + cx4y2 * cos(tanval);

	// Scale
	CX4WFXVal = (int16_t) (cx4x * (double) CX4WFScale / 0x100);
	CX4WFYVal = (int16_t) (cx4y * (double) CX4WFScale / 0x100);
}

void CX4CalcWireFrame()
{
	CX4WFXVal = CX4WFX2Val - CX4WFXVal;
	CX4WFYVal = CX4WFY2Val - CX4WFYVal;

	if (abs(CX4WFXVal) > abs(CX4WFYVal))
	{
		CX4WFDist = abs(CX4WFXVal) + 1;
		CX4WFYVal = (int16_t) (256 * (double) CX4WFYVal / abs(CX4WFXVal));
		if (CX4WFXVal < 0)
			CX4WFXVal = -256;
		else
			CX4WFXVal = 256;
	}
	else
	{
		if (CX4WFYVal != 0)
		{
			CX4WFDist = abs(CX4WFYVal) + 1;
			CX4WFXVal = (int16_t) (256 * (double) CX4WFXVal / abs(CX4WFYVal));
			if (CX4WFYVal < 0)
				CX4WFYVal = -256;
			else
				CX4WFYVal = 256;
		}
		else
			CX4WFDist = 0;
	}
}

void CX4Op1F()
{
	if (CX41FXVal == 0)
	{
		if (CX41FYVal > 0)
			CX41FAngleRes = 0x80;
		else
			CX41FAngleRes = 0x180;
	}
	else
	{
		tanval       = (double) CX41FYVal / CX41FXVal;
		CX41FAngleRes = (int16_t) (atan(tanval) / (CX4_PI * 2) * 512);
		CX41FAngleRes = CX41FAngleRes;
		if (CX41FXVal < 0)
			CX41FAngleRes += 0x100;
		CX41FAngleRes &= 0x1FF;
	}
}

void CX4Op15()
{
	tanval   = sqrt((double) CX41FYVal * CX41FYVal + (double) CX41FXVal * CX41FXVal);
	CX41FDist = (int16_t) tanval;
}

void CX4Op0D()
{
	tanval   = sqrt((double) CX41FYVal * CX41FYVal + (double) CX41FXVal * CX41FXVal);
	tanval   = CX41FDistVal / tanval;
	CX41FYVal = (int16_t) (CX41FYVal * tanval * 0.99);
	CX41FXVal = (int16_t) (CX41FXVal * tanval * 0.98);
}

uint8_t* GetBasePointerCX4(uint16_t Address)
{
	if (Address >= 0x7f40 && Address <= 0x7f5e)
		return (NULL);
	return (Memory.CX4RAM - 0x6000);
}

uint8_t* GetMemPointerCX4(uint16_t Address)
{
	if (Address >= 0x7f40 && Address <= 0x7f5e)
		return (NULL);
	return (Memory.CX4RAM - 0x6000 + (Address & 0xffff));
}
