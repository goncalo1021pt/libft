#include "libft.h"
#include "test.h"
#include <errno.h>
#include <string.h>

/* a file with the given content, positioned at the start */
static FILE *make_file(const char *content) {
	FILE *file = tmpfile();

	fputs(content, file);
	fflush(file);
	lseek(fileno(file), 0, SEEK_SET);
	return file;
}

#define CHECK_LINE(file, expected)                                                                 \
	do {                                                                                           \
		char *line_ = get_next_line(fileno(file));                                                 \
		CHECK_STR(line_, expected);                                                                \
		free(line_);                                                                               \
	} while (0)

static void test_lines(void) {
	FILE *file = make_file("one\n\nthree\nno newline");

	CHECK_LINE(file, "one\n");
	CHECK_LINE(file, "\n");
	CHECK_LINE(file, "three\n");
	CHECK_LINE(file, "no newline");
	CHECK_LINE(file, NULL);
	CHECK_LINE(file, NULL);
	fclose(file);
	file = make_file("");
	CHECK_LINE(file, NULL);
	fclose(file);
}

/* much longer than the read buffer */
static void test_long_line(void) {
	char *content = malloc(20002);
	FILE *file;

	memset(content, 'a', 20001);
	content[10000] = '\n';
	content[20001] = '\0';
	file = make_file(content);
	content[10001] = '\0';
	CHECK_LINE(file, content);
	content[10001] = 'a';
	CHECK_LINE(file, content + 10001);
	CHECK_LINE(file, NULL);
	fclose(file);
	free(content);
}

static void test_two_files_interleaved(void) {
	FILE *a = make_file("a1\na2\n");
	FILE *b = make_file("b1\nb2\n");

	CHECK_LINE(a, "a1\n");
	CHECK_LINE(b, "b1\n");
	CHECK_LINE(a, "a2\n");
	CHECK_LINE(b, "b2\n");
	CHECK_LINE(a, NULL);
	CHECK_LINE(b, NULL);
	fclose(a);
	fclose(b);
}

static void test_errors(void) {
	FILE *file = make_file("line\n");
	int closed = dup(fileno(file));

	close(closed);
	CHECK(get_next_line(-1) == NULL);
	CHECK(get_next_line(closed) == NULL);
	malloc_fail_after(0);
	CHECK(get_next_line(fileno(file)) == NULL);
	malloc_fail_off();
	/* nothing was lost: the line is still there to be read */
	CHECK_LINE(file, "line\n");
	CHECK_LINE(file, NULL);
	fclose(file);
}

static void test_high_fd(void) {
	FILE *file = make_file("a\nb");
	const int fd = dup2(fileno(file), 500);

	for (const char *const *line = (const char *[]){"a\n", "b", NULL}; *line; line++) {
		char *got = get_next_line(fd);

		CHECK_STR(got, *line);
		free(got);
	}
	CHECK(get_next_line(fd) == NULL);
	close(fd);
	fclose(file);
}

static void test_reader(void) {
	FILE *file = make_file("one\n\nlast");
	t_reader reader = ft_reader_new(fileno(file));
	t_str line = {0};

	CHECK_INT(ft_read_line(&reader, &line), 1);
	CHECK_STR(ft_str_cstr(&line), "one\n");
	malloc_fail_after(0); /* the memory of the first line is reused */
	CHECK_INT(ft_read_line(&reader, &line), 1);
	CHECK_STR(ft_str_cstr(&line), "\n");
	CHECK_INT(ft_read_line(&reader, &line), 1);
	CHECK_STR(ft_str_cstr(&line), "last");
	malloc_fail_off();
	CHECK_INT(ft_read_line(&reader, &line), 0);
	CHECK_STR(ft_str_cstr(&line), "");
	ft_str_free(&line);
	reader = ft_reader_new(-1);
	CHECK_INT(ft_read_line(&reader, &line), -1);
	fclose(file);
}

/* a line that arrives in pieces */
static void test_reader_pipe(void) {
	int ends[2];
	t_reader reader;
	t_str line = {0};
	char big[4096];

	CHECK_INT(pipe(ends), 0);
	reader = ft_reader_new(ends[0]);
	memset(big, 'a', sizeof(big));
	ft_write_all(ends[1], big, sizeof(big));
	ft_write_all(ends[1], "b\nc", 3);
	CHECK_INT(ft_read_line(&reader, &line), 1);
	CHECK_INT(line.len, 4098);
	CHECK_STR(ft_str_cstr(&line) + 4096, "b\n");
	close(ends[1]);
	CHECK_INT(ft_read_line(&reader, &line), 1);
	CHECK_STR(ft_str_cstr(&line), "c");
	CHECK_INT(ft_read_line(&reader, &line), 0);
	close(ends[0]);
	ft_str_free(&line);
}

static void test_read_whole_file(void) {
	char path[] = "/tmp/libft_test_XXXXXX";
	const int fd = mkstemp(path);
	char *content = malloc(10001);
	t_str out = {0};

	memset(content, 'x', 10000);
	content[5000] = '\0';
	content[10000] = '\0';
	ft_write_all(fd, content, 10000);
	CHECK(ft_str_append(&out, "> "));
	CHECK(ft_read_file(path, &out));
	CHECK_INT(out.len, 10002);
	CHECK_MEM(out.data, "> ", 2);
	CHECK_MEM(out.data + 2, content, 10001);
	ft_str_free(&out);
	close(fd);
	unlink(path);
	free(content);
	CHECK(ft_read_file("/dev/null", &out));
	CHECK_STR(ft_str_cstr(&out), "");
	ft_str_free(&out);
}

static void test_read_failures_add_nothing(void) {
	FILE *file = make_file("text");
	t_str out = {0};

	CHECK(ft_str_append(&out, "before"));
	CHECK(!ft_read_file("/does/not/exist", &out));
	CHECK_INT(errno, ENOENT);
	CHECK(!ft_read_file("/tmp", &out));
	CHECK_INT(errno, EISDIR);
	CHECK_STR(ft_str_cstr(&out), "before");
	/* start again without the room that those left */
	ft_str_free(&out);
	CHECK(ft_str_append(&out, "before"));
	/* a leftover EINTR must not be taken for an interrupted read */
	errno = EINTR;
	malloc_fail_after(0);
	CHECK(!ft_read_fd(fileno(file), &out));
	malloc_fail_off();
	CHECK_STR(ft_str_cstr(&out), "before");
	ft_str_free(&out);
	fclose(file);
}

/* the first chunk fits, growing for the second one fails */
static void test_read_fails_half_way(void) {
	char content[9001];
	FILE *file;
	t_str out = {0};

	memset(content, 'x', 9000);
	content[9000] = '\0';
	file = make_file(content);
	CHECK(ft_str_append(&out, "before"));
	malloc_fail_after(1);
	CHECK(!ft_read_fd(fileno(file), &out));
	malloc_fail_off();
	CHECK(lseek(fileno(file), 0, SEEK_CUR) > 0);
	CHECK_STR(ft_str_cstr(&out), "before");
	CHECK_INT(out.len, 6);
	ft_str_free(&out);
	fclose(file);
}

int main(void) {
	RUN(test_lines);
	RUN(test_long_line);
	RUN(test_two_files_interleaved);
	RUN(test_errors);
	RUN(test_high_fd);
	RUN(test_reader);
	RUN(test_reader_pipe);
	RUN(test_read_whole_file);
	RUN(test_read_failures_add_nothing);
	RUN(test_read_fails_half_way);
	return test_report("file");
}
