#include "libft.h"

// Copies n bytes from src into dest, which are allowed to overlap
// It returns dest
void *ft_memmove(void *dest, const void *src, size_t n) {
	unsigned char *to = dest;
	const unsigned char *from = src;

	if (to == from)
		return dest;
	if ((uintptr_t)to - (uintptr_t)from < n) {
		while (n-- > 0)
			to[n] = from[n];
	} else {
		for (size_t i = 0; i < n; i++)
			to[i] = from[i];
	}
	return dest;
}
