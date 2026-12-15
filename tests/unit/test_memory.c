#include "libft.h"
#include "test.h"
#include <string.h>

static void test_memset_bzero(void) {
	char a[16], b[16];

	memset(a, 'x', sizeof(a));
	memset(b, 'x', sizeof(b));
	CHECK(ft_memset(a + 2, 300, 5) == a + 2);
	memset(b + 2, 300, 5);
	CHECK_MEM(a, b, sizeof(a));
	ft_bzero(a + 4, 8);
	memset(b + 4, 0, 8);
	CHECK_MEM(a, b, sizeof(a));
	ft_bzero(a, 0);
	CHECK_MEM(a, b, sizeof(a));
}

static void test_memcpy(void) {
	const char src[] = "bytes\0after a nul";
	char dst[sizeof(src)] = {0};

	CHECK(ft_memcpy(dst, src, sizeof(src)) == dst);
	CHECK_MEM(dst, src, sizeof(src));
}

/* every combination of source, destination and length inside a small buffer */
static void test_memmove_overlaps(void) {
	for (size_t from = 0; from < 10; from++) {
		for (size_t to = 0; to < 10; to++) {
			for (size_t n = 0; n <= 6; n++) {
				char a[] = "0123456789abcdef";
				char b[] = "0123456789abcdef";

				CHECK(ft_memmove(a + to, a + from, n) == a + to);
				memmove(b + to, b + from, n);
				CHECK_MEM(a, b, sizeof(a));
			}
		}
	}
}

static void test_memchr(void) {
	const char s[] = "ab\0cd\xff";

	CHECK(ft_memchr(s, 'c', sizeof(s)) == s + 3);
	CHECK(ft_memchr(s, 0, sizeof(s)) == s + 2);
	CHECK(ft_memchr(s, 0xff, sizeof(s)) == s + 5);
	CHECK(ft_memchr(s, 'c', 3) == NULL);
	CHECK(ft_memchr(s, 'a', 0) == NULL);
}

static void test_memcmp(void) {
	CHECK_INT(ft_memcmp("abc", "abc", 3), 0);
	CHECK(ft_memcmp("abc", "abd", 3) < 0);
	CHECK(ft_memcmp("\xff", "\x01", 1) > 0);
	CHECK(ft_memcmp("a\0b", "a\0c", 3) < 0);
	CHECK_INT(ft_memcmp("abc", "xyz", 0), 0);
}

static void test_memccpy(void) {
	const int stops[] = {'c', 'z', 0, 0xff, 'c' + 256};
	const char src[] = "abc\xff"
	                   "def";

	for (size_t i = 0; i < sizeof(stops) / sizeof(*stops); i++) {
		for (size_t n = 0; n <= sizeof(src); n++) {
			char a[sizeof(src)] = {0};
			char b[sizeof(src)] = {0};
			char *end_a = ft_memccpy(a, src, stops[i], n);
			char *end_b = memccpy(b, src, stops[i], n);

			CHECK_INT(end_a ? end_a - a : -1, end_b ? end_b - b : -1);
			CHECK_MEM(a, b, sizeof(a));
		}
	}
}

static void test_realloc(void) {
	char *p = ft_realloc(NULL, 0, 4);

	ft_memcpy(p, "abc", 4);
	p = ft_realloc(p, 4, 64);
	CHECK_STR(p, "abc");
	p = ft_realloc(p, 64, 2);
	CHECK_MEM(p, "ab", 2);
	malloc_fail_after(0);
	CHECK(ft_realloc(p, 2, 8) == NULL);
	CHECK_MEM(p, "ab", 2);
	CHECK(ft_realloc(p, 2, 0) == NULL);
}

static void test_calloc_overflow(void) {
	void *p = ft_calloc(SIZE_MAX / 2 + 2, 2);

	CHECK(p == NULL);
	free(p);
}

static void test_calloc(void) {
	const char zeros[40] = {0};
	char *p = ft_calloc(10, 4);

	if (CHECK(p != NULL))
		CHECK_MEM(p, zeros, sizeof(zeros));
	free(p);
	malloc_fail_after(0);
	CHECK(ft_calloc(10, 4) == NULL);
}

int main(void) {
	RUN(test_memset_bzero);
	RUN(test_memcpy);
	RUN(test_memmove_overlaps);
	RUN(test_memchr);
	RUN(test_memcmp);
	RUN(test_memccpy);
	RUN(test_realloc);
	RUN(test_calloc);
	RUN(test_calloc_overflow);
	return test_report("memory");
}
