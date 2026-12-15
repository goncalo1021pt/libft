#include "libft.h"

int ft_vsprintf(char *str, const char *format, va_list args) {
	return ft_vsnprintf(str, SIZE_MAX, format, args);
}

// Nothing stops it from writing past the end of str: prefer ft_snprintf or ft_asprintf
int ft_sprintf(char *str, const char *format, ...) {
	va_list args;
	int len;

	va_start(args, format);
	len = ft_vsprintf(str, format, args);
	va_end(args);
	return len;
}
