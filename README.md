*This project has been created as part of the 42 curriculum by adesmet.*

# ft_printf

## Description

`ft_printf` is a reimplementation of the C standard library `printf()` function,
built as part of the 42 Common Core curriculum. The goal is to understand
variadic functions in C (`va_list`, `va_start`, `va_arg`, `va_end`) and to
produce well-structured, extensible code that behaves like the original
`printf()` for the mandatory conversions.

The project is compiled into a static library, `libftprintf.a`, which exposes a
single public function:

```c
int	ft_printf(const char *format, ...);
```

Like the original `printf()`, it writes formatted output to standard output and
returns the number of characters printed, or `-1` on error (for example when
`format` is `NULL`).

### Supported conversions

| Specifier | Description |
|-----------|-------------|
| `%c` | Prints a single character. |
| `%s` | Prints a string (prints `(null)` for a `NULL` pointer). |
| `%p` | Prints a `void *` pointer in hexadecimal, prefixed with `0x` (prints `(nil)` for `NULL`). |
| `%d` | Prints a signed decimal (base 10) number. |
| `%i` | Prints a signed integer in base 10. |
| `%u` | Prints an unsigned decimal (base 10) number. |
| `%x` | Prints a number in lowercase hexadecimal. |
| `%X` | Prints a number in uppercase hexadecimal. |
| `%%` | Prints a literal percent sign. |

Buffer management of the original `printf()` is intentionally **not**
implemented, as required by the subject. The bonus part (flags `-0.`, field
width, `#`, `+` and space) is not implemented.

## Instructions

### Compilation

The project requires `cc` and `make`. It also uses the student's `libft`, which
must be present in the `libft/` directory.

```sh
make        # builds libftprintf.a at the root of the repository
make clean  # removes object files
make fclean # removes object files and libftprintf.a
make re     # fclean + all
```

The `Makefile` uses `-Wall -Wextra -Werror`, compiles the `libft` library
through its own `Makefile`, and creates the archive with `ar`.

### Usage

Include the header and link against the library:

```c
#include "ft_printf.h"

int	main(void)
{
	ft_printf("Hello, %s!\n", "42");
	ft_printf("Number: %d, hex: %x, pointer: %p\n", 42, 42, &main);
	ft_printf("Char: %c, unsigned: %u, percent: %%\n", 'A', 42u);
	return (0);
}
```

Compile it with:

```sh
cc main.c -I. -L. -lftprintf -o test
./test
```

Output:

```text
Hello, 42!
Number: 42, hex: 2a, pointer: 0x...
Char: A, unsigned: 42, percent: %
```

## Algorithm and data structures

### Parsing

`ft_printf()` walks the format string one character at a time in a single pass.
Plain characters are written directly with `write(1, ...)` and counted. When a
`%` is encountered, the next character is passed to `ft_parse()`, which
dispatches to the handler matching the conversion:

- `ft_print_cp()` — `%c` and `%%`
- `ft_print_s()` — `%s`
- `ft_print_px()` — `%p`, `%x`, `%X`
- `ft_print_di()` — `%d` and `%i`
- `ft_print_u()` — `%u`

Each handler consumes exactly one argument from the `va_list` (except `%%`),
writes its representation, and returns the number of bytes written. The return
values are summed to produce the final count.

### Number conversion

All numeric conversions share `ft_utoa_base()`, which converts an
`unsigned long long` to a string in an arbitrary base. The base is supplied as
a string of digits (for example `"0123456789"` or `"0123456789abcdef"`), so the
same routine handles decimal, lowercase hexadecimal, uppercase hexadecimal and
pointers.

The algorithm works in two steps:

1. `ft_count_digit()` computes the number of digits by repeatedly dividing by
   the radix. This allows a single exact `malloc` of `digits + 1` bytes.
2. The buffer is filled from the end towards the beginning, one remainder at a
   time (`n % radix`), which produces the digits in the correct order without
   any reversal step.

`%p` builds on the same routine: the pointer is cast to `unsigned long long`,
converted to lowercase hexadecimal, then prefixed with `"0x"` using
`ft_strjoin()`. Signed values (`%d`/`%i`) use `libft`'s `ft_itoa()`.

### Design choices

- **No global state or buffer**: output is written immediately with `write()`,
  keeping the implementation small and avoiding the original `printf()` buffer
  management.
- **Single shared conversion routine**: base conversion, digit counting and
  string construction live in one place, which avoids duplicated code and makes
  adding a new base trivial.
- **Exact-size allocations**: counting digits before allocating avoids
  reallocation and keeps memory usage predictable.
- **Ownership and cleanup**: every temporary string returned by `ft_itoa()`,
  `ft_utoa_base()`, `ft_strjoin()` or `ft_strdup()` is freed before the handler
  returns, so no heap memory is leaked.
- **Extensibility**: dispatch is isolated in `ft_parse()`, so new conversions
  can be added by writing a handler and adding one branch, without touching the
  main loop.

## Resources

### References

- `man 3 printf` — reference behavior and return value.
- `man 3 stdarg` — `va_list`, `va_start`, `va_arg`, `va_end`.
- `man 2 write` — output system call.
- Community made tester (Francinette, Tripouille, etc..)
### AI usage

AI was used as a documentation assistant: to help draft and structure this
README, to learn and better understand concepts needed to accomplish this project, and to review the code for edge cases (NULL strings and pointers,
`INT_MIN` handling, memory cleanup).

No code was copied directly from an AI.
