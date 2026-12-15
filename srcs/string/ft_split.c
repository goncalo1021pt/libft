#include "libft.h"

static size_t word_len(const char *s, char c) {
	size_t len = 0;

	while (s[len] && s[len] != c)
		len++;
	return len;
}

static size_t count_words(const char *s, char c) {
	size_t count = 0;

	while (*s) {
		size_t len = word_len(s, c);

		if (len > 0)
			count++;
		s += len ? len : 1;
	}
	return count;
}

// Frees what ft_split returned
void ft_free_split(char **split) {
	if (!split)
		return;
	for (size_t i = 0; split[i]; i++)
		free(split[i]);
	free(split);
}

// Returns a NULL-terminated array with the words of s, which are separated by one or more c
char **ft_split(char const *s, char c) {
	char **out;
	size_t i = 0;

	if (!s)
		return NULL;
	// zeroed, so the array is always terminated and can be freed half-way through
	out = ft_calloc(count_words(s, c) + 1, sizeof(*out));
	if (!out)
		return NULL;
	while (*s) {
		size_t len = word_len(s, c);

		if (len > 0) {
			out[i] = ft_substr(s, 0, len);
			if (!out[i++]) {
				ft_free_split(out);
				return NULL;
			}
		}
		s += len ? len : 1;
	}
	return out;
}
