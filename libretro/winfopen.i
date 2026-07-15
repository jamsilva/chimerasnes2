#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define VC_EXTRALEAN

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

static wchar_t* utf8_to_wchar(const char* str)
{
	int len = MultiByteToWideChar(CP_UTF8, 0, str, -1, NULL, 0);

	if (len == 0)
		return NULL;

	wchar_t* wstr = (wchar_t*)malloc(len * sizeof(wchar_t));

	if (!wstr)
		return NULL;

	MultiByteToWideChar(CP_UTF8, 0, str, -1, wstr, len);
	return wstr;
}

static FILE* fopen_utf8(const char* filename, const char* mode)
{
	wchar_t* wfilename = utf8_to_wchar(filename);

	if (!wfilename)
		return NULL;

	for (wchar_t* p = wfilename; *p; p++)
		if (*p == L'/')
			*p = L'\\';

	wchar_t* wmode = utf8_to_wchar(mode);

	if (!wmode)
	{
		free(wfilename);
		return NULL;
	}

	FILE* ret = _wfopen(wfilename, wmode);
	free(wmode);
	free(wfilename);
	return ret;
}

#define fopen fopen_utf8
#endif
