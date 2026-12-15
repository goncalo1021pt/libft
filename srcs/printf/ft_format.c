#include "format.h"
#include <errno.h>

typedef enum e_length {
	LEN_INT,
	LEN_CHAR,
	LEN_SHORT,
	LEN_LONG,
	LEN_LLONG,
	LEN_MAX,
	LEN_SIZE,
	LEN_PTRDIFF,
} t_length;

/* one parsed conversion, like "%-8.3ld" */
typedef struct s_spec {
	bool left;
	bool zero;
	bool plus;
	bool space;
	bool alt;
	size_t width;
	bool has_precision;
	size_t precision;
	t_length length;
	char type;
} t_spec;

/* a va_list can't be passed by pointer portably, unless it's inside a struct */
typedef struct s_args {
	va_list list;
} t_args;

static void flush(t_sink *sink) {
	if (sink->used > 0 && ft_write_all(sink->fd, sink->buf, sink->used) < 0)
		sink->failed = true;
	sink->used = 0;
}

static void fail(t_sink *sink, int error) {
	errno = error;
	sink->failed = true;
}

/* counts `len` more bytes; false if the result wouldn't fit in the int that printf returns */
static bool grow(t_sink *sink, size_t len) {
	if (sink->failed)
		return false;
	if (len > (size_t)INT_MAX - sink->total) {
		fail(sink, EOVERFLOW);
		return false;
	}
	sink->total += len;
	return true;
}

static void store(t_sink *sink, char c) {
	if (sink->fd >= 0 && sink->used == sink->size)
		flush(sink);
	if (sink->used < sink->size)
		sink->buf[sink->used++] = c;
}

static void put(t_sink *sink, const char *s, size_t len) {
	if (!grow(sink, len))
		return;
	for (size_t i = 0; i < len && !sink->failed; i++)
		store(sink, s[i]);
}

static void pad(t_sink *sink, char c, size_t len) {
	if (!grow(sink, len))
		return;
	for (size_t i = 0; i < len && !sink->failed; i++) {
		if (sink->fd < 0 && sink->used == sink->size)
			break;
		store(sink, c);
	}
}

/* reads a width or precision. One that's too big stays above INT_MAX, which grow() rejects */
static size_t parse_number(const char **format) {
	size_t n = 0;

	for (; ft_isdigit(**format); (*format)++) {
		if (n <= INT_MAX)
			n = n * 10 + (size_t)(**format - '0');
	}
	return n;
}

static void parse_flags(const char **format, t_spec *spec) {
	for (;; (*format)++) {
		if (**format == '-')
			spec->left = true;
		else if (**format == '0')
			spec->zero = true;
		else if (**format == '+')
			spec->plus = true;
		else if (**format == ' ')
			spec->space = true;
		else if (**format == '#')
			spec->alt = true;
		else
			return;
	}
}

static void parse_width(const char **format, t_spec *spec, t_args *args) {
	int width;

	if (**format != '*') {
		spec->width = parse_number(format);
		return;
	}
	(*format)++;
	width = va_arg(args->list, int);
	if (width < 0) {
		spec->left = true;
		spec->width = 0U - (unsigned int)width;
	} else {
		spec->width = (size_t)width;
	}
}

static void parse_precision(const char **format, t_spec *spec, t_args *args) {
	int precision;

	if (**format != '.')
		return;
	(*format)++;
	if (**format != '*') {
		spec->has_precision = true;
		spec->precision = parse_number(format);
		return;
	}
	(*format)++;
	precision = va_arg(args->list, int);
	/* a negative precision counts as not having one */
	if (precision >= 0) {
		spec->has_precision = true;
		spec->precision = (size_t)precision;
	}
}

static void parse_length(const char **format, t_spec *spec) {
	const char c = **format;

	if (c == 'h')
		spec->length = LEN_SHORT;
	else if (c == 'l')
		spec->length = LEN_LONG;
	else if (c == 'j')
		spec->length = LEN_MAX;
	else if (c == 'z')
		spec->length = LEN_SIZE;
	else if (c == 't')
		spec->length = LEN_PTRDIFF;
	else
		return;
	(*format)++;
	if ((c == 'h' || c == 'l') && **format == c) {
		spec->length = c == 'h' ? LEN_CHAR : LEN_LLONG;
		(*format)++;
	}
}

static intmax_t get_signed(t_length length, t_args *args) {
	switch (length) {
		case LEN_CHAR:
			return (signed char)va_arg(args->list, int);
		case LEN_SHORT:
			return (short)va_arg(args->list, int);
		case LEN_LONG:
			return va_arg(args->list, long);
		case LEN_LLONG:
			return va_arg(args->list, long long);
		case LEN_MAX:
			return va_arg(args->list, intmax_t);
		case LEN_SIZE:
			return va_arg(args->list, ssize_t);
		case LEN_PTRDIFF:
			return va_arg(args->list, ptrdiff_t);
		default:
			return va_arg(args->list, int);
	}
}

static uintmax_t get_unsigned(t_length length, t_args *args) {
	switch (length) {
		case LEN_CHAR:
			return (unsigned char)va_arg(args->list, int);
		case LEN_SHORT:
			return (unsigned short)va_arg(args->list, int);
		case LEN_LONG:
			return va_arg(args->list, unsigned long);
		case LEN_LLONG:
			return va_arg(args->list, unsigned long long);
		case LEN_MAX:
			return va_arg(args->list, uintmax_t);
		case LEN_SIZE:
			return va_arg(args->list, size_t);
		case LEN_PTRDIFF:
			return (uintmax_t)va_arg(args->list, ptrdiff_t);
		default:
			return va_arg(args->list, unsigned int);
	}
}

