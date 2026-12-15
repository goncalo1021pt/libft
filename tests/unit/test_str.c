#include "libft.h"
#include "test.h"
#include <string.h>

/* the text is right, terminated, and `len` agrees with it */
static void check_is(const t_str *s, const char *expected) {
	CHECK_STR(ft_str_cstr(s), expected);
	CHECK_INT(s->len, strlen(expected));
	CHECK(s->cap == 0 ? s->data == NULL : s->cap > s->len);
}

static void test_append(void) {
	t_str s = {0};

	check_is(&s, "");
	CHECK(ft_str_append(&s, "hello"));
	CHECK(ft_str_append(&s, ""));
	CHECK(ft_str_append_char(&s, ' '));
	CHECK(ft_str_append_n(&s, "world!!!", 5));
	CHECK(ft_str_appendf(&s, " %d%%", 42));
	check_is(&s, "hello world 42%");
	ft_str_clear(&s);
	check_is(&s, "");
	CHECK(ft_str_append(&s, "again"));
	check_is(&s, "again");
	ft_str_free(&s);
	check_is(&s, "");
	ft_str_free(&s);
}

static void test_insert_remove(void) {
	t_str s = {0};

	CHECK(ft_str_insert(&s, 0, "ad", 2));
	CHECK(ft_str_insert(&s, 1, "bc", 2));
	CHECK(ft_str_insert(&s, 4, "e", 1));
	check_is(&s, "abcde");
	CHECK(!ft_str_insert(&s, 6, "x", 1));
	ft_str_remove(&s, 1, 2);
	check_is(&s, "ade");
	ft_str_remove(&s, 3, 1);
	ft_str_remove(&s, 100, 1);
	check_is(&s, "ade");
	ft_str_remove(&s, 1, SIZE_MAX);
	check_is(&s, "a");
	ft_str_free(&s);
}

static void test_binary(void) {
	t_str s = {0};

	CHECK(ft_str_append_n(&s, "a\0b", 3));
	CHECK(ft_str_append_char(&s, '\0'));
	CHECK_INT(s.len, 4);
	CHECK_MEM(s.data, "a\0b\0", 5);
	ft_str_free(&s);
}

/* the source is part of the string itself, with and without growing */
static void test_insert_itself(void) {
	t_str s = {0};

	CHECK(ft_str_append(&s, "0123456789"));
	CHECK(ft_str_append(&s, s.data));
	check_is(&s, "01234567890123456789");
	CHECK(ft_str_insert(&s, 2, s.data + 1, 4));
	check_is(&s, "011234234567890123456789");
	CHECK(ft_str_appendf(&s, "%s", s.data));
	check_is(&s, "011234234567890123456789011234234567890123456789");
	ft_str_free(&s);
}

static void test_take(void) {
	t_str s = {0};
	char *text;

	CHECK(ft_str_append(&s, "mine"));
	text = ft_str_take(&s);
	CHECK_STR(text, "mine");
	check_is(&s, "");
	free(text);
	text = ft_str_take(&s);
	CHECK_STR(text, "");
	free(text);
	malloc_fail_after(0);
	CHECK(ft_str_take(&s) == NULL);
}

static void test_failures_change_nothing(void) {
	t_str s = {0};

	malloc_fail_after(0);
	CHECK(!ft_str_append(&s, "a"));
	check_is(&s, "");
	malloc_fail_off();
	CHECK(ft_str_append(&s, "0123456789"));
	malloc_fail_after(0);
	CHECK(!ft_str_append(&s, "a text that does not fit"));
	CHECK(!ft_str_append(&s, s.data));
	CHECK(!ft_str_appendf(&s, "%d", 1));
	malloc_fail_after(1);
	CHECK(!ft_str_append(&s, s.data));
	malloc_fail_after(1);
	CHECK(!ft_str_appendf(&s, "%30d", 1));
	malloc_fail_off();
	CHECK(!ft_str_reserve(&s, SIZE_MAX));
	CHECK(!ft_str_insert(&s, 0, "a", SIZE_MAX));
	check_is(&s, "0123456789");
	ft_str_free(&s);
}

static void test_reserve(void) {
	t_str s = {0};

	CHECK(ft_str_reserve(&s, 1000));
	check_is(&s, "");
	malloc_fail_after(0);
	for (int i = 0; i < 1000; i++)
		CHECK(ft_str_append_char(&s, 'a'));
	CHECK_INT(s.len, 1000);
	ft_str_free(&s);
}

/* thousands of random edits, compared with the same edits on a plain array */
static void test_random_edits(void) {
	char model[4096] = "";
	size_t len = 0;
	t_str s = {0};

	srand(42);
	for (int i = 0; i < 5000; i++) {
		const size_t at = (size_t)rand() % (len + 1);
		const size_t n = (size_t)rand() % 12;

		if (rand() % 2 && len + n < sizeof(model)) {
			memmove(model + at + n, model + at, len - at + 1);
			memcpy(model + at, "abcdefghijkl", n);
			len += n;
			ft_str_insert(&s, at, "abcdefghijkl", n);
		} else {
			const size_t removed = n < len - at ? n : len - at;

			memmove(model + at, model + at + removed, len - at - removed + 1);
			len -= removed;
			ft_str_remove(&s, at, n);
		}
		if (!CHECK(s.len == len && strcmp(ft_str_cstr(&s), model) == 0))
			break;
	}
	ft_str_free(&s);
}

int main(void) {
	RUN(test_append);
	RUN(test_insert_remove);
	RUN(test_binary);
	RUN(test_insert_itself);
	RUN(test_take);
	RUN(test_failures_change_nothing);
	RUN(test_reserve);
	RUN(test_random_edits);
	return test_report("str");
}
