#include "libft.h"

// Returns a copy of at most len characters of s from start, or "" if start is past the end
char *ft_substr(char const *s, unsigned int start, size_t len) {
	size_t s_len = ft_strlen(s);
	char *out;

	if (start >= s_len)
		len = 0;
	else if (len > s_len - start)
		len = s_len - start;
	out = malloc(len + 1);
	if (!out)
		return NULL;
	if (len > 0)
		ft_memcpy(out, s + start, len);
	out[len] = '\0';
	return out;
}
