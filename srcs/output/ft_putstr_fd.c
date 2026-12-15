#include "libft.h"

int ft_putstr_fd(const char *s, int fd) {
	return (int)ft_write_all(fd, s, ft_strlen(s));
}
