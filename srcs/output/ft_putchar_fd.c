#include "libft.h"

// Like the other ft_put*_fd, it returns the number of bytes written or -1
int ft_putchar_fd(char c, int fd) {
	return (int)ft_write_all(fd, &c, 1);
}
