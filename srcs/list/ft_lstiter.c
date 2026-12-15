#include "libft.h"

void ft_lstiter(t_list *lst, void (*f)(void *)) {
	if (lst == NULL)
		return;
	ft_lstiter(lst->next, f);
	f(lst->content);
}
