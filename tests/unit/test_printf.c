#include "libft.h"
#include "test.h"
#include <errno.h>
#include <fcntl.h>
#include <string.h>

/* Formats with libc and with libft, and compares the text and the returned length.
 * The formats are built at run time or deliberately odd, so the compiler can't check them. */
static void compare(const char *format, ...) {
	char expected[512], actual[512];
	va_list args, again;
	int expected_len, actual_len;

	va_start(args, format);
	va_copy(again, args);
	memset(expected, 'x', sizeof(expected));
	memset(actual, 'x', sizeof(actual));
	expected_len = vsnprintf(expected, sizeof(expected), format, args);
	actual_len = ft_vsnprintf(actual, sizeof(actual), format, again);
	va_end(again);
	va_end(args);
	if (!CHECK(expected_len == actual_len && memcmp(expected, actual, sizeof(actual)) == 0))
		printf("     \"%s\": got %d \"%s\", expected %d \"%s\"\n", format, actual_len, actual,
		       expected_len, expected);
}

static const char *const g_widths[] = {"", "1", "7", "30"};
static const char *const g_precisions[] = {"", ".", ".0", ".1", ".5", ".25"};

#define COUNT(array) (sizeof(array) / sizeof(*(array)))

/* calls try() with every mix of the given flags, widths and precisions */
static void for_each_format(const char *flags, const char *conversion,
                            void (*try)(const char *format)) {
	const size_t flag_count = strlen(flags);

	for (size_t mask = 0; mask < (size_t)1 << flag_count; mask++) {
		char chosen[8] = "";

		for (size_t i = 0; i < flag_count; i++)
			if (mask & ((size_t)1 << i))
				strncat(chosen, flags + i, 1);
		for (size_t w = 0; w < COUNT(g_widths); w++) {
			for (size_t p = 0; p < COUNT(g_precisions); p++) {
				char format[64];

				snprintf(format, sizeof(format), "<%%%s%s%s%s>", chosen, g_widths[w],
				         g_precisions[p], conversion);
				try(format);
			}
		}
	}
}

static void try_int(const char *format) {
	const int numbers[] = {0, 1, -1, 42, -12345, INT_MAX, INT_MIN};

	for (size_t i = 0; i < COUNT(numbers); i++)
		compare(format, numbers[i]);
}

static void try_string(const char *format) {
	compare(format, "");
	compare(format, "hello");
	compare(format, "a longer string, over the width");
	compare(format, NULL);
}

static void try_char(const char *format) {
	compare(format, 'a');
	compare(format, '\0');
	compare(format, 0xe9);
}

static void try_pointer(const char *format) {
	compare(format, NULL);
	compare(format, (void *)1);
	compare(format, (void *)format);
	compare(format, (void *)UINTPTR_MAX);
}

static void test_every_combination(void) {
	for_each_format("-0+ ", "d", try_int);
	for_each_format("-0+ ", "i", try_int);
	for_each_format("-0", "u", try_int);
	for_each_format("-0#", "o", try_int);
	for_each_format("-0#", "x", try_int);
	for_each_format("-0#", "X", try_int);
	for_each_format("-", "s", try_string);
	for_each_format("-", "c", try_char);
	for_each_format("-", "p", try_pointer);
}

#define COMPARE_LENGTH(length, type, ...)                                                          \
	do {                                                                                           \
		const type values_[] = {0, 1, (type) - 1, __VA_ARGS__};                                    \
		for (size_t i_ = 0; i_ < COUNT(values_); i_++) {                                           \
			compare("%" length "d", values_[i_]);                                                  \
			compare("%" length "u", values_[i_]);                                                  \
			compare("%#" length "o", values_[i_]);                                                 \
			compare("%#" length "x", values_[i_]);                                                 \
		}                                                                                          \
	} while (0)

static void test_lengths(void) {
	COMPARE_LENGTH("hh", int, 127, 128, 255, 256, -129);
	COMPARE_LENGTH("h", int, 32767, 32768, 65535, 65536, -32769);
	COMPARE_LENGTH("l", long, LONG_MAX, LONG_MIN);
	COMPARE_LENGTH("ll", long long, LLONG_MAX, LLONG_MIN);
	COMPARE_LENGTH("j", intmax_t, INTMAX_MAX, INTMAX_MIN);
	COMPARE_LENGTH("z", ssize_t, SSIZE_MAX);
	COMPARE_LENGTH("t", ptrdiff_t, PTRDIFF_MAX, PTRDIFF_MIN);
}

static void test_stars(void) {
	const int values[] = {0, 1, 12, -12, -1};

	for (size_t i = 0; i < COUNT(values); i++) {
		for (size_t j = 0; j < COUNT(values); j++) {
			compare("<%*.*d>", values[i], values[j], 42);
			compare("<%0*.*x>", values[i], values[j], 42);
			compare("<%-*.*s>", values[i], values[j], "hello");
		}
	}
}

