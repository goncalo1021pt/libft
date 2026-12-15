#include "libft.h"
#include <errno.h>

typedef struct s_number {
	unsigned long value;
	bool negative;
	bool overflow;
} t_number;

/* the value of a digit in bases up to 36, or 36 if it isn't one */
static unsigned int digit_value(char c) {
	if (ft_isdigit(c))
		return (unsigned int)(c - '0');
	if (ft_islower(c))
		return (unsigned int)(c - 'a') + 10;
	if (ft_isupper(c))
		return (unsigned int)(c - 'A') + 10;
	return 36;
}

/* skips a "0x" that has a digit after it, and works out the base if it's 0 */
static const char *parse_prefix(const char *s, int *base) {
	if ((*base == 0 || *base == 16) && s[0] == '0' && (s[1] == 'x' || s[1] == 'X') &&
	    digit_value(s[2]) < 16) {
		*base = 16;
		return s + 2;
	}
	if (*base == 0)
		*base = *s == '0' ? 8 : 10;
	return s;
}

/* false if the base is invalid. *end is where the number stops, or str if there is none */
static bool parse(const char *str, char **end, int base, t_number *number) {
	const char *s = str;
	const char *digits;
	unsigned int digit;

	*number = (t_number){0};
	if (end)
		*end = (char *)str;
	if (base < 0 || base == 1 || base > 36) {
		errno = EINVAL;
		return false;
	}
	while (*s == ' ' || (*s >= '\t' && *s <= '\r'))
		s++;
	number->negative = *s == '-';
	if (*s == '+' || *s == '-')
		s++;
	s = parse_prefix(s, &base);
	digits = s;
	for (; (digit = digit_value(*s)) < (unsigned int)base; s++) {
		if (number->value > (ULONG_MAX - digit) / (unsigned int)base)
			number->overflow = true;
		else
			number->value = number->value * (unsigned int)base + digit;
	}
	if (end && s != digits)
		*end = (char *)s;
	return true;
}

// Reads a number in any base from 2 to 36. Base 0 chooses by the prefix: 0x is 16, 0 is 8, else 10
// end, if not NULL, gets the first character after the number, or str if there was no number
// A number that doesn't fit gives LONG_MAX or LONG_MIN and sets errno to ERANGE
// An invalid base gives 0 and sets errno to EINVAL
long ft_strtol(const char *str, char **end, int base) {
	t_number number;
	unsigned long limit;

	if (!parse(str, end, base, &number))
		return 0;
	limit = number.negative ? (unsigned long)LONG_MAX + 1 : (unsigned long)LONG_MAX;
	if (number.overflow || number.value > limit) {
		errno = ERANGE;
		return number.negative ? LONG_MIN : LONG_MAX;
	}
	if (number.negative)
		return number.value == limit ? LONG_MIN : -(long)number.value;
	return (long)number.value;
}

// Like ft_strtol, with ULONG_MAX as the limit. As in libc, "-1" is accepted and gives ULONG_MAX
unsigned long ft_strtoul(const char *str, char **end, int base) {
	t_number number;

	if (!parse(str, end, base, &number))
		return 0;
	if (number.overflow) {
		errno = ERANGE;
		return ULONG_MAX;
	}
	return number.negative ? 0 - number.value : number.value;
}
