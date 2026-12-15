#include "libft.h"

// Returns the first place where to_find starts in s, or NULL. An empty to_find is found at once
char *ft_strstr(const char *s, const char *to_find) {
	const size_t len = ft_strlen(to_find);

	for (;; s++) {
		if (ft_strncmp(s, to_find, len) == 0)
			return (char *)s;
		if (!*s)
			return NULL;
	}
}
