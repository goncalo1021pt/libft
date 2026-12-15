#include "containers.h"

const char *ft_str_cstr(const t_str *str) {
	return str->data ? str->data : "";
}

bool ft_str_reserve(t_str *str, size_t len) {
	void *data = str->data;

	if (len == SIZE_MAX || !ft_grow(&data, &str->cap, str->len, len + 1, 1))
		return false;
	str->data = data;
	str->data[str->len] = '\0';
	return true;
}

bool ft_str_insert(t_str *str, size_t at, const char *bytes, size_t n) {
	char *copy = NULL;

	if (at > str->len || n > SIZE_MAX - str->len)
		return false;
	if (n == 0)
		return true;
	/* inserting part of the string into itself: it's about to move, so work from a copy */
	if (ft_is_inside(bytes, str->data, str->cap)) {
		copy = malloc(n);
		if (!copy)
			return false;
		bytes = ft_memcpy(copy, bytes, n);
	}
	if (!ft_str_reserve(str, str->len + n)) {
		free(copy);
		return false;
	}
	ft_memmove(str->data + at + n, str->data + at, str->len - at + 1);
	ft_memcpy(str->data + at, bytes, n);
	str->len += n;
	free(copy);
	return true;
}

bool ft_str_append(t_str *str, const char *text) {
	return ft_str_insert(str, str->len, text, ft_strlen(text));
}

bool ft_str_append_n(t_str *str, const char *bytes, size_t n) {
	return ft_str_insert(str, str->len, bytes, n);
}

bool ft_str_append_char(t_str *str, char c) {
	return ft_str_insert(str, str->len, &c, 1);
}

bool ft_str_vappendf(t_str *str, const char *format, va_list args) {
	char *text;
	int len = ft_vasprintf(&text, format, args);
	bool ok;

	if (len < 0)
		return false;
	ok = ft_str_append_n(str, text, (size_t)len);
	free(text);
	return ok;
}

bool ft_str_appendf(t_str *str, const char *format, ...) {
	va_list args;
	bool ok;

	va_start(args, format);
	ok = ft_str_vappendf(str, format, args);
	va_end(args);
	return ok;
}

void ft_str_remove(t_str *str, size_t at, size_t n) {
	if (at >= str->len)
		return;
	if (n > str->len - at)
		n = str->len - at;
	ft_memmove(str->data + at, str->data + at + n, str->len - at - n + 1);
	str->len -= n;
}

void ft_str_clear(t_str *str) {
	ft_str_remove(str, 0, str->len);
}

char *ft_str_take(t_str *str) {
	char *data;

	/* an empty string may not have any memory yet */
	if (!ft_str_reserve(str, str->len))
		return NULL;
	data = str->data;
	*str = (t_str){0};
	return data;
}

void ft_str_free(t_str *str) {
	free(str->data);
	*str = (t_str){0};
}
