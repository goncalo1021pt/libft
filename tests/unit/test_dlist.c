#include "libft.h"
#include "test.h"

/* the contents are right in both directions, and the ends and the length agree */
static void check_is(const t_dlist *list, const char *expected) {
	char forward[32] = "", backward[32] = "";
	const size_t len = ft_strlen(expected);
	size_t i = len;

	for (const t_dnode *node = list->first; node; node = node->next)
		ft_strlcat(forward, node->content, sizeof(forward));
	for (const t_dnode *node = list->last; node && i > 0; node = node->prev)
		backward[--i] = *(char *)node->content;
	CHECK_STR(forward, expected);
	CHECK_STR(backward, expected);
	CHECK_INT(list->len, len);
	CHECK((list->first == NULL) == (len == 0) && (list->last == NULL) == (len == 0));
	CHECK(!list->first || (!list->first->prev && !list->last->next));
}

static void test_add(void) {
	t_dlist list = {0};
	t_dnode *c;

	check_is(&list, "");
	c = ft_dlist_push_back(&list, "c");
	CHECK_STR(c->content, "c");
	ft_dlist_push_front(&list, "a");
	ft_dlist_push_back(&list, "d");
	ft_dlist_insert_before(&list, c, "b");
	ft_dlist_insert_before(&list, NULL, "e");
	check_is(&list, "abcde");
	ft_dlist_free(&list, NULL);
	check_is(&list, "");
	ft_dlist_push_front(&list, "x");
	check_is(&list, "x");
	ft_dlist_free(&list, NULL);
}

static void test_remove(void) {
	t_dlist list = {0};
	t_dnode *b, *c;

	ft_dlist_push_back(&list, "a");
	b = ft_dlist_push_back(&list, "b");
	c = ft_dlist_push_back(&list, "c");
	ft_dlist_push_back(&list, "d");
	CHECK_STR(ft_dlist_remove(&list, b), "b");
	check_is(&list, "acd");
	CHECK_STR(ft_dlist_remove(&list, list.first), "a");
	check_is(&list, "cd");
	CHECK_STR(ft_dlist_remove(&list, list.last), "d");
	check_is(&list, "c");
	CHECK_STR(ft_dlist_remove(&list, c), "c");
	check_is(&list, "");
	CHECK(ft_dlist_remove(&list, list.first) == NULL);
	check_is(&list, "");
}

static void test_owned_contents_and_failure(void) {
	t_dlist list = {0};

	ft_dlist_push_back(&list, ft_strdup("a"));
	ft_dlist_push_back(&list, ft_strdup("b"));
	malloc_fail_after(0);
	CHECK(ft_dlist_push_back(&list, "x") == NULL);
	CHECK(ft_dlist_push_front(&list, "x") == NULL);
	malloc_fail_off();
	check_is(&list, "ab");
	ft_dlist_free(&list, free);
	check_is(&list, "");
}

int main(void) {
	RUN(test_add);
	RUN(test_remove);
	RUN(test_owned_contents_and_failure);
	return test_report("dlist");
}
