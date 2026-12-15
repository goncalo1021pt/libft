#include "libft.h"

// Formats into a new string, to be freed. On error it returns -1 and *str is NULL
int ft_vasprintf(char **str, const char *format, va_list args) {
	int len = ft_vsnprintf(NULL, 0, format, args);

	*str = NULL;
	if (len < 0)
		return -1;
	*str = malloc((size_t)len + 1);
	if (!*str)
		return -1;
	return ft_vsnprintf(*str, (size_t)len + 1, format, args);
}

int ft_asprintf(char **str, const char *format, ...) {
	va_list args;
	int len;

	va_start(args, format);
	len = ft_vasprintf(str, format, args);
	va_end(args);
	return len;
}