/* text padded with spaces to the width */
static void put_text(t_sink *sink, const t_spec *spec, const char *s, size_t len) {
	const size_t padding = spec->width > len ? spec->width - len : 0;

	if (!spec->left)
		pad(sink, ' ', padding);
	put(sink, s, len);
	if (spec->left)
		pad(sink, ' ', padding);
}

static void put_string(t_sink *sink, const t_spec *spec, const char *s) {
	size_t len = 0;

	if (!s)
		s = spec->has_precision && spec->precision < 6 ? "" : "(null)";
	/* with a precision the string may not be terminated, so never look past it */
	while ((!spec->has_precision || len < spec->precision) && s[len])
		len++;
	put_text(sink, spec, s, len);
}

static unsigned int base_of(char type) {
	if (type == 'o')
		return 8;
	if (type == 'x' || type == 'X' || type == 'p')
		return 16;
	return 10;
}

/* [spaces][prefix][zeros][digits][spaces], where prefix is a sign or 0x */
static void put_number(t_sink *sink, const t_spec *spec, uintmax_t n, const char *prefix) {
	const char *digits = spec->type == 'X' ? "0123456789ABCDEF" : "0123456789abcdef";
	const unsigned int base = base_of(spec->type);
	const size_t prefix_len = ft_strlen(prefix);
	char buf[sizeof(uintmax_t) * 3];
	char *start = buf + sizeof(buf);
	size_t len, zeros = 0, padding = 0;

	for (; n > 0; n /= base)
		*--start = digits[n % base];
	len = (size_t)(buf + sizeof(buf) - start);
	/* at least `precision` digits, or one by default */
	if (len < (spec->has_precision ? spec->precision : 1))
		zeros = (spec->has_precision ? spec->precision : 1) - len;
	if (spec->type == 'o' && spec->alt && zeros == 0)
		zeros = 1;
	if (spec->width > prefix_len + zeros + len)
		padding = spec->width - prefix_len - zeros - len;
	if (spec->zero && !spec->left && !spec->has_precision) {
		zeros += padding;
		padding = 0;
	}
	if (!spec->left)
		pad(sink, ' ', padding);
	put(sink, prefix, prefix_len);
	pad(sink, '0', zeros);
	put(sink, start, len);
	if (spec->left)
		pad(sink, ' ', padding);
}

static void put_signed(t_sink *sink, const t_spec *spec, intmax_t n) {
	const char *sign = n < 0 ? "-" : spec->plus ? "+" : spec->space ? " " : "";

	/* negated as unsigned, because -INTMAX_MIN doesn't fit in an intmax_t */
	put_number(sink, spec, n < 0 ? 0 - (uintmax_t)n : (uintmax_t)n, sign);
}

static void put_hex(t_sink *sink, const t_spec *spec, uintmax_t n) {
	const char *prefix = spec->type == 'X' ? "0X" : "0x";

	put_number(sink, spec, n, spec->alt && n != 0 ? prefix : "");
}

static void put_pointer(t_sink *sink, const t_spec *spec, const void *p) {
	if (p)
		put_number(sink, spec, (uintptr_t)p, "0x");
	else
		put_text(sink, spec, "(nil)", 5);
}

static void convert(t_sink *sink, const t_spec *spec, t_args *args) {
	char c;

	switch (spec->type) {
		case 'd':
		case 'i':
			put_signed(sink, spec, get_signed(spec->length, args));
			break;
		case 'u':
		case 'o':
			put_number(sink, spec, get_unsigned(spec->length, args), "");
			break;
		case 'x':
		case 'X':
			put_hex(sink, spec, get_unsigned(spec->length, args));
			break;
		case 'p':
			put_pointer(sink, spec, va_arg(args->list, void *));
			break;
		case 'c':
			c = (char)va_arg(args->list, int);
			put_text(sink, spec, &c, 1);
			break;
		case 's':
			put_string(sink, spec, va_arg(args->list, const char *));
			break;
		case '%':
			put(sink, "%", 1);
			break;
		default:
			/* its argument has an unknown size, so the ones after it can't be read either */
			fail(sink, EINVAL);
	}
}

int ft_format(t_sink *sink, const char *format, va_list args) {
	t_args copy;

	if (!format) {
		errno = EINVAL;
		return -1;
	}
	va_copy(copy.list, args);
	while (*format && !sink->failed) {
		size_t literal = 0;
		t_spec spec = {0};

		while (format[literal] && format[literal] != '%')
			literal++;
		put(sink, format, literal);
		format += literal;
		if (*format != '%')
			continue;
		format++;
		parse_flags(&format, &spec);
		parse_width(&format, &spec, &copy);
		parse_precision(&format, &spec, &copy);
		parse_length(&format, &spec);
		spec.type = *format;
		convert(sink, &spec, &copy);
		if (*format)
			format++;
	}
	va_end(copy.list);
	/* what came before an error is still printed, like in libc */
	if (sink->fd >= 0)
		flush(sink);
	return sink->failed ? -1 : (int)sink->total;
}
