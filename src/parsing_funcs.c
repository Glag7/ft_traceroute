#include <stdlib.h>
#include <stdio.h>
#include "const.h"

int	wr_strtol(const char *s, void *dest)
{
	char	*end;
	size_t	n;
	int		ret = 0;
	
	n = strtol(s, &end, 10);
	*((size_t *) dest) = n;
	if (*end != '\0')
	{
		dprintf(2, "%s: invalid value (`%s' near `%s')\n", PROG_NAME, s, end);
		ret = 1;
	}
	return ret;
}

int	wr_strtod(const char *s, void *dest)
{
	char	*end;
	size_t	n;
	int		ret = 0;
	
	n = strtol(s, &end, 10);
	*((size_t *) dest) = n;
	if (*end != '\0')
	{
		dprintf(2, "%s: invalid value (`%s' near `%s')\n", PROG_NAME, s, end);
		ret = 1;
	}
	return ret;
}
