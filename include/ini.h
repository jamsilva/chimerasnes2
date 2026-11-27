#pragma once

#include <stdio.h>

#include "utils/base.h"

typedef int (*ini_handler)(const char* section, const char* name, uint32_t name_len, const char* value);

int ini_parse_file(FILE* file, ini_handler handler);
