#include "libft.h"
#include <errno.h>

t_reader ft_reader_new(int fd) {
	t_reader reader;

	reader.fd = fd;
	reader.start = 0;
	reader.len = 0;
	return reader;
}

/* reads more into an empty buffer. Returns what read() does */
static ssize_t fill(t_reader *reader) {
	ssize_t count;

	do
		count = read(reader->fd, reader->buf, sizeof(reader->buf));
	while (count < 0 && errno == EINTR);
	reader->start = 0;
	reader->len = count > 0 ? (size_t)count : 0;
	return count;
}

int ft_read_line(t_reader *reader, t_str *line) {
	const char *newline = NULL;

	ft_str_clear(line);
	while (!newline) {
		const char *from;
		size_t count;

		if (reader->len == 0) {
			ssize_t result = fill(reader);

			if (result < 0)
				return -1;
			if (result == 0)
				return line->len > 0;
		}
		from = reader->buf + reader->start;
		newline = ft_memchr(from, '\n', reader->len);
		count = newline ? (size_t)(newline - from) + 1 : reader->len;
		if (!ft_str_append_n(line, from, count))
			return -1;
		reader->start += count;
		reader->len -= count;
	}
	return 1;
}
