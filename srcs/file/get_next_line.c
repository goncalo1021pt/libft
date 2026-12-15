#include "libft.h"

#ifndef BUFFER_SIZE
#define BUFFER_SIZE 4096
#endif
#define MAX_FD 16

/* what was read from a file descriptor but not returned yet */
typedef struct s_pending {
	char data[BUFFER_SIZE];
	size_t start;
	size_t len;
} t_pending;

/* moves everything up to the first newline from pending to the end of line */
static char *take(char *line, size_t *line_len, t_pending *pending) {
	const char *from = pending->data + pending->start;
	const char *newline = ft_memchr(from, '\n', pending->len);
	size_t count = newline ? (size_t)(newline - from) + 1 : pending->len;
	char *longer = ft_realloc(line, *line_len, *line_len + count + 1);

	if (!longer) {
		free(line);
		return NULL;
	}
	ft_memcpy(longer + *line_len, from, count);
	*line_len += count;
	longer[*line_len] = '\0';
	pending->start += count;
	pending->len -= count;
	return longer;
}

// Returns the next line of fd with its newline (the last one may not have it), to be freed
// It returns NULL at the end of the file or on error. Only file descriptors below 16 work
char *get_next_line(int fd) {
	static t_pending all[MAX_FD];
	t_pending *pending;
	char *line = NULL;
	size_t line_len = 0;

	if (fd < 0 || fd >= MAX_FD)
		return NULL;
	pending = &all[fd];
	while (!line || line[line_len - 1] != '\n') {
		if (pending->len == 0) {
			ssize_t count = read(fd, pending->data, BUFFER_SIZE);

			if (count < 0) {
				free(line);
				return NULL;
			}
			if (count == 0)
				return line;
			pending->start = 0;
			pending->len = (size_t)count;
		}
		line = take(line, &line_len, pending);
		if (!line)
			return NULL;
	}
	return line;
}
