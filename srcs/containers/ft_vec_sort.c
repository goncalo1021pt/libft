#include "libft.h"

typedef int (*t_compare)(const void *, const void *);

static void swap(char *a, char *b, size_t size) {
	for (size_t i = 0; i < size; i++) {
		char tmp = a[i];

		a[i] = b[i];
		b[i] = tmp;
	}
}

/* moves the item at `root` down until neither of its children is bigger */
static void sift_down(char *data, size_t root, size_t len, size_t size, t_compare compare) {
	size_t child;

	while ((child = root * 2 + 1) < len) {
		if (child + 1 < len && compare(data + child * size, data + (child + 1) * size) < 0)
			child++;
		if (compare(data + root * size, data + child * size) >= 0)
			return;
		swap(data + root * size, data + child * size, size);
		root = child;
	}
}

// Heapsort: needs no extra memory, so it can't fail, and it's O(n log n) for any input
void ft_vec_sort(t_vec *vec, t_compare compare) {
	for (size_t i = vec->len / 2; i-- > 0;)
		sift_down(vec->data, i, vec->len, vec->item_size, compare);
	for (size_t end = vec->len; end > 1; end--) {
		swap(vec->data, (char *)vec->data + (end - 1) * vec->item_size, vec->item_size);
		sift_down(vec->data, 0, end - 1, vec->item_size, compare);
	}
}
