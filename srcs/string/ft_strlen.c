#include "libft.h"

// The length of NULL is 0
size_t ft_strlen(const char *str) {
	size_t len = 0;

	while (str && str[len])
		len++;
	return len;
}
