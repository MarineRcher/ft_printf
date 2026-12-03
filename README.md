_This project has been created as part of the 42 curriculum by <login>._

# ft_printf

## Description

**ft_printf** is a re-implementation of the C standard library function `printf()`.
The goal of the project is to learn how **variadic functions** work in C
(`<stdarg.h>`: `va_start`, `va_arg`, `va_copy`, `va_end`) and to write
clean, modular and extensible code.

The library `libftprintf.a` exposes a single function:

```c
int ft_printf(const char *format, ...);
```

It writes the formatted output to the standard output and returns the number
of characters printed (or `-1` on error), like the original `printf()`.

### Supported conversions

| Conversion | Description                                        |
| ---------- | -------------------------------------------------- |
| `%c`       | Prints a single character                          |
| `%s`       | Prints a string                                    |
| `%p`       | Prints a `void *` pointer in hexadecimal           |
| `%d`       | Prints a signed decimal (base 10) number           |
| `%i`       | Prints a signed integer in base 10                 |
| `%u`       | Prints an unsigned decimal (base 10) number        |
| `%x`       | Prints a number in lowercase hexadecimal (base 16) |
| `%X`       | Prints a number in uppercase hexadecimal (base 16) |
| `%%`       | Prints a percent sign                              |

Only the mandatory part is implemented (no bonus flags or field width).
As required, the buffer management of the original `printf()` is **not**
reimplemented.

## Instructions

### Compilation

The project is compiled with `cc` and the flags `-Wall -Wextra -Werror`.

```bash
make        # builds libftprintf.a at the root of the repository
make clean  # removes object files
make fclean # removes object files and libftprintf.a
make re     # fclean + all
```

The library is created with the `ar` command.

### Usage

Include the header and link against the library:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Hello %s, you are %d years old! (%x)\n", "42", 42, 42);
    return (0);
}
```

```bash
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o test
./test
```

## Algorithm and data structure

**Principle.** `ft_printf` walks through the format string one character at a
time:

- a regular character is written directly to `stdout` with `write`;
- when a `%` is found, the next character is read as the conversion specifier
  and the matching handler is called with the `va_list`;
- `%%` is handled as a plain conversion that prints `%`.

**Dispatch.** A single function (`ft_format` / dispatcher) selects the handler
with a simple `if / else if` chain (or `switch`) on the specifier. Each handler
is small and does one thing, which keeps the code easy to read and to extend
with new conversions.

**Return value.** Every helper returns the number of bytes it wrote, and
`ft_printf` accumulates these values. This gives the correct return value
without any intermediate buffer. If a `write` fails, `-1` is propagated.

**Numbers.** Numbers are printed recursively: the number is divided by the base
(10 or 16) and the most significant digits are printed first, then the current
digit. A single generic function taking a base string
(`"0123456789"`, `"0123456789abcdef"`, `"0123456789ABCDEF"`) covers `%d`, `%i`,
`%u`, `%x` and `%X`. `INT_MIN` is handled by converting the value to a wider
type before negating it.

**Pointers.** `%p` casts the pointer to `unsigned long`, then prints `0x`
followed by its hexadecimal value. A `NULL` pointer prints `(nil)`, like the
glibc `printf` on Linux.

**Strings.** `%s` with a `NULL` argument prints `(null)`, like the glibc
`printf`.

**Data structure.** No dynamic structure is needed: the only state is the
`va_list` and the running character count. No heap allocation is performed,
so there are no memory leaks by design. Not buffering the output keeps the
implementation simple, as the subject requires.

## Resources

### References

- `man 3 printf`
- `man 3 stdarg`
- `man 2 write`

### Use of AI

AI was used to generate a first draft of this README file and somes explanations of `va_arg`
