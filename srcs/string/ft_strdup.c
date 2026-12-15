#include "libft.h"

// This function duplicates a string and returns the duplicate
char *ft_strdup(const char *s) {
	char *duplicate;

	duplicate = malloc(sizeof(char) * (ft_strlen(s) + 1));
	if (duplicate == NULL) {
		return NULL;
	}
	ft_memcpy(duplicate, s, ft_strlen(s) + 1);
	return duplicate;
}
