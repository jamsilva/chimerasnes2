#include "snes9x.h"
#include "memmap.h"
#include "soundux.h"
#ifdef HAVE_IO_H
#include <io.h>
#elif HAVE_SYS_IO_H
#include <sys/io.h>
#endif
#include "cfgfile.h"
#include "commutil.h"

void
read_port_config ()
{
  return;
}

void
write_port_config ()
{
  return;
}
