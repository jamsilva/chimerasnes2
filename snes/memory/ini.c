#include "ini.h"

#include "utils/buffer.h"

#include "memmap.h"

#define MAX_LINE    200
#define MAX_SECTION 50
#define MAX_NAME    50

static char* ini_rstrip(char* s)
{
	char* p = s + strlen(s);

	while (p > s && IsSpace(*--p));

	*++p = '\0';
	return p;
}

static char* ini_lskip(const char* s)
{
	while (*s && IsSpace(*s++));

	return (char*) s - 1;
}

static char* ini_find_char_or_comment(const char* s, char c)
{
	int was_space = 0;

	while (*s && (!c || *s != c) && !(was_space && *s == ';'))
		was_space = IsSpace(*s++);

	return (char*) s;
}

int ini_parse_file(FILE* file, ini_handler handler)
{
	char     line[MAX_LINE];
	char     section[MAX_SECTION] = {0};
	char     prev_name[MAX_NAME] = {0};
	char*    start;
	char*    end;
	char*    name;
	char*    value;
	uint32_t name_len;

	/* Scan through file line by line */
	while (fgets(line, (int) sizeof(line), file) != NULL)
	{
		ini_rstrip(line);
		start = ini_lskip(line);

		if (*start == ';' || *start == '\n') /* Start-of-line comment or empty line */
			continue;

		if (*start == '[') /* A "[section]" line */
		{
			end = ini_find_char_or_comment(start + 1, ']');

			if (*end != ']') /* No ']' found on section line */
				return 0;

			*end = '\0';
			PrintStrN(section, start + 1, sizeof(section));
			*prev_name = '\0';
		}
		else if (*start) /* Not a comment, must be a name=value pair */
		{
			end = ini_find_char_or_comment(start, '=');

			if (*end != '=') /* No '=' found on name=value line */
				return 0;

			*end = '\0';
			name = start;
			name_len = ini_rstrip(name) - name;
			value = end + 1;
			end = ini_find_char_or_comment(value, '\0');
			*end = '\0';
			value = ini_lskip(value);
			ini_rstrip(value);
			PrintStrN(prev_name, name, sizeof(prev_name));

			if (!handler(section, name, name_len, value)) /* Valid name=value pair found, call handler */
				return 0;
		}
	}

	return 1;
}
