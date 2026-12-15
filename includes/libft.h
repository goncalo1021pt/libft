#ifndef LIBFT_H
#define LIBFT_H

#include <limits.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

/* ctype */
int ft_isalnum(int c);
int ft_isalpha(int c);
int ft_isascii(int c);
int ft_isdigit(int c);
int ft_islower(int c);
int ft_isprint(int c);
int ft_isupper(int c);
int ft_tolower(int c);
int ft_toupper(int c);

/* memory */
void ft_bzero(void *str, size_t n);
void *ft_calloc(size_t nmemb, size_t size);
void *ft_memccpy(void *dest, const void *src, int c, size_t n);
void *ft_memchr(const void *str, int c, size_t n);
int ft_memcmp(const void *s1, const void *s2, size_t n);
void *ft_memcpy(void *dest, const void *src, size_t n);
void *ft_memmove(void *dest, const void *src, size_t n);
void *ft_memset(void *str, int c, size_t n);
void *ft_realloc(void *ptr, size_t old_size, size_t new_size);

/* string */
void ft_free_split(char **split);
char **ft_split(char const *s, char c);
bool ft_str_ends_with(const char *s, const char *suffix);
bool ft_str_starts_with(const char *s, const char *prefix);
int ft_strcasecmp(const char *s1, const char *s2);
char *ft_strchr(const char *s, int c);
int ft_strcmp(const char *s1, const char *s2);
char *ft_strcpy(char *dest, const char *src);
size_t ft_strcspn(const char *s, const char *reject);
char *ft_strdup(const char *s);
void ft_striteri(char *s, void (*f)(unsigned int, char *));
char *ft_strjoin(char const *s1, char const *s2);
char *ft_strjoin_all(char *const *strs, const char *separator);
size_t ft_strlcat(char *dest, const char *src, size_t size);
size_t ft_strlcpy(char *dest, const char *src, size_t size);
size_t ft_strlen(const char *str);
char *ft_strmapi(char const *s, char (*f)(unsigned int, char));
int ft_strncasecmp(const char *s1, const char *s2, size_t n);
char *ft_strncat(char *dest, const char *src, size_t n);
int ft_strncmp(const char *s1, const char *s2, size_t n);
char *ft_strncpy(char *dest, const char *src, size_t n);
char *ft_strndup(const char *s, size_t n);
size_t ft_strnlen(const char *s, size_t max);
char *ft_strnstr(const char *str, const char *to_find, size_t len);
char *ft_strpbrk(const char *s, const char *accept);
char *ft_strrchr(const char *s, int c);
char *ft_strreplace(const char *s, const char *old, const char *replacement);
size_t ft_strspn(const char *s, const char *accept);
char *ft_strstr(const char *s, const char *to_find);
char *ft_strtok_r(char *str, const char *delim, char **save);
char *ft_strtrim(char const *s1, char const *set);
char *ft_substr(char const *s, unsigned int start, size_t len);

/* number */
int ft_atoi(const char *nptr);
long ft_atoi_long(const char *nptr);
bool ft_is_valid_decimal(const char *str);
char *ft_itoa(int n);
long ft_strtol(const char *str, char **end, int base);
unsigned long ft_strtoul(const char *str, char **end, int base);

/* output: these return the number of bytes written, or -1 if a write failed */
int ft_putchar_fd(char c, int fd);
int ft_putendl_fd(const char *s, int fd);
int ft_putlnbr_fd(long n, int fd);
int ft_putnbr_fd(int n, int fd);
int ft_putstr_fd(const char *s, int fd);
ssize_t ft_write_all(int fd, const void *buf, size_t len);

/* printf: no floats. The attribute makes the compiler check the arguments against the format */
#define FT_PRINTF_LIKE(format_index, args_index)                                                   \
	__attribute__((__format__(__printf__, format_index, args_index)))

int ft_asprintf(char **str, const char *format, ...) FT_PRINTF_LIKE(2, 3);
int ft_dprintf(int fd, const char *format, ...) FT_PRINTF_LIKE(2, 3);
int ft_fprintf(int fd, const char *format, ...) FT_PRINTF_LIKE(2, 3);
int ft_printf(const char *format, ...) FT_PRINTF_LIKE(1, 2);
int ft_snprintf(char *str, size_t size, const char *format, ...) FT_PRINTF_LIKE(3, 4);
int ft_sprintf(char *str, const char *format, ...) FT_PRINTF_LIKE(2, 3);
int ft_vasprintf(char **str, const char *format, va_list args) FT_PRINTF_LIKE(2, 0);
int ft_vdprintf(int fd, const char *format, va_list args) FT_PRINTF_LIKE(2, 0);
int ft_vprintf(const char *format, va_list args) FT_PRINTF_LIKE(1, 0);
int ft_vsnprintf(char *str, size_t size, const char *format, va_list args) FT_PRINTF_LIKE(3, 0);
int ft_vsprintf(char *str, const char *format, va_list args) FT_PRINTF_LIKE(2, 0);

