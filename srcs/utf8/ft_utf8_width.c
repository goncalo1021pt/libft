#include "libft.h"
#include "width_table.h"

static bool is_in(const t_range *ranges, size_t count, uint32_t code) {
	size_t low = 0;

	while (low < count) {
		size_t middle = low + (count - low) / 2;

		if (code < ranges[middle].first)
			count = middle;
		else if (code > ranges[middle].last)
			low = middle + 1;
		else
			return true;
	}
	return false;
}

int ft_utf8_width(uint32_t code) {
	if (code < 0x20 || (code >= 0x7f && code < 0xa0))
		return -1;
	if (code < 0x300)
		return 1;
	if (is_in(g_zero, sizeof(g_zero) / sizeof(*g_zero), code))
		return 0;
	return is_in(g_wide, sizeof(g_wide) / sizeof(*g_wide), code) ? 2 : 1;
}
