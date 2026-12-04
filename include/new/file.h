#pragma once

#include <stdio.h>

FILE* OpenSaveFile      (const char* file, const char* mode);
FILE* OpenAssetFile     (const char* file);
FILE* OpenSystemFile    (const char* file);
FILE* OpenFileAtROMPath (const char* file);
FILE* OpenROMRelatedFile(const char* suffix);
