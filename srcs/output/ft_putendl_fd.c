#include "libft.h"

int ft_putendl_fd(const char *s, int fd) {
	int len = ft_putstr_fd(s, fd);

	if (len < 0 || ft_putchar_fd('\n', fd) < 0)
		return -1;
	return len + 1;
}
