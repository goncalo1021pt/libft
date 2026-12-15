# libft

> Building my own C library from scratch — the first project of the 42 Common Core.

**Final grade: 125%**

A reimplementation of a selection of the C standard library, plus additional
memory, string and linked-list helpers. No external libraries: everything here
is written from first principles against the raw system calls.

The version that was graded is tagged
[`42-submission`](https://github.com/goncalo1021pt/libft/tree/42-submission). Since then the
library has kept growing and no longer follows the 42 norm.

## Contents

| Directory | What's in it |
|---|---|
| `srcs/ctype` | character classes and case: `ft_isalpha`, `ft_toupper`, ... |
| `srcs/memory` | raw memory: `ft_memcpy`, `ft_memmove`, `ft_calloc`, ... |
| `srcs/string` | strings: `ft_strlen`, `ft_strjoin`, `ft_split`, `ft_strreplace`, `ft_strtok_r`, ... |
| `srcs/number` | conversions: `ft_atoi`, `ft_itoa`, `ft_strtol`, `ft_strtoul`, ... |
| `srcs/output` | writing to a file descriptor: `ft_putstr_fd`, `ft_putnbr_fd`, ... |
| `srcs/printf` | `ft_printf`, `ft_dprintf`, `ft_snprintf`, `ft_asprintf`, ... (no floats) |
| `srcs/utf8` | decoding, encoding, width on screen, moving by character |
| `srcs/file` | reading by line or whole files: `get_next_line`, `ft_read_line`, `ft_read_file` |
| `srcs/list` | singly linked list: `ft_lstadd_back`, `ft_lstmap`, `ft_lstclear`, ... |
| `srcs/containers` | `t_str` (growing text), `t_vec` (growing array), `t_map` (hash map), `t_dlist` (doubly linked list) |

## Use

```sh
make          # produces libft.a
make clean    # remove object files
make fclean   # remove object files and libft.a
make re       # rebuild from scratch
make help     # every target, including tests and linting
```

```sh
cc -I libft/includes main.c libft/libft.a
```

See [CONTRIBUTING.md](CONTRIBUTING.md) for tests and the pull request workflow.
