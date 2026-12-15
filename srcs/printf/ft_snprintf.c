#include "format.h"

// Writes at most size bytes to str, always terminated unless size is 0
// It returns the length of the full text, so a result >= size means it was cut short
int ft_vsnprintf(char *str, size_t size, const char *format, va_list args) {
	t_sink sink = {.buf = str, .size = size > 0 ? size - 1 : 0, .fd = -1};
	int len = ft_format(&sink, format, args);

	if (size > 0)
		str[sink.used] = '\0';
	return len;
}

int ft_snprintf(char *str, size_t size, const char *format, ...) {
	va_list args;
	int len;

	va_start(args, format);
	len = ft_vsnprintf(str, size, format, args);
	va_end(args);
	return len;
}
