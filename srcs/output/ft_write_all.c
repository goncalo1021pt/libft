#include "libft.h"
#include <errno.h>

// write() may stop early or be interrupted by a signal: this keeps going until everything is out
// It returns len, or -1 if a write failed
ssize_t ft_write_all(int fd, const void *buf, size_t len) {
	const char *bytes = buf;
	size_t done = 0;

	while (done < len) {
		ssize_t written = write(fd, bytes + done, len - done);

		if (written < 0 && errno == EINTR)
			continue;
		if (written <= 0)
			return -1;
		done += (size_t)written;
	}
	return (ssize_t)len;
}
