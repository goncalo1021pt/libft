#include "libft.h"

// Like ft_strlen, but never looks past max characters
size_t ft_strnlen(const char *s, size_t max) {
	size_t len = 0;

	while (len < max && s[len])
		len++;
	return len;
}
