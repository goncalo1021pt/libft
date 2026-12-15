#include "libft.h"

// Length of the start of s that has none of the characters in reject
size_t ft_strcspn(const char *s, const char *reject) {
	size_t len = 0;

	while (s[len] && !ft_strchr(reject, s[len]))
		len++;
	return len;
}
