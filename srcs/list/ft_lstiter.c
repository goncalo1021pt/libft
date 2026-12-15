#include "libft.h"

// Calls f on the content of every node, first to last
void ft_lstiter(t_list *lst, void (*f)(void *)) {
	for (; lst; lst = lst->next)
		f(lst->content);
}
