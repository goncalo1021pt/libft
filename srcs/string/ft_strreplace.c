#include "libft.h"

static size_t count_matches(const char *s, const char *to_find, size_t len) {
	size_t count = 0;

	while ((s = ft_strstr(s, to_find))) {
		count++;
		s += len;
	}
	return count;
}

// Returns a new string where every old is replaced by replacement, from left to right
// An empty old matches nothing, so the result is a copy of s
char *ft_strreplace(const char *s, const char *old, const char *replacement) {
	const size_t old_len = ft_strlen(old);
	const size_t new_len = ft_strlen(replacement);
	const char *match;
	size_t count;
	char *out, *end;

	if (old_len == 0)
		return ft_strdup(s);
	count = count_matches(s, old, old_len);
	out = malloc(ft_strlen(s) - count * old_len + count * new_len + 1);
	if (!out)
		return NULL;
	end = out;
	while ((match = ft_strstr(s, old))) {
		const size_t before = (size_t)(match - s);

		ft_memcpy(end, s, before);
		ft_memcpy(end + before, replacement, new_len);
		end += before + new_len;
		s = match + old_len;
	}
	ft_strcpy(end, s);
	return out;
}
