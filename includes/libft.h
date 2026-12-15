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

/* file */
char *get_next_line(int fd);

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

#endif
