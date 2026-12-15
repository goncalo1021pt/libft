#include "libft.h"

// Copies bytes from src into dest, stopping after the first c or after n bytes
// It returns a pointer to the byte after c in dest, or NULL if c wasn't found
void *ft_memccpy(void *dest, const void *src, int c, size_t n) {
	unsigned char *mem = dest;
	const unsigned char *old = src;

	for (size_t i = 0; i < n; i++) {
		mem[i] = old[i];
		if (old[i] == (unsigned char)c)
			return mem + i + 1;
	}
	return NULL;
}