static void test_text_and_many_arguments(void) {
	compare("");
	compare("plain text");
	compare("100%%");
	compare("%d%%%s", 5, "x");
	/* more than fit in registers, so some come from the stack */
	compare("%d %s %ld %c %x %u %s %d %lld %p %s", 1, "two", 3L, '4', 5, 6U, "seven", 8, 9LL,
	        (void *)10, "eleven");
}

static void test_string_precision_stops_reading(void) {
	char *raw = malloc(3);

	memcpy(raw, "abc", 3);
	compare("%.3s", raw);
	compare("%.2s", raw);
	free(raw);
}

static void test_snprintf_truncates(void) {
	for (size_t size = 0; size < 12; size++) {
		char a[16], b[16];

		memset(a, 'x', sizeof(a));
		memset(b, 'x', sizeof(b));
		CHECK_INT(ft_snprintf(a, size, "%s%5d", "abc", 42), 8);
		if (size > 0)
			memcpy(b, "abc   42", size - 1 < 8 ? size - 1 : 8);
		if (size > 0)
			b[size - 1 < 8 ? size - 1 : 8] = '\0';
		CHECK_MEM(a, b, sizeof(a));
	}
	CHECK_INT(ft_snprintf(NULL, 0, "%d", 12345), 5);
}

static void test_sprintf_asprintf(void) {
	char buf[32];
	char *s;

	CHECK_INT(ft_sprintf(buf, "%s-%03d", "id", 7), 6);
	CHECK_STR(buf, "id-007");
	CHECK_INT(ft_asprintf(&s, "%s-%2000d", "id", 7), 2003);
	if (CHECK(s != NULL))
		CHECK_INT(strlen(s), 2003);
	free(s);
	malloc_fail_after(0);
	CHECK_INT(ft_asprintf(&s, "%d", 1), -1);
	CHECK(s == NULL);
}

static void test_file_descriptors(void) {
	int null = open("/dev/null", O_WRONLY);
	int full = open("/dev/full", O_WRONLY);
	char expected[3002];

	capture_start(STDOUT_FILENO);
	CHECK_INT(ft_printf("%s %d\n", "out", 1), 6);
	CHECK_STR(capture_end(), "out 1\n");
	capture_start(STDERR_FILENO);
	CHECK_INT(ft_dprintf(STDERR_FILENO, "%s ", "err"), 4);
	CHECK_INT(ft_fprintf(STDERR_FILENO, "%#x", 255), 4);
	CHECK_STR(capture_end(), "err 0xff");

	/* longer than the internal buffer */
	memset(expected, ' ', 3000);
	strcpy(expected + 3000, "a");
	capture_start(STDOUT_FILENO);
	CHECK_INT(ft_printf("%3001c", 'a'), 3001);
	CHECK_STR(capture_end(), expected);

	CHECK_INT(ft_dprintf(null, "%5000d", 1), 5000);
	CHECK_INT(ft_dprintf(full, "a"), -1);
	CHECK_INT(ft_dprintf(full, "%5000d", 1), -1);
	errno = 0;
	CHECK_INT(ft_dprintf(-1, "a"), -1);
	CHECK_INT(errno, EBADF);
	close(null);
	close(full);
}

static int call(char *buf, size_t size, const char *format, ...) {
	va_list args;
	int len;

	va_start(args, format);
	errno = 0;
	len = ft_vsnprintf(buf, size, format, args);
	va_end(args);
	return len;
}

static void test_errors(void) {
	char buf[16];

	CHECK_INT(call(buf, sizeof(buf), "ab%f%s", 1.5, "never read"), -1);
	CHECK_INT(errno, EINVAL);
	CHECK_STR(buf, "ab");
	CHECK_INT(call(buf, sizeof(buf), "ab%"), -1);
	CHECK_INT(call(buf, sizeof(buf), "%-5"), -1);
	CHECK_INT(call(buf, sizeof(buf), "%l"), -1);
	CHECK_INT(call(buf, sizeof(buf), NULL), -1);
	CHECK_STR(buf, "");
	/* the length has to fit in an int */
	CHECK_INT(call(buf, sizeof(buf), "%2147483647d", 1), INT_MAX);
	CHECK_INT(call(buf, sizeof(buf), "a%2147483647d", 1), -1);
	CHECK_INT(errno, EOVERFLOW);
	CHECK_INT(call(buf, sizeof(buf), "%99999999999999999999999d", 1), -1);
	CHECK_INT(call(buf, sizeof(buf), "%.99999999999999999999999d", 1), -1);
	CHECK_INT(call(buf, sizeof(buf), "%*d", INT_MIN, 1), -1);
}

int main(void) {
	RUN(test_every_combination);
	RUN(test_lengths);
	RUN(test_stars);
	RUN(test_text_and_many_arguments);
	RUN(test_string_precision_stops_reading);
	RUN(test_snprintf_truncates);
	RUN(test_sprintf_asprintf);
	RUN(test_file_descriptors);
	RUN(test_errors);
	return test_report("printf");
}
