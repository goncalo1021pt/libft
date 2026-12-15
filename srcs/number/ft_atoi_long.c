#include "libft.h"

// Numbers that don't fit in a long stop at LONG_MAX or LONG_MIN. To detect errors use ft_strtol
long ft_atoi_long(const char *nptr) {
	return ft_strtol(nptr, NULL, 10);
}
