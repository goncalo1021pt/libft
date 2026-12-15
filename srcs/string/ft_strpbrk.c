#include "libft.h"

// Returns the first character of s that is in accept, or NULL
char *ft_strpbrk(const char *s, const char *accept) {
	s += ft_strcspn(s, accept);
	return *s ? (char *)s : NULL;
}
