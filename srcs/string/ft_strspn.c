#include "libft.h"

// Length of the start of s made only of characters in accept
size_t ft_strspn(const char *s, const char *accept) {
	size_t len = 0;

	while (s[len] && ft_strchr(accept, s[len]))
		len++;
	return len;
}
