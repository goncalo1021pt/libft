#include "libft.h"
#include "test.h"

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

int main(void) {
	RUN(test_text);
	RUN(test_numbers);
	return test_report("output");
}
