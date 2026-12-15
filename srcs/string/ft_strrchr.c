#include "libft.h"

// This function searches for the char c in the string str
// It returns a pointer to the last char in finds
char *ft_strrchr(const char *s, int c) {
	int ctd;
	char *str;

	str = (char *)s;
	ctd = 0;
	while (str[ctd])
		ctd++;
	while (ctd >= 0) {
		if (s[ctd] == (char)c)
			return str + ctd;
		ctd--;
	}
	return NULL;
}
