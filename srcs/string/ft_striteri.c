#include "libft.h"

void ft_striteri(char *s, void (*f)(unsigned int, char *)) {
	int ctd;

	ctd = 0;
	while (s[ctd]) {
		f(ctd, &s[ctd]);
		ctd++;
	}
}
