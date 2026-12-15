#include "libft.h"

int ft_strncasecmp(const char *s1, const char *s2, size_t n) {
	for (size_t i = 0; i < n; i++) {
		int a = ft_tolower((unsigned char)s1[i]);
		int b = ft_tolower((unsigned char)s2[i]);

		if (a != b || a == '\0')
			return a - b;
	}
	return 0;
}
