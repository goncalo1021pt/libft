#include "libft.h"

// Like strncpy: fills the rest of n with zeros, and leaves dest unterminated if src doesn't fit
char *ft_strncpy(char *dest, const char *src, size_t n) {
	size_t i = 0;

	for (; src && i < n && src[i]; i++)
		dest[i] = src[i];
	for (; i < n; i++)
		dest[i] = '\0';
	return dest;
}
