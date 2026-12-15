#include "libft.h"

// This function will search for the char c in the string str
// It return a poiter to the first ocurrence of c in str
// If c is not in str it will return NULL
void *ft_memchr(const void *str, int c, size_t n) {
	size_t ctd;
	unsigned char *s;

	ctd = 0;
	s = (unsigned char *)str;
	while (ctd < n) {
		if (s[ctd] == (unsigned char)c)
			return (char *)s + ctd;
		ctd++;
	}
	return NULL;
}
