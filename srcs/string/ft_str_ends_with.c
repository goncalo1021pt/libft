#include "libft.h"

bool ft_str_ends_with(const char *s, const char *suffix) {
	const size_t len = ft_strlen(s);
	const size_t suffix_len = ft_strlen(suffix);

	return suffix_len <= len && ft_strcmp(s + len - suffix_len, suffix) == 0;
}
