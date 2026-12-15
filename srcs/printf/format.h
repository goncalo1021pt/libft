#ifndef FORMAT_H
#define FORMAT_H

#include "libft.h"

/* Internal to the printf family: where the formatted text goes. Everything passes through
 * `buf`. With a file descriptor it's emptied into it whenever it fills up; without one
 * (fd < 0) whatever doesn't fit is only counted. */
typedef struct s_sink {
	char *buf;
	size_t size;
	size_t used;
	size_t total;
	int fd;
	bool failed;
} t_sink;

/* Returns the length of the whole text, or -1 on error. Doesn't add a terminator. */
int ft_format(t_sink *sink, const char *format, va_list args);

#endif
