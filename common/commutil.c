#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *GetFilenameExt (char *fN)
{
	static char extstr[1024];
	char *extptr = strrchr((const char *)fN, '.');
	if(extptr && strlen(extptr) < 1024)
		strcpy(extstr, extptr);
	else
		return NULL;
	return extstr;
}
