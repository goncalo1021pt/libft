#include "libft.h"

void *ft_calloc(size_t nmemb, size_t size) {
	void *out;

	if (size != 0 && nmemb > SIZE_MAX / size)
		return NULL;
	out = malloc(nmemb * size);
	if (out == NULL)
		return NULL;
	return ft_memset(out, 0, nmemb * size);
}
