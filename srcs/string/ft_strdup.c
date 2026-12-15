#include "libft.h"

// Duplicates a string. It returns NULL if s is NULL or malloc fails
char *ft_strdup(const char *s) {
	size_t size = ft_strlen(s) + 1;
	char *duplicate;

	if (s == NULL)
		return NULL;
	duplicate = malloc(size);
	if (duplicate == NULL)
		return NULL;
	return ft_memcpy(duplicate, s, size);
}
