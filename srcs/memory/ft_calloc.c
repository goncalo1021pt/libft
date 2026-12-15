#include "libft.h"

void *ft_calloc(size_t nmemb, size_t size) {
	void *out;

	out = malloc(nmemb * size);
	if (out == NULL)
		return NULL;
	if (nmemb == 0 || size == 0)
		return out;
	ft_memset(out, 0, nmemb * size);
	return out;
}
