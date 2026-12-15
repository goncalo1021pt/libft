#include "libft.h"

t_dnode *ft_dlist_insert_before(t_dlist *list, t_dnode *next, void *content) {
	t_dnode *node = malloc(sizeof(*node));

	if (!node)
		return NULL;
	node->content = content;
	node->next = next;
	node->prev = next ? next->prev : list->last;
	if (node->prev)
		node->prev->next = node;
	else
		list->first = node;
	if (next)
		next->prev = node;
	else
		list->last = node;
	list->len++;
	return node;
}

t_dnode *ft_dlist_push_front(t_dlist *list, void *content) {
	return ft_dlist_insert_before(list, list->first, content);
}

t_dnode *ft_dlist_push_back(t_dlist *list, void *content) {
	return ft_dlist_insert_before(list, NULL, content);
}

void *ft_dlist_remove(t_dlist *list, t_dnode *node) {
	void *content;

	if (!node)
		return NULL;
	content = node->content;
	if (node->prev)
		node->prev->next = node->next;
	else
		list->first = node->next;
	if (node->next)
		node->next->prev = node->prev;
	else
		list->last = node->prev;
	list->len--;
	free(node);
	return content;
}

void ft_dlist_free(t_dlist *list, void (*del)(void *)) {
	while (list->first) {
		void *content = ft_dlist_remove(list, list->first);

		if (del)
			del(content);
	}
}
