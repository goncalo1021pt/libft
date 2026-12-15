#include "libft.h"
#include "test.h"
#include <string.h>

#define LAST_CODE 0x10ffff

static bool is_surrogate(uint32_t code) {
	return code >= 0xd800 && code <= 0xdfff;
}

/* every character there is, also checking that it's incomplete until its last byte */
static void test_round_trip(void) {
	int wrong = 0;

	for (uint32_t code = 0; code <= LAST_CODE; code++) {
		char bytes[4];
		uint32_t decoded = 0;
		const int size = ft_utf8_encode(code, bytes);

		if (is_surrogate(code)) {
			wrong += size != 0;
			continue;
		}
		wrong += size < 1 || ft_utf8_decode(bytes, sizeof(bytes), &decoded) != size;
		wrong += decoded != code;
		for (int len = 0; len < size; len++)
			wrong += ft_utf8_decode(bytes, (size_t)len, &decoded) != FT_UTF8_INCOMPLETE;
	}
	CHECK_INT(wrong, 0);
	CHECK_INT(ft_utf8_encode(LAST_CODE + 1, (char[4]){0}), 0);
}

/* Whatever it accepts has to be exactly what encoding the result gives, and it can only ask for
 * more bytes after the beginning of something valid */
static void test_rejects_everything_else(void) {
	static bool is_prefix[0x10000];
	const unsigned char ends[] = {0x00, 0x41, 0x7f, 0x80, 0x9f, 0xbf, 0xc0, 0xff};
	int wrong = 0;

	for (uint32_t code = 0x800; code <= LAST_CODE; code++) {
		unsigned char bytes[4];

		if (ft_utf8_encode(code, (char *)bytes) > 2)
			is_prefix[bytes[0] << 8 | bytes[1]] = true;
	}
	for (int start = 0; start < 0x10000; start++) {
		char bytes[4] = {(char)(start >> 8), (char)start};
		char again[4];
		uint32_t code;
		const int size = ft_utf8_decode(bytes, 2, &code);

		wrong += (size == FT_UTF8_INCOMPLETE) != is_prefix[start];
		for (size_t i = 0; i < 64; i++) {
			int full;

			bytes[2] = (char)ends[i / 8];
			bytes[3] = (char)ends[i % 8];
			full = ft_utf8_decode(bytes, 4, &code);
			wrong += full == FT_UTF8_INCOMPLETE;
			if (full > 0)
				wrong +=
				    ft_utf8_encode(code, again) != full || memcmp(bytes, again, (size_t)full) != 0;
		}
	}
	for (int first = 0x80; first <= 0xff; first++) {
		const char byte = (char)first;
		const bool can_start = first >= 0xc2 && first <= 0xf4;
		uint32_t code;

		wrong +=
		    ft_utf8_decode(&byte, 1, &code) != (can_start ? FT_UTF8_INCOMPLETE : FT_UTF8_INVALID);
	}
	CHECK_INT(wrong, 0);
}

static void test_width(void) {
	CHECK_INT(ft_utf8_width('a'), 1);
	CHECK_INT(ft_utf8_width('\n'), -1);
	CHECK_INT(ft_utf8_width(0x7f), -1);
	CHECK_INT(ft_utf8_width(0x9f), -1);
	CHECK_INT(ft_utf8_width(0xe3), 1);    /* a with tilde */
	CHECK_INT(ft_utf8_width(0x301), 0);   /* accent on its own */
	CHECK_INT(ft_utf8_width(0x200d), 0);  /* joiner used in emoji */
	CHECK_INT(ft_utf8_width(0x4e2d), 2);  /* Chinese */
	CHECK_INT(ft_utf8_width(0xac00), 2);  /* Korean */
	CHECK_INT(ft_utf8_width(0x1f600), 2); /* emoji */
	CHECK_INT(ft_utf8_width(0x20ac), 1);  /* euro sign */
	CHECK_INT(ft_utf8_strwidth("ol\xc3\xa1", 4), 3);
	CHECK_INT(ft_utf8_strwidth("a\xcc\x81", 3), 1);
	CHECK_INT(ft_utf8_strwidth("\xe4\xb8\xad!", 4), 3);
	CHECK_INT(ft_utf8_strwidth("a\tb\xff", 4), 3);
	CHECK_INT(ft_utf8_strwidth("", 0), 0);
}

/* walks the string both ways, stopping exactly at `stops` */
static void check_stops(const char *s, const size_t *stops, size_t count) {
	const size_t len = strlen(s);

	for (size_t i = 0; i + 1 < count; i++) {
		CHECK_INT(ft_utf8_next(s, len, stops[i]), stops[i + 1]);
		for (size_t at = stops[i] + 1; at <= stops[i + 1]; at++)
			CHECK_INT(ft_utf8_prev(s, len, at), stops[i]);
	}
	CHECK_INT(ft_utf8_next(s, len, len), len);
	CHECK_INT(ft_utf8_prev(s, len, 0), 0);
}

#define CHECK_STOPS(s, ...)                                                                        \
	check_stops((s), (const size_t[]){__VA_ARGS__},                                                \
	            sizeof((const size_t[]){__VA_ARGS__}) / sizeof(size_t))

static void test_next_prev(void) {
	CHECK_STOPS("", 0);
	CHECK_STOPS("abc", 0, 1, 2, 3);
	/* 2, 3 and 4 bytes */
	CHECK_STOPS("a\xc3\xa9\xe4\xb8\xad\xf0\x9f\x98\x80z", 0, 1, 3, 6, 10, 11);
	/* e + accent, then a letter with two accents */
	CHECK_STOPS("e\xcc\x81o\xcc\x82\xcc\x81x", 0, 3, 8, 9);
	/* an accent with nothing before it */
	CHECK_STOPS("\xcc\x81x", 0, 2, 3);
	/* invalid bytes go one by one */
	CHECK_STOPS("\xff\x80z\xc3", 0, 1, 2, 3, 4);
}

/* random bytes: always moves forward, never past the end, and prev undoes next */
static void test_random_bytes(void) {
	bool ok = true;

	srand(42);
	for (int round = 0; round < 2000; round++) {
		const size_t len = (size_t)rand() % 20;
		char *s = malloc(len + 1);
		size_t at = 0;

		for (size_t i = 0; i < len; i++)
			s[i] = (char)(rand() % 3 ? 0x80 + rand() % 0x80 : rand());
		while (ok && at < len) {
			const size_t next = ft_utf8_next(s, len, at);

			ok = next > at && next <= len && ft_utf8_prev(s, len, next) == at;
			at = next;
		}
		free(s);
	}
	CHECK(ok);
}

int main(void) {
	RUN(test_round_trip);
	RUN(test_rejects_everything_else);
	RUN(test_width);
	RUN(test_next_prev);
	RUN(test_random_bytes);
	return test_report("utf8");
}
