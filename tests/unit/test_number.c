#include "libft.h"
#include "test.h"
#include <stdio.h>

static void test_atoi(void) {
	const char *inputs[] = {"0",
	                        "42",
	                        "-42",
	                        "+7",
	                        " \t\n\v\f\r12",
	                        "12abc3",
	                        "--5",
	                        "+-5",
	                        "",
	                        "abc",
	                        "2147483647",
	                        "-2147483647",
	                        "-2147483648",
	                        "2147483648",
	                        "99999999999999999999",
	                        "-99999999999999999999",
	                        "00012",
	                        "- 1",
	                        "-",
	                        "1 2"};

	for (size_t i = 0; i < sizeof(inputs) / sizeof(*inputs); i++)
		CHECK_INT(ft_atoi(inputs[i]), atoi(inputs[i]));
}

static void test_atoi_long(void) {
	const char *inputs[] = {"0",
	                        " -42x",
	                        "9223372036854775807",
	                        "9223372036854775808",
	                        "-9223372036854775808",
	                        "-9223372036854775809",
	                        "99999999999999999999"};

	for (size_t i = 0; i < sizeof(inputs) / sizeof(*inputs); i++)
		CHECK_INT(ft_atoi_long(inputs[i]), atol(inputs[i]));
}

static void test_is_valid_decimal(void) {
	const char *valid[] = {"0", "12", "1.5", ".5", "5."};
	const char *invalid[] = {NULL, "", ".", "1.2.3", "-1", "+1", " 1", "1e5", "a"};

	for (size_t i = 0; i < sizeof(valid) / sizeof(*valid); i++)
		CHECK(ft_is_valid_decimal(valid[i]));
	for (size_t i = 0; i < sizeof(invalid) / sizeof(*invalid); i++)
		CHECK(!ft_is_valid_decimal(invalid[i]));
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
	RUN(test_atoi_long);
	RUN(test_is_valid_decimal);
	RUN(test_itoa);
	return test_report("number");
}
