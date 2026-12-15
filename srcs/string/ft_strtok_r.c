#include "libft.h"

// Returns the next token of a string, separated by any of the characters in delim
// The first call takes the string, the next ones NULL. It writes to the string, and keeps its
// place in *save, so several strings can be split at the same time
char *ft_strtok_r(char *str, const char *delim, char **save) {
	char *token = str ? str : *save;
	char *end;

	token += ft_strspn(token, delim);
	end = token + ft_strcspn(token, delim);
	*save = *end ? end + 1 : end;
	if (token == end)
		return NULL;
	*end = '\0';
	return token;
}
