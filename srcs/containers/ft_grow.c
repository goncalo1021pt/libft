#include "containers.h"

#define FIRST_CAP 16

bool ft_grow(void **data, size_t *cap, size_t len, size_t needed, size_t item_size) {
	const size_t max = SIZE_MAX / item_size;
	size_t new_cap = *cap > 0 ? *cap : FIRST_CAP;
	void *new_data;

	if (needed <= *cap)
		return true;
	if (needed > max)
		return false;
	while (new_cap < needed)
		new_cap = new_cap > max / 2 ? max : new_cap * 2;
	if (new_cap > max)
		new_cap = needed;
	new_data = ft_realloc(*data, len * item_size, new_cap * item_size);
	if (!new_data)
		return false;
	*data = new_data;
	*cap = new_cap;
	return true;
}

bool ft_is_inside(const void *p, const void *data, size_t size) {
	/* as integers, because comparing pointers to different objects is undefined */
	return data && (uintptr_t)p >= (uintptr_t)data && (uintptr_t)p - (uintptr_t)data < size;
}
