#include "libft.h"

int ft_utf8_decode(const char *s, size_t len, uint32_t *code) {
	const unsigned char *bytes = (const unsigned char *)s;
	uint32_t value, smallest;
	int size;

	if (len == 0)
		return FT_UTF8_INCOMPLETE;
	if (bytes[0] < 0x80) {
		*code = bytes[0];
		return 1;
	}
	if (bytes[0] >= 0xc2 && bytes[0] <= 0xdf) {
		size = 2;
		value = bytes[0] & 0x1f;
		smallest = 0x80;
	} else if ((bytes[0] & 0xf0) == 0xe0) {
		size = 3;
		value = bytes[0] & 0x0f;
		smallest = 0x800;
	} else if (bytes[0] >= 0xf0 && bytes[0] <= 0xf4) {
		size = 4;
		value = bytes[0] & 0x07;
		smallest = 0x10000;
	} else {
		return FT_UTF8_INVALID;
	}
	for (int i = 1; i < size; i++) {
		uint32_t highest;

		if ((size_t)i == len)
			return FT_UTF8_INCOMPLETE;
		if ((bytes[i] & 0xc0) != 0x80)
			return FT_UTF8_INVALID;
		value = value << 6 | (bytes[i] & 0x3f);
		/* the second byte is enough to know that a sequence can't become valid: written with
		 * more bytes than needed, half of a UTF-16 pair, or past the end of Unicode */
		highest = value << 6 * (size - 1 - i) | ((1U << 6 * (size - 1 - i)) - 1);
		if (highest < smallest || (highest >= 0xd800 && highest <= 0xdfff) ||
		    value << 6 * (size - 1 - i) > 0x10ffff)
			return FT_UTF8_INVALID;
	}
	*code = value;
	return size;
}

int ft_utf8_encode(uint32_t code, char out[4]) {
	if (code < 0x80) {
		out[0] = (char)code;
		return 1;
	}
	if (code < 0x800) {
		out[0] = (char)(0xc0 | code >> 6);
		out[1] = (char)(0x80 | (code & 0x3f));
		return 2;
	}
	if ((code >= 0xd800 && code <= 0xdfff) || code > 0x10ffff)
		return 0;
	if (code < 0x10000) {
		out[0] = (char)(0xe0 | code >> 12);
		out[1] = (char)(0x80 | (code >> 6 & 0x3f));
		out[2] = (char)(0x80 | (code & 0x3f));
		return 3;
	}
	out[0] = (char)(0xf0 | code >> 18);
	out[1] = (char)(0x80 | (code >> 12 & 0x3f));
	out[2] = (char)(0x80 | (code >> 6 & 0x3f));
	out[3] = (char)(0x80 | (code & 0x3f));
	return 4;
}

/* decodes the character at s[at]. A byte that isn't valid counts as a character of its own */
static size_t decode_at(const char *s, size_t len, size_t at, uint32_t *code) {
	int size = ft_utf8_decode(s + at, len - at, code);

	if (size > 0)
		return (size_t)size;
	*code = 0xfffd;
	return 1;
}

size_t ft_utf8_next(const char *s, size_t len, size_t at) {
	uint32_t code;

	if (at >= len)
		return len;
	at += decode_at(s, len, at, &code);
	while (at < len) {
		size_t size = decode_at(s, len, at, &code);

		if (ft_utf8_width(code) != 0)
			break;
		at += size;
	}
	return at;
}

size_t ft_utf8_prev(const char *s, size_t len, size_t at) {
	size_t start = 0;

	if (at > len)
		at = len;
	/* from the beginning, because what a byte means depends on the ones before it */
	while (start < at) {
		size_t next = ft_utf8_next(s, len, start);

		if (next >= at)
			break;
		start = next;
	}
	return start;
}

size_t ft_utf8_strwidth(const char *s, size_t len) {
	size_t width = 0;
	uint32_t code;

	for (size_t at = 0; at < len;) {
		int columns;

		at += decode_at(s, len, at, &code);
		columns = ft_utf8_width(code);
		if (columns > 0)
			width += (size_t)columns;
	}
	return width;
}
