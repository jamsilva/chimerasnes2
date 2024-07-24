#pragma once

#include <stdio.h>

typedef int (*ini_handler)(const char* section, const char* name, const char* value);

int ini_parse_file(FILE* file, ini_handler handler);
