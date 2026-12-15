#include "libft.h"

bool ft_str_starts_with(const char *s, const char *prefix) {
	return ft_strncmp(s, prefix, ft_strlen(prefix)) == 0;
}
