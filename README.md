# libft

> Building my own C library from scratch — the first project of the 42 Common Core.

**Final grade: 125%**

A reimplementation of a selection of the C standard library, plus additional
memory, string and linked-list helpers. No external libraries: everything here
is written from first principles against the raw system calls.

## Contents

- **libc functions** — `ft_strlen`, `ft_memcpy`, `ft_atoi`, `ft_itoa`, `ft_split`, and friends
- **Additional utilities** — string manipulation helpers not present in libc
- **Bonus: linked lists** — a singly linked list API (`ft_lstadd_back`, `ft_lstmap`, `ft_lstclear`, ...)

## Build

```sh
make          # produces libft.a
make bonus    # includes the linked-list functions
make clean    # remove object files
make fclean   # remove object files and libft.a
make re       # rebuild from scratch
```

## Usage

Link the archive and include the header:

```sh
cc main.c -L. -lft -I.
```

```c
#include "libft.h"
```
