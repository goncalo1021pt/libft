#include "libft.h"

int ft_vprintf(const char *format, va_list args) {
	return ft_vdprintf(STDOUT_FILENO, format, args);
}

// Supports c s p d i u o x X %, the flags - 0 + space #, width, precision, * and hh h l ll j z t
// It returns the number of bytes, or -1 on error. Anything else, like %f, is an error
int ft_printf(const char *format, ...) {
	va_list args;
	int len;

	va_start(args, format);
	len = ft_vprintf(format, args);
	va_end(args);
	return len;
}
