#include "libft.h"

int ft_putlnbr_fd(long n, int fd) {
	char buf[sizeof(long) * 3 + 1];
	char *start = buf + sizeof(buf);
	// negated as unsigned, because -LONG_MIN doesn't fit in a long
	unsigned long left = n < 0 ? 0UL - (unsigned long)n : (unsigned long)n;

	do {
		*--start = (char)('0' + left % 10);
		left /= 10;
	} while (left > 0);
	if (n < 0)
		*--start = '-';
	return (int)ft_write_all(fd, start, (size_t)(buf + sizeof(buf) - start));
}
