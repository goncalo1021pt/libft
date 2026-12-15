#include "libft.h"
#include "test.h"
#include <string.h>
#include <strings.h>

static int sign(int n) {
	return (n > 0) - (n < 0);
}

/* checks an allocated string and frees it */
#define CHECK_OWNED(expr, expected)                                                                \
	do {                                                                                           \
		char *owned_ = (expr);                                                                     \
		CHECK_STR(owned_, expected);                                                               \
		free(owned_);                                                                              \
	} while (0)

static void test_strlen(void) {
	CHECK_INT(ft_strlen(""), 0);
	CHECK_INT(ft_strlen("hello"), 5);
	CHECK_INT(ft_strlen(NULL), 0);
}

static void test_search(void) {
	const char s[] = "hello world";

	for (int c = 0; c < 128; c++) {
		CHECK(ft_strchr(s, c) == strchr(s, c));
		CHECK(ft_strrchr(s, c) == strrchr(s, c));
	}
}

static void test_strcmp_strncmp(void) {
	const char *words[] = {"", "a", "abc", "abd", "abcd", "\xff"};
	const size_t count = sizeof(words) / sizeof(*words);

	for (size_t i = 0; i < count; i++)
		for (size_t j = 0; j < count; j++) {
			CHECK_INT(sign(ft_strcmp(words[i], words[j])), sign(strcmp(words[i], words[j])));
			for (size_t n = 0; n < 6; n++)
				CHECK_INT(sign(ft_strncmp(words[i], words[j], n)),
				          sign(strncmp(words[i], words[j], n)));
		}
}

static void test_strnstr(void) {
	char s[] = "aaab needle";

	CHECK(ft_strnstr(s, "", 0) == s);
	CHECK(ft_strnstr(s, "aab", 11) == s + 1);
	CHECK(ft_strnstr(s, "needle", 11) == s + 5);
	CHECK(ft_strnstr(s, "needle", 10) == NULL);
	CHECK(ft_strnstr(s, "nope", 11) == NULL);
}

static void test_strlcpy_strlcat(void) {
	char buf[6] = "zzzzz";

	CHECK_INT(ft_strlcpy(buf, "abcdefgh", 0), 8);
	CHECK_STR(buf, "zzzzz");
	CHECK_INT(ft_strlcpy(buf, "abcdefgh", sizeof(buf)), 8);
	CHECK_STR(buf, "abcde");
	CHECK_INT(ft_strlcpy(buf, "ab", sizeof(buf)), 2);
	CHECK_STR(buf, "ab");
	CHECK_INT(ft_strlcat(buf, "cdefg", sizeof(buf)), 7);
	CHECK_STR(buf, "abcde");
}

static void test_strdup_strjoin(void) {
	CHECK_OWNED(ft_strdup("copy"), "copy");
	CHECK_OWNED(ft_strdup(""), "");
	CHECK_OWNED(ft_strjoin("foo", "bar"), "foobar");
	CHECK_OWNED(ft_strjoin("", ""), "");
	CHECK_OWNED(ft_strjoin(NULL, "bar"), "bar");
	CHECK_OWNED(ft_strjoin("foo", NULL), "foo");
	CHECK(ft_strdup(NULL) == NULL);
	malloc_fail_after(0);
	CHECK(ft_strdup("copy") == NULL);
	CHECK(ft_strjoin("foo", "bar") == NULL);
}

static void test_substr_strtrim(void) {
	CHECK_OWNED(ft_substr("hello", 1, 3), "ell");
	CHECK_OWNED(ft_substr("hello", 3, 100), "lo");
	CHECK_OWNED(ft_substr("hello", 100, 2), "");
	CHECK_OWNED(ft_strtrim("  hi there ", " "), "hi there");
	CHECK_OWNED(ft_strtrim("xxxx", "x"), "");
	CHECK_OWNED(ft_strtrim("abc", ""), "abc");
}

static void check_split(const char *s, const char *const *expected) {
	char **words = ft_split(s, ' ');
	size_t i = 0;

	if (!CHECK(words != NULL))
		return;
	for (; words[i] && expected[i]; i++)
		CHECK_STR(words[i], expected[i]);
	CHECK(words[i] == NULL && expected[i] == NULL);
	ft_free_split(words);
}

