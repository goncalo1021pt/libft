#include "libft.h"

/* what was read from each file but not returned yet */
typedef struct s_open {
	t_reader reader;
	struct s_open *next;
} t_open;

static t_open *find_or_add(t_open **list, int fd) {
	t_open *file = *list;

	while (file && file->reader.fd != fd)
		file = file->next;
	if (file)
		return file;
	file = malloc(sizeof(*file));
	if (!file)
		return NULL;
	file->reader = ft_reader_new(fd);
	file->next = *list;
	*list = file;
	return file;
}

static void forget(t_open **list, t_open *file) {
	while (*list != file)
		list = &(*list)->next;
	*list = file->next;
	free(file);
}

// Returns the next line of fd with its newline (the last one may not have it), to be freed
// It returns NULL at the end of the file or on error
char *get_next_line(int fd) {
	static t_open *list;
	t_str line = {0};
	t_open *file = find_or_add(&list, fd);

	if (!file)
		return NULL;
	if (ft_read_line(&file->reader, &line) == 1)
		return ft_str_take(&line);
	forget(&list, file);
	ft_str_free(&line);
	return NULL;
}
