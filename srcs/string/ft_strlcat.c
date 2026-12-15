#include "libft.h"

// Adds src to dest, a buffer of size bytes, cutting it short if it doesn't fit
// It returns the length the full string would have had
size_t ft_strlcat(char *dest, const char *src, size_t size) {
	size_t src_len = ft_strlen(src);
	size_t dest_len = 0;
	size_t i = 0;

	while (dest_len < size && dest[dest_len])
		dest_len++;
	if (dest_len == size)
		return size + src_len;
	for (; src[i] && dest_len + i < size - 1; i++)
		dest[dest_len + i] = src[i];
	dest[dest_len + i] = '\0';
	return dest_len + src_len;
}
