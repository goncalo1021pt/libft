#include "libft.h"

size_t ft_strlcpy(char *dest, const char *src, size_t size) {
	size_t ctd;
	size_t src_len;

	ctd = 0;
	src_len = ft_strlen(src);
	if (size <= 0)
		return src_len;
	while (ctd < size - 1 && src[ctd]) {
		dest[ctd] = src[ctd];
		ctd++;
	}
	dest[ctd] = '\0';
	return src_len;
}