/* fail each of the four allocations in turn (array + three words); the sanitizers and valgrind
 * check that what was already allocated is freed, once */
static void test_split_malloc_failures(void) {
	for (int i = 0; i < 4; i++) {
		malloc_fail_after(i);
		CHECK(ft_split("one two three", ' ') == NULL);
	}
	malloc_fail_off();
	CHECK(ft_split(NULL, ' ') == NULL);
	ft_free_split(NULL);
}

static void test_split(void) {
	check_split("  one two   three ", (const char *[]){"one", "two", "three", NULL});
	check_split("one", (const char *[]){"one", NULL});
	check_split("    ", (const char *[]){NULL});
	check_split("", (const char *[]){NULL});
}

static void test_strcpy_strncpy_strncat(void) {
	for (size_t n = 0; n <= 8; n++) {
		char a[16], b[16];

		memset(a, 'x', sizeof(a));
		memset(b, 'x', sizeof(b));
		CHECK(ft_strncpy(a, "hello", n) == a);
		strncpy(b, "hello", n);
		CHECK_MEM(a, b, sizeof(a));
		CHECK(ft_strcpy(a, "hi") == a);
		CHECK_STR(a, "hi");
		CHECK(ft_strncat(a, "hello", n) == a);
		strcpy(b, "hi");
		strncat(b, "hello", n);
		CHECK_STR(a, b);
	}
}

static void test_strspn(void) {
	CHECK_INT(ft_strspn("aabbc", "ab"), 4);
	CHECK_INT(ft_strspn("abc", ""), 0);
	CHECK_INT(ft_strspn("abc", "cba"), 3);
	CHECK_INT(ft_strspn("", "a"), 0);
}

/* dest has no terminator inside size: it must not be read past it */
static void test_strlcat_full_buffer(void) {
	char *dest = malloc(3);

	memcpy(dest, "abc", 3);
	CHECK_INT(ft_strlcat(dest, "de", 3), 5);
	CHECK_MEM(dest, "abc", 3);
	CHECK_INT(ft_strlcat(dest, "de", 0), 2);
	free(dest);
}

static void test_substr_huge_len(void) {
	CHECK_OWNED(ft_substr("hello", 2, SIZE_MAX), "llo");
	CHECK_OWNED(ft_substr("hello", 0, SIZE_MAX), "hello");
}

static char add_index(unsigned int i, char c) {
	return (char)(c + (char)i);
}

static void add_index_in_place(unsigned int i, char *c) {
	*c = add_index(i, *c);
}

static void test_map_and_iterate(void) {
	char s[] = "aaaa";

	CHECK_OWNED(ft_strmapi("aaaa", add_index), "abcd");
	ft_striteri(s, add_index_in_place);
	CHECK_STR(s, "abcd");
}

/* every pair of these strings, compared with libc */
static void test_search_functions_match_libc(void) {
	const char *words[] = {"",    "a",   "b",      "ab", "ba", "aab", "aaab",  "abc",  "ABC",
	                       "AbD", "cab", "abcabc", "[",  "{",  "@`",  "\xc9z", "\xe9", "a b,c"};
	const size_t count = sizeof(words) / sizeof(*words);

	for (size_t i = 0; i < count; i++) {
		for (size_t j = 0; j < count; j++) {
			const char *a = words[i];
			const char *b = words[j];

			CHECK(ft_strstr(a, b) == strstr(a, b));
			CHECK(ft_strpbrk(a, b) == strpbrk(a, b));
			CHECK_INT(ft_strcspn(a, b), strcspn(a, b));
			CHECK_INT(ft_strspn(a, b), strspn(a, b));
			CHECK_INT(sign(ft_strcasecmp(a, b)), sign(strcasecmp(a, b)));
			for (size_t n = 0; n < 5; n++)
				CHECK_INT(sign(ft_strncasecmp(a, b, n)), sign(strncasecmp(a, b, n)));
		}
	}
}

static void test_strnlen_strndup(void) {
	char *raw = malloc(3);

	memcpy(raw, "abc", 3);
	CHECK_INT(ft_strnlen(raw, 3), 3);
	CHECK_INT(ft_strnlen("ab", 10), 2);
	CHECK_INT(ft_strnlen("ab", 0), 0);
	CHECK_OWNED(ft_strndup(raw, 3), "abc");
	CHECK_OWNED(ft_strndup(raw, 0), "");
	CHECK_OWNED(ft_strndup("ab", SIZE_MAX), "ab");
	free(raw);
	malloc_fail_after(0);
	CHECK(ft_strndup("ab", 2) == NULL);
}

