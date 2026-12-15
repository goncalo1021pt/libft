#include "libft.h"
#include <errno.h>
#include <fcntl.h>

#define CHUNK 4096

/* reads one chunk straight into the string. Returns what read() does */
static ssize_t read_chunk(int fd, t_str *out) {
	ssize_t count;

	if (!ft_str_reserve(out, out->len + CHUNK))
		return -1;
	do
		count = read(fd, out->data + out->len, CHUNK);
	while (count < 0 && errno == EINTR);
	if (count > 0)
		out->len += (size_t)count;
	out->data[out->len] = '\0';
	return count;
}

bool ft_read_fd(int fd, t_str *out) {
	const size_t before = out->len;
	ssize_t count;

	do
		count = read_chunk(fd, out);
	while (count > 0);
	if (count < 0)
		ft_str_remove(out, before, out->len - before);
	return count == 0;
}

bool ft_read_file(const char *path, t_str *out) {
	const int fd = open(path, O_RDONLY | O_CLOEXEC);
	bool ok;
	int error;

	if (fd < 0)
		return false;
	ok = ft_read_fd(fd, out);
	error = errno;
	close(fd);
	errno = error;
	return ok;
}
