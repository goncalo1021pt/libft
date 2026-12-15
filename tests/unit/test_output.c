#include "libft.h"
#include "test.h"
#include <fcntl.h>

static void test_text(void) {
	capture_start(STDOUT_FILENO);
	ft_putchar_fd('a', STDOUT_FILENO);
	ft_putstr_fd("bc", STDOUT_FILENO);
	ft_putstr_fd("", STDOUT_FILENO);
	ft_putendl_fd("d", STDOUT_FILENO);
	CHECK_STR(capture_end(), "abcd\n");
}

static void test_numbers(void) {
	const int numbers[] = {0, 7, -7, 10, 1234, INT_MAX, INT_MIN};

	capture_start(STDERR_FILENO);
	for (size_t i = 0; i < sizeof(numbers) / sizeof(*numbers); i++) {
		ft_putnbr_fd(numbers[i], STDERR_FILENO);
		ft_putchar_fd(' ', STDERR_FILENO);
	}
	CHECK_STR(capture_end(), "0 7 -7 10 1234 2147483647 -2147483648 ");
}

static void test_long_numbers(void) {
	const long numbers[] = {0, -1, 2147483648, 123456789012345, LONG_MAX, LONG_MIN};
	char expected[128];
	int len = 0;

	capture_start(STDOUT_FILENO);
	for (size_t i = 0; i < sizeof(numbers) / sizeof(*numbers); i++) {
		len += snprintf(expected + len, sizeof(expected) - (size_t)len, "%ld\n", numbers[i]);
		ft_putlnbr_fd(numbers[i], STDOUT_FILENO);
		ft_putchar_fd('\n', STDOUT_FILENO);
	}
	CHECK_STR(capture_end(), expected);
}

static void test_returns_bytes_written(void) {
	int null = open("/dev/null", O_WRONLY);

	CHECK_INT(ft_putchar_fd('a', null), 1);
	CHECK_INT(ft_putstr_fd("abc", null), 3);
	CHECK_INT(ft_putstr_fd(NULL, null), 0);
	CHECK_INT(ft_putendl_fd("abc", null), 4);
	CHECK_INT(ft_putnbr_fd(-123, null), 4);
	CHECK_INT(ft_putlnbr_fd(0, null), 1);
	close(null);
}

/* writing to /dev/full always fails with "no space left on device" */
static void test_reports_failed_writes(void) {
	int full = open("/dev/full", O_WRONLY);

	CHECK_INT(ft_putchar_fd('a', full), -1);
	CHECK_INT(ft_putstr_fd("abc", full), -1);
	CHECK_INT(ft_putendl_fd("", full), -1);
	CHECK_INT(ft_putnbr_fd(1, full), -1);
	CHECK_INT(ft_putstr_fd("abc", -1), -1);
	close(full);
}

int main(void) {
	RUN(test_text);
	RUN(test_numbers);
	RUN(test_long_numbers);
	RUN(test_returns_bytes_written);
	RUN(test_reports_failed_writes);
	return test_report("output");
}