static void test_strtok_r(void) {
	const char *inputs[] = {"", ",", "a", "a,b", ",,a, b;;c,", "no delimiters", " a"};

	for (size_t i = 0; i < sizeof(inputs) / sizeof(*inputs); i++) {
		char a[32], b[32];
		char *save_a, *save_b, *token;

		strcpy(a, inputs[i]);
		strcpy(b, inputs[i]);
		token = strtok_r(b, ",; ", &save_b);
		CHECK_STR(ft_strtok_r(a, ",; ", &save_a), token);
		/* and keeps returning NULL once it's done */
		for (int calls = 0; calls < 5; calls++) {
			token = strtok_r(NULL, ",; ", &save_b);
			CHECK_STR(ft_strtok_r(NULL, ",; ", &save_a), token);
		}
	}
}

static void test_starts_and_ends_with(void) {
	CHECK(ft_str_starts_with("hello", "he"));
	CHECK(ft_str_starts_with("hello", ""));
	CHECK(ft_str_starts_with("hello", "hello"));
	CHECK(!ft_str_starts_with("hello", "hello!"));
	CHECK(!ft_str_starts_with("hello", "el"));
	CHECK(ft_str_ends_with("hello", "lo"));
	CHECK(ft_str_ends_with("hello", ""));
	CHECK(ft_str_ends_with("hello", "hello"));
	CHECK(!ft_str_ends_with("hello", "!hello"));
	CHECK(!ft_str_ends_with("hello", "ll"));
}

static void test_strreplace(void) {
	CHECK_OWNED(ft_strreplace("a-b-c", "-", "+"), "a+b+c");
	CHECK_OWNED(ft_strreplace("a-b-c", "-", ""), "abc");
	CHECK_OWNED(ft_strreplace("a-b-c", "-", " and "), "a and b and c");
	CHECK_OWNED(ft_strreplace("--", "-", "--"), "----");
	CHECK_OWNED(ft_strreplace("aaa", "aa", "b"), "ba");
	CHECK_OWNED(ft_strreplace("abc", "x", "y"), "abc");
	CHECK_OWNED(ft_strreplace("abc", "", "y"), "abc");
	CHECK_OWNED(ft_strreplace("", "a", "b"), "");
	CHECK_OWNED(ft_strreplace("abc", "abc", ""), "");
	malloc_fail_after(0);
	CHECK(ft_strreplace("abc", "b", "x") == NULL);
}

static void test_strjoin_all(void) {
	char *words[] = {"one", "", "three", NULL};
	char **split = ft_split("a b c", ' ');

	CHECK_OWNED(ft_strjoin_all(words, ", "), "one, , three");
	CHECK_OWNED(ft_strjoin_all(words, ""), "onethree");
	CHECK_OWNED(ft_strjoin_all(words + 2, ", "), "three");
	CHECK_OWNED(ft_strjoin_all(words + 3, ", "), "");
	CHECK_OWNED(ft_strjoin_all(split, "/"), "a/b/c");
	ft_free_split(split);
	malloc_fail_after(0);
	CHECK(ft_strjoin_all(words, ", ") == NULL);
}

int main(void) {
	RUN(test_strlen);
	RUN(test_search);
	RUN(test_strcmp_strncmp);
	RUN(test_strcpy_strncpy_strncat);
	RUN(test_strspn);
	RUN(test_strlcat_full_buffer);
	RUN(test_substr_huge_len);
	RUN(test_split_malloc_failures);
	RUN(test_strnstr);
	RUN(test_strlcpy_strlcat);
	RUN(test_strdup_strjoin);
	RUN(test_substr_strtrim);
	RUN(test_split);
	RUN(test_map_and_iterate);
	RUN(test_search_functions_match_libc);
	RUN(test_strnlen_strndup);
	RUN(test_strtok_r);
	RUN(test_starts_and_ends_with);
	RUN(test_strreplace);
	RUN(test_strjoin_all);
	return test_report("string");
}
