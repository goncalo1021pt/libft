#include "libft.h"

// Duplicates at most n characters of s, which only needs a terminator if it's shorter than that
char *ft_strndup(const char *s, size_t n) {
	const size_t len = ft_strnlen(s, n);
	char *duplicate = malloc(len + 1);

	if (!duplicate)
		return NULL;
	ft_memcpy(duplicate, s, len);
	duplicate[len] = '\0';
	return duplicate;
}
