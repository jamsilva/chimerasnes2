/*
  Copyright (C) 2010 sanmaiwashi
*/

#include "snes9x.h"
#include "memmap.h"
#include "soundux.h"
#include "display.h"
#ifdef HAVE_IO_H
#include <io.h>
#elif HAVE_SYS_IO_H
#include <sys/io.h>
#endif
#include "config_tpl.h"

static char cfgfilename[_MAX_PATH + 1];

//RevID for refresh config
static int RevID = 134;

static void write_config ();

void
read_config ()
{
}

static void
write_config ()
{
}
