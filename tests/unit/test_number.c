#include "libft.h"
#include "test.h"
#include <errno.h>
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

/* every input in every base, comparing the value, where it stopped and errno */
static void test_strtol_strtoul(void) {
	const char *inputs[] = {"",
	                        " ",
	                        "-",
	                        "+",
	                        "0",
	                        "-0",
	                        "42",
	                        " \t\n+42rest",
	                        "-42",
	                        "--1",
	                        "- 1",
	                        "010",
	                        "089",
	                        "0x",
	                        "0xg",
	                        "0x1F",
	                        "-0X1fz",
	                        "0b11",
	                        "x1",
	                        "zZ",
	                        "9223372036854775807",
	                        "9223372036854775808",
	                        "-9223372036854775808",
	                        "-9223372036854775809",
	                        "18446744073709551615",
	                        "18446744073709551616",
	                        "-18446744073709551615",
	                        "-18446744073709551616",
	                        "99999999999999999999999abc",
	                        "7fffffffffffffff",
	                        "-8000000000000000",
	                        "ffffffffffffffff",
	                        "10000000000000000"};

	for (size_t i = 0; i < sizeof(inputs) / sizeof(*inputs); i++) {
		for (int base = -1; base <= 37; base++) {
			/* libc leaves end alone for an invalid base, ours always sets it */
			const bool valid_base = base == 0 || (base >= 2 && base <= 36);
			char *expected_end = NULL;
			char *end = NULL;
			int expected_errno;
			long expected;
			unsigned long expected_unsigned;

			errno = 0;
			expected = strtol(inputs[i], &expected_end, base);
			expected_errno = errno;
			errno = 0;
			CHECK_INT(ft_strtol(inputs[i], &end, base), expected);
			CHECK_INT(errno, expected_errno);
			CHECK(end == (valid_base ? expected_end : inputs[i]));

			errno = 0;
			expected_unsigned = strtoul(inputs[i], &expected_end, base);
			expected_errno = errno;
			errno = 0;
			CHECK(ft_strtoul(inputs[i], &end, base) == expected_unsigned);
			CHECK_INT(errno, expected_errno);
			CHECK(end == (valid_base ? expected_end : inputs[i]));
		}
	}
	CHECK_INT(ft_strtol("12", NULL, 10), 12);
}

int main(void) {
	RUN(test_atoi);
	RUN(test_atoi_long);
	RUN(test_strtol_strtoul);
	RUN(test_is_valid_decimal);
	RUN(test_itoa);
	return test_report("number");
}
