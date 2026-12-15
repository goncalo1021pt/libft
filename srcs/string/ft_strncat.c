#include "libft.h"

// Adds at most n characters of src to dest, which always ends up terminated
char *ft_strncat(char *dest, const char *src, size_t n) {
	char *end = dest + ft_strlen(dest);
	size_t i = 0;

	for (; i < n && src[i]; i++)
		end[i] = src[i];
	end[i] = '\0';
	return dest;
}
