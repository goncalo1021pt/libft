#include "libft.h"

// Like ft_strcmp, but upper and lower case ASCII letters are the same
int ft_strcasecmp(const char *s1, const char *s2) {
	return ft_strncasecmp(s1, s2, SIZE_MAX);
}
