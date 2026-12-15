#include "libft.h"

// A NULL src is copied as an empty string
char *ft_strcpy(char *dest, const char *src) {
	size_t i = 0;

	for (; src && src[i]; i++)
		dest[i] = src[i];
	dest[i] = '\0';
	return dest;
}
