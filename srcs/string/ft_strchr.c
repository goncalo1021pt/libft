#include "libft.h"

// This function searches for the char c in the string str
// It returns a pointer to the first char in finds
char *ft_strchr(const char *s, int c) {
	int ctd;
	char *str;

	str = (char *)s;
	ctd = 0;
	while (s[ctd]) {
		if (s[ctd] == (char)c)
			return str + ctd;
		ctd++;
	}
	if (str[ctd] == '\0' && (char)c == '\0')
		return str + ctd;
	return NULL;
}
