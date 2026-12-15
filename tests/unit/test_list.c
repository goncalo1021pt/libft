#include "libft.h"
#include "test.h"

static int g_deleted;

static void delete_content(void *content) {
	g_deleted++;
	free(content);
}

static void *duplicate(void *content) {
	return ft_strdup(content);
}

/* "a" -> "b" -> "c" */
static t_list *make_list(void) {
	t_list *list = NULL;

	ft_lstadd_back(&list, ft_lstnew(ft_strdup("b")));
	ft_lstadd_back(&list, ft_lstnew(ft_strdup("c")));
	ft_lstadd_front(&list, ft_lstnew(ft_strdup("a")));
	return list;
}

static void test_build_and_clear(void) {
	t_list *list = make_list();

	CHECK_INT(ft_lstsize(list), 3);
	CHECK_STR(list->content, "a");
	CHECK_STR(list->next->content, "b");
	CHECK_STR(ft_lstlast(list)->content, "c");
	g_deleted = 0;
	ft_lstclear(&list, delete_content);
	CHECK(list == NULL);
	CHECK_INT(g_deleted, 3);
}

static char g_visited[8];

static void remember(void *content) {
	ft_strlcat(g_visited, content, sizeof(g_visited));
}

static void test_iter_goes_forward(void) {
	t_list *list = make_list();

	g_visited[0] = '\0';
	ft_lstiter(list, remember);
	CHECK_STR(g_visited, "abc");
	ft_lstclear(&list, delete_content);
}

static void test_add_back_null_list(void) {
	ft_lstadd_back(NULL, NULL);
	CHECK(true);
}

static void test_empty(void) {
	t_list *list = NULL;

	CHECK_INT(ft_lstsize(NULL), 0);
	CHECK(ft_lstlast(NULL) == NULL);
	ft_lstclear(&list, delete_content);
	CHECK(list == NULL);
}

static void test_delone(void) {
	g_deleted = 0;
	ft_lstdelone(ft_lstnew(ft_strdup("a")), delete_content);
	CHECK_INT(g_deleted, 1);
}

static void test_map(void) {
	t_list *list = make_list();
	t_list *copy = ft_lstmap(list, duplicate, delete_content);

	CHECK_INT(ft_lstsize(copy), 3);
	CHECK_STR(copy->content, "a");
	CHECK(copy->content != list->content);
	CHECK_STR(ft_lstlast(copy)->content, "c");
	ft_lstclear(&copy, delete_content);

	/* second node fails: everything made so far must be freed (valgrind checks it) */
	g_deleted = 0;
	malloc_fail_after(3);
	CHECK(ft_lstmap(list, duplicate, delete_content) == NULL);
	malloc_fail_off();
	CHECK_INT(g_deleted, 2);
	ft_lstclear(&list, delete_content);
}

int main(void) {
	RUN(test_build_and_clear);
	RUN(test_iter_goes_forward);
	RUN(test_add_back_null_list);
	RUN(test_empty);
	RUN(test_delone);
	RUN(test_map);
	return test_report("list");
}
