#include "libft.h"

// True for digits with at most one dot: "12", "1.5", ".5", "5."
// Signs, spaces and exponents are not accepted
bool ft_is_valid_decimal(const char *str) {
	bool has_digit = false;
	bool has_dot = false;

	if (!str)
		return false;
	for (; *str; str++) {
		if (ft_isdigit(*str))
			has_digit = true;
		else if (*str == '.' && !has_dot)
			has_dot = true;
		else
			return false;
	}
	return has_digit;
}