/* file: see also t_reader, below */
/* Only for files read to the end: otherwise what was left is leaked, and returned as part of the
 * next file that gets the same fd */
char *get_next_line(int fd);

/* utf8
 *
 * Positions and lengths are in bytes, widths in terminal columns. Bytes that aren't valid UTF-8
 * count as characters one column wide. */
#define FT_UTF8_INVALID    (-1)
#define FT_UTF8_INCOMPLETE (-2)

/* Reads the first character of `s`. Returns its size in bytes, from 1 to 4, FT_UTF8_INVALID, or
 * FT_UTF8_INCOMPLETE if it's fine so far but needs more bytes */
int ft_utf8_decode(const char *s, size_t len, uint32_t *code);
/* Returns the size in bytes, or 0 if `code` isn't a valid character. Adds no terminator */
int ft_utf8_encode(uint32_t code, char out[4]);
/* 0 for accents and others that join the character before, 2 for wide ones like Chinese and most
 * emoji, -1 for control characters and 1 for the rest */
int ft_utf8_width(uint32_t code);
/* Where the next or previous character starts, to move a cursor. An accent written as a separate
 * character goes together with its letter */
size_t ft_utf8_next(const char *s, size_t len, size_t at);
size_t ft_utf8_prev(const char *s, size_t len, size_t at);
/* control characters count as 0 */
size_t ft_utf8_strwidth(const char *s, size_t len);

/* list */
typedef struct s_list {
	void *content;
	struct s_list *next;
} t_list;

void ft_lstadd_back(t_list **lst, t_list *new);
void ft_lstadd_front(t_list **lst, t_list *new);
void ft_lstclear(t_list **lst, void (*del)(void *));
void ft_lstdelone(t_list *lst, void (*del)(void *));
void ft_lstiter(t_list *lst, void (*f)(void *));
t_list *ft_lstlast(t_list *lst);
t_list *ft_lstmap(t_list *lst, void *(*f)(void *), void (*del)(void *));
t_list *ft_lstnew(void *content);
int ft_lstsize(t_list *lst);

/* str: text that grows
 *
 *     t_str s = {0};
 *     if (!ft_str_append(&s, "hello") || !ft_str_appendf(&s, " %d", 42))
 *         ...
 *     ft_str_free(&s);
 *
 * The functions that return bool return false, and leave the string as it was, if there isn't
 * enough memory. `data` is always terminated, but NULL while nothing was added: use ft_str_cstr
 * to read it. It may move whenever the string grows, so don't keep pointers to it. */
typedef struct s_str {
	char *data;
	size_t len;
	size_t cap;
} t_str;

bool ft_str_append(t_str *str, const char *text);
bool ft_str_append_char(t_str *str, char c);
bool ft_str_append_n(t_str *str, const char *bytes, size_t n);
bool ft_str_appendf(t_str *str, const char *format, ...) FT_PRINTF_LIKE(2, 3);
bool ft_str_vappendf(t_str *str, const char *format, va_list args) FT_PRINTF_LIKE(2, 0);
/* also false if `at` is past the end */
bool ft_str_insert(t_str *str, size_t at, const char *bytes, size_t n);
/* removes up to `n` bytes, stopping at the end */
void ft_str_remove(t_str *str, size_t at, size_t n);
/* makes room for `len` bytes in total, so that adding them can't fail */
bool ft_str_reserve(t_str *str, size_t len);
const char *ft_str_cstr(const t_str *str);
/* hands the text over to the caller, who frees it, and leaves the string empty */
char *ft_str_take(t_str *str);
/* empties the string but keeps its memory, to fill it again */
void ft_str_clear(t_str *str);
void ft_str_free(t_str *str);

/* reading files into a t_str
 *
 *     t_reader reader = ft_reader_new(fd);
 *     t_str line = {0};
 *     while (ft_read_line(&reader, &line) == 1)
 *         ...
 *     ft_str_free(&line);
 *
 * A reader holds what it read but didn't return yet, so use only one per file. It needs no
 * freeing and doesn't close `fd`. */
