#include "libft.h"

// Numbers that don't fit in a long stop at LONG_MAX or LONG_MIN
long ft_atoi_long(const char *nptr) {
	bool negative;
	long result = 0;

	while (*nptr == ' ' || (*nptr >= '\t' && *nptr <= '\r'))
		nptr++;
	negative = *nptr == '-';
	if (*nptr == '+' || *nptr == '-')
		nptr++;
	// counts down from 0, because LONG_MIN has no positive counterpart
	for (; ft_isdigit(*nptr); nptr++) {
		int digit = *nptr - '0';

		if (result < (LONG_MIN + digit) / 10)
			return negative ? LONG_MIN : LONG_MAX;
		result = result * 10 - digit;
	}
	if (negative)
		return result;
	return result == LONG_MIN ? LONG_MAX : -result;
}
