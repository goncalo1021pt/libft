#include "libft.h"

unsigned int ft_strlcat(char *dest, char *src, unsigned int size) {
	unsigned int ctd;
	unsigned int sstr;
	unsigned int sdest;

	ctd = 0;
	sdest = ft_strlen(dest);
	sstr = ft_strlen(src);
	if (size < 1)
		return sstr + size;
	while (src[ctd] && (ctd + sdest) < size - 1) {
		dest[ctd + sdest] = src[ctd];
		ctd++;
	}
	dest[ctd + sdest] = '\0';
	if (size < sdest)
		return sstr + size;
	else
		return sdest + sstr;
}
