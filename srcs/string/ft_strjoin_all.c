#include "libft.h"

// Joins a NULL-terminated array, like the one from ft_split, with separator between the strings
char *ft_strjoin_all(char *const *strs, const char *separator) {
	const size_t separator_len = ft_strlen(separator);
	size_t size = 1;
	char *out, *end;

	for (size_t i = 0; strs[i]; i++)
		size += ft_strlen(strs[i]) + (i > 0 ? separator_len : 0);
	out = malloc(size);
	if (!out)
		return NULL;
	end = out;
	for (size_t i = 0; strs[i]; i++) {
		const size_t len = ft_strlen(strs[i]);

		if (i > 0) {
			ft_memcpy(end, separator, separator_len);
			end += separator_len;
		}
		ft_memcpy(end, strs[i], len);
		end += len;
	}
	*end = '\0';
	return out;
}