typedef struct s_reader {
	int fd;
	size_t start;
	size_t len;
	char buf[4096];
} t_reader;

t_reader ft_reader_new(int fd);
/* Replaces `line` with the next one, newline included if it has it. Returns 1, 0 at the end of
 * the file or -1 on error */
int ft_read_line(t_reader *reader, t_str *line);
/* These add everything to the end of `out`. If they fail they return false and add nothing */
bool ft_read_fd(int fd, t_str *out);
bool ft_read_file(const char *path, t_str *out);

/* vec: an array of any type that grows
 *
 *     t_vec v = ft_vec_new(sizeof(int));
 *     int n = 42;
 *     if (!ft_vec_push(&v, &n))
 *         ...
 *     printf("%d\n", *(int *)ft_vec_get(&v, 0));
 *     ft_vec_free(&v);
 *
 * Items are copied in and out. If they own memory, free it before removing them. The functions
 * that return bool return false, and change nothing, if there isn't enough memory or `at` is out
 * of range. Pointers from ft_vec_get are only valid until the vector changes. */
typedef struct s_vec {
	void *data;
	size_t len;
	size_t cap;
	size_t item_size;
} t_vec;

t_vec ft_vec_new(size_t item_size);
bool ft_vec_push(t_vec *vec, const void *item);
bool ft_vec_insert(t_vec *vec, size_t at, const void *item);
/* these copy the item to `removed`, unless it's NULL */
bool ft_vec_pop(t_vec *vec, void *removed);
bool ft_vec_remove(t_vec *vec, size_t at, void *removed);
/* NULL if `at` is out of range */
void *ft_vec_get(const t_vec *vec, size_t at);
bool ft_vec_reserve(t_vec *vec, size_t len);
/* `compare` works as in qsort. Equal items may end up in any order */
void ft_vec_sort(t_vec *vec, int (*compare)(const void *, const void *));
void ft_vec_clear(t_vec *vec);
void ft_vec_free(t_vec *vec);

/* map: finds values by a string key
 *
 *     t_map m = ft_map_new(free);
 *     if (!ft_map_set(&m, "HOME", ft_strdup("/root")))
 *         ...
 *     printf("%s\n", (char *)ft_map_get(&m, "HOME"));
 *     ft_map_free(&m);
 *
 * Keys are copied, values aren't. If `free_value` isn't NULL the map owns the values: it frees
 * them when they're replaced or removed, and with the map. */
typedef struct s_map_entry {
	char *key;
	void *value;
	uint64_t hash;
} t_map_entry;

typedef struct s_map {
	t_map_entry *entries;
	size_t len;
	size_t cap;
	void (*free_value)(void *);
} t_map;

t_map ft_map_new(void (*free_value)(void *));
/* adds the key or replaces its value. False if there isn't enough memory: then nothing changes
 * and `value` still belongs to the caller */
bool ft_map_set(t_map *map, const char *key, void *value);
/* NULL if the key isn't there. Use ft_map_has if NULL is also one of your values */
void *ft_map_get(const t_map *map, const char *key);
bool ft_map_has(const t_map *map, const char *key);
/* false if the key wasn't there */
bool ft_map_remove(t_map *map, const char *key);
/* Goes through the map, in no particular order. Don't add or remove keys meanwhile
 *
 *     size_t position = 0;
 *     while (ft_map_next(&m, &position, &key, &value))
 *         ... */
bool ft_map_next(const t_map *map, size_t *position, const char **key, void **value);
void ft_map_free(t_map *map);

/* dlist: a doubly linked list. Start from {0}, and walk it with first/next or last/prev
 *
 * The functions that add return the new node, or NULL if there isn't enough memory. */
typedef struct s_dnode {
	void *content;
	struct s_dnode *prev;
	struct s_dnode *next;
} t_dnode;

typedef struct s_dlist {
	t_dnode *first;
	t_dnode *last;
	size_t len;
} t_dlist;

t_dnode *ft_dlist_push_front(t_dlist *list, void *content);
t_dnode *ft_dlist_push_back(t_dlist *list, void *content);
/* at the end if `next` is NULL */
t_dnode *ft_dlist_insert_before(t_dlist *list, t_dnode *next, void *content);
/* frees the node and returns its content. `node` has to be in this list, or NULL */
void *ft_dlist_remove(t_dlist *list, t_dnode *node);
/* `del` frees each content, or is NULL to leave them alone. The list can be used again */
void ft_dlist_free(t_dlist *list, void (*del)(void *));

#endif
