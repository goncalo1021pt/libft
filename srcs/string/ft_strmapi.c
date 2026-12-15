#include "libft.h"

char *ft_strmapi(char const *s, char (*f)(unsigned int, char)) {
	int ctd;
	char *str;

	ctd = 0;
	str = (char *)malloc(ft_strlen(s) + 1);
	if (str == NULL)
		return NULL;
	while (s[ctd]) {
		str[ctd] = f(ctd, s[ctd]);
		ctd++;
	}
	str[ctd] = '\0';
	return str;
}
