#include "format.h"
#include <errno.h>

int ft_vdprintf(int fd, const char *format, va_list args) {
	char buf[1024];
	t_sink sink = {.buf = buf, .size = sizeof(buf), .fd = fd};

	if (fd < 0) {
		errno = EBADF;
		return -1;
	}
	return ft_format(&sink, format, args);
}

int ft_dprintf(int fd, const char *format, ...) {
	va_list args;
	int len;

	va_start(args, format);
	len = ft_vdprintf(fd, format, args);
	va_end(args);
	return len;
}

// The old name of ft_dprintf. Unlike libc's fprintf it takes a file descriptor
int ft_fprintf(int fd, const char *format, ...) {
	va_list args;
	int len;

	va_start(args, format);
	len = ft_vdprintf(fd, format, args);
	va_end(args);
	return len;
}
