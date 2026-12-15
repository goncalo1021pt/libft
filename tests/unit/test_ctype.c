#include "libft.h"
#include "test.h"
#include <ctype.h>

/* libc only promises zero or non-zero, so compare truth values. EOF is a valid argument too. */
static void test_classes_match_libc(void) {
	for (int c = -1; c < 256; c++) {
		CHECK_INT(!!ft_isalpha(c), !!isalpha(c));
		CHECK_INT(!!ft_isdigit(c), !!isdigit(c));
		CHECK_INT(!!ft_isalnum(c), !!isalnum(c));
		CHECK_INT(!!ft_isprint(c), !!isprint(c));
		CHECK_INT(!!ft_isupper(c), !!isupper(c));
		CHECK_INT(!!ft_islower(c), !!islower(c));
		CHECK_INT(!!ft_isascii(c), c >= 0 && c <= 127);
	}
}

static void test_case_conversion_matches_libc(void) {
	for (int c = -1; c < 256; c++) {
		CHECK_INT(ft_tolower(c), tolower(c));
		CHECK_INT(ft_toupper(c), toupper(c));
	}
}

int main(void) {
	RUN(test_classes_match_libc);
	RUN(test_case_conversion_matches_libc);
	return test_report("ctype");
}
