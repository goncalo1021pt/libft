#include "libft.h"

// Returns a new string with s1 followed by s2. NULL counts as an empty string
char *ft_strjoin(char const *s1, char const *s2) {
	size_t len1 = ft_strlen(s1);
	size_t len2 = ft_strlen(s2);
	char *str = malloc(len1 + len2 + 1);

	if (!str)
		return NULL;
	ft_memcpy(str, s1, len1);
	ft_memcpy(str + len1, s2, len2);
	str[len1 + len2] = '\0';
	return str;
}
