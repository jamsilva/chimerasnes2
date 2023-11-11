#include "snes9x.h"
#include "memmap.h"
#include "ppu.h"
#include "display.h"
#include "apu_orig.h"
#include "soundux.h"
#include "cdda.h"

void S9xSetInfoString (const char *string);

/*********************************************************************************************/
/* CDDA                                                                                      */
/*********************************************************************************************/

void cdda_play()
{
   XXX_CDPLAY();
}

void cdda_stop()
{
   XXX_CDSTOP();
}

void cdda_exit()
{
   XXX_CDEXIT();
}

void cdda_open()
{
   XXX_CDOPEN();
}

void XXX_CDPLAY()
{
   CDROM_MCIPlayCD();
}

void XXX_CDSTOP()
{
   CDROM_MCIStopCD();
}

void XXX_CDEXIT()
{
   CDROM_MCICloseCD();
}

void XXX_CDOPEN()
{
   CDROM_MCIOpenCD();
}
