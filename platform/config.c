#include "chisnes.h"
#include "memmap.h"
#include "soundux.h"
#include "display.h"
#include <sys/io.h>
#include "config_tpl.h"

static char cfgfilename[_MAX_PATH + 1];

// RevID for refresh config
static int RevID = 134;

static void write_config();

void read_config()
{
}

static void write_config()
{
}
