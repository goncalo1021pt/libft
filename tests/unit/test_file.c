#include "libft.h"
#include "test.h"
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
	CHECK(get_next_line(100000) == NULL);
	malloc_fail_after(0);
	CHECK(get_next_line(fileno(file)) == NULL);
	malloc_fail_off();
	/* nothing was lost: the line is still there to be read */
	CHECK_LINE(file, "line\n");
	CHECK_LINE(file, NULL);
	fclose(file);
}

int main(void) {
	RUN(test_lines);
	RUN(test_long_line);
	RUN(test_two_files_interleaved);
	RUN(test_errors);
	return test_report("file");
}
