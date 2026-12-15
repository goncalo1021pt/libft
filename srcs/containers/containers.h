#ifndef CONTAINERS_H
#define CONTAINERS_H

#include "libft.h"

/* Internal to the containers. Makes room for `needed` items in an array that holds `len`,
 * at least doubling it so that adding one item at a time stays cheap.
 * Returns false, and changes nothing, if there isn't enough memory. */
bool ft_grow(void **data, size_t *cap, size_t len, size_t needed, size_t item_size);

/* true if `p` points inside the first `size` bytes of `data` */
bool ft_is_inside(const void *p, const void *data, size_t size);

#endif
