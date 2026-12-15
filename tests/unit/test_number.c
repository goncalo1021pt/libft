#include "libft.h"
#include "test.h"
#include <stdio.h>

static void test_atoi(void) {
	const char *inputs[] = {"0",     "42",  "-42", "+7",  " \t\n\v\f\r12", "12abc3",
	                        "--5",   "+-5", "",    "abc", "2147483647",    "-2147483647",
	                        "00012", "- 1", "-",   "1 2"};

	for (size_t i = 0; i < sizeof(inputs) / sizeof(*inputs); i++)
		CHECK_INT(ft_atoi(inputs[i]), atoi(inputs[i]));
}

static void test_itoa(void) {
	const int numbers[] = {0, 1, -1, 9, 10, -10, 12345, -98765, INT_MAX, INT_MIN};
	char expected[32];

	for (size_t i = 0; i < sizeof(numbers) / sizeof(*numbers); i++) {
		char *s = ft_itoa(numbers[i]);

		snprintf(expected, sizeof(expected), "%d", numbers[i]);
		CHECK_STR(s, expected);
		free(s);
	}
	malloc_fail_after(0);
	CHECK(ft_itoa(42) == NULL);
}

int main(void) {
	RUN(test_atoi);
	RUN(test_itoa);
	return test_report("number");
}
