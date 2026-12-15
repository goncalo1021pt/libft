#include "libft.h"

t_list *ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *)) {
	t_list *newlist;
	t_list *newnode;
	void *tmp;

	newlist = NULL;
	while (lst != NULL) {
		tmp = f(lst->content);
		newnode = ft_lstnew(tmp);
		if (!newnode) {
			del(tmp);
			ft_lstclear(&newlist, del);
			return NULL;
		}
		ft_lstadd_back(&newlist, newnode);
		lst = lst->next;
	}
	return newlist;
}
