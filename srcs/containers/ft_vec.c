#include "containers.h"

static char *item_at(const t_vec *vec, size_t at) {
	return (char *)vec->data + at * vec->item_size;
}

t_vec ft_vec_new(size_t item_size) {
	return (t_vec){.item_size = item_size};
}

bool ft_vec_reserve(t_vec *vec, size_t len) {
	return ft_grow(&vec->data, &vec->cap, vec->len, len, vec->item_size);
}

void *ft_vec_get(const t_vec *vec, size_t at) {
	return at < vec->len ? item_at(vec, at) : NULL;
}

bool ft_vec_insert(t_vec *vec, size_t at, const void *item) {
	/* an item of this same vector moves when the vector grows, and again to open the gap */
	const bool own = ft_is_inside(item, vec->data, vec->len * vec->item_size);
	size_t offset = own ? (size_t)((const char *)item - (char *)vec->data) : 0;

	if (at > vec->len || !ft_vec_reserve(vec, vec->len + 1))
		return false;
	ft_memmove(item_at(vec, at + 1), item_at(vec, at), (vec->len - at) * vec->item_size);
	if (own) {
		if (offset >= at * vec->item_size)
			offset += vec->item_size;
		item = (char *)vec->data + offset;
	}
	ft_memcpy(item_at(vec, at), item, vec->item_size);
	vec->len++;
	return true;
}

bool ft_vec_push(t_vec *vec, const void *item) {
	return ft_vec_insert(vec, vec->len, item);
}

bool ft_vec_remove(t_vec *vec, size_t at, void *removed) {
	if (at >= vec->len)
		return false;
	if (removed)
		ft_memcpy(removed, item_at(vec, at), vec->item_size);
	vec->len--;
	ft_memmove(item_at(vec, at), item_at(vec, at + 1), (vec->len - at) * vec->item_size);
	return true;
}

bool ft_vec_pop(t_vec *vec, void *removed) {
	return vec->len > 0 && ft_vec_remove(vec, vec->len - 1, removed);
}

void ft_vec_clear(t_vec *vec) {
	vec->len = 0;
}

void ft_vec_free(t_vec *vec) {
	free(vec->data);
	*vec = ft_vec_new(vec->item_size);
}
