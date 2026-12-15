#include "libft.h"

char *ft_substr(char const *s, unsigned int start, size_t len) {
	unsigned int ctd;
	char *out;

	if (start >= ft_strlen(s))
		len = 0;
	else if (start + len >= ft_strlen(s))
		len = ft_strlen(s) - start;
	out = (char *)malloc(len + 1);
	if (!out)
		return NULL;
	ctd = 0;
	while (ctd < len && len != 0) {
		out[ctd] = s[start + ctd];
		ctd++;
	}
	out[ctd] = '\0';
	return out;
}
