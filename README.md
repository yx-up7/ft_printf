*This project has been created as part of the 42 curriculum by yaabed*

# ft_printf

## Description

**ft_printf** is a re-implementation of the C standard library function `printf`. The goal of the project is to learn how to write **variadic functions** in C (`<stdarg.h>`), how to parse a format string, and how to organise code so that it is clean, modular, and easy to extend.

The function is packaged as a static library, `libftprintf.a`, and has the following prototype:

```c
int ft_printf(const char *format, ...);
```

It writes the formatted output to the standard output and returns the **number of characters printed** (or `-1` if `format` is `NULL`).

### Supported conversions

| Specifier | Description                                      |
|-----------|--------------------------------------------------|
| `%c`      | A single character                               |
| `%s`      | A string                                         |
| `%p`      | A pointer address, in hexadecimal                |
| `%d`      | A signed decimal integer                         |
| `%i`      | A signed integer (decimal)                       |
| `%u`      | An unsigned decimal integer                      |
| `%x`      | An unsigned integer in lowercase hexadecimal     |
| `%X`      | An unsigned integer in uppercase hexadecimal     |
| `%%`      | A literal percent sign                           |

Unknown specifiers (for example `%k`) are printed as-is: the `%` followed by the character.

### Project structure

| File                | Role                                                                                      |
|---------------------|-------------------------------------------------------------------------------------------|
| `ft_printf.h`       | Header: includes and prototypes of all functions                                          |
| `ft_printf.c`       | Core: `ft_printf` (format string parser) and `ft_conversions` (conversion dispatcher)     |
| `ft_print_char.c`   | Handles `%c`                                                                              |
| `ft_print_str.c`    | Handles `%s`                                                                              |
| `ft_print_int.c`    | Handles `%d` and `%i`                                                                     |
| `ft_print_un.c`     | Handles `%u`                                                                              |
| `ft_print_hex.c`    | Handles `%x` and `%X`                                                                     |
| `ft_print_ptr.c`    | Handles `%p` (uses the helper `print_hex_ptr`)                                            |
| `libft/`            | The personal `libft` library, used for utility functions                                  |

> Adjust the file names above to match your repository.

## Instructions

### Requirements

- A C compiler (`cc`, `gcc` or `clang`)
- `make`
- Your `libft` folder at the root of the repository (it is included by `ft_printf.h`)

### Compilation

```bash
make        # builds libftprintf.a
make clean  # removes object files
make fclean # removes object files and libftprintf.a
make re     # rebuilds everything from scratch
```

### Usage

Include the header in your code and link against the library:

```c
#include "ft_printf.h"

int main(void)
{
    int n;

    n = ft_printf("Hello %s! %d + %i = %u\n", "42", 1, 2, 3);
    ft_printf("Hex: %x | %X | Ptr: %p | %%\n", 255, 255, &n);
    ft_printf("Printed %d characters\n", n);
    return (0);
}
```

```bash
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o test
./test
```

### Testing

Compare your output and return value with the real `printf`:

```c
int a = printf("%s %d %x\n", "test", -42, 3735928559u);
int b = ft_printf("%s %d %x\n", "test", -42, 3735928559u);
// a and b must be equal, and the printed lines identical
```

## Algorithm and data structures

### Overall algorithm

`ft_printf` is a **single-pass, left-to-right parser** of the format string:

1. Initialise the argument list with `va_start`.
2. Walk through `format` one character at a time.
3. If the character is **not** `%`, write it directly to `stdout` and add 1 to the counter.
4. If the character **is** `%`, move to the next character (the *specifier*) and delegate to `ft_conversions`. If the string ends right after the `%`, the loop stops.
5. `ft_conversions` selects the right handler according to the specifier and returns the number of characters it wrote.
6. At the end, `va_end` is called and the total count is returned.

**Why this approach?**

- **Linear time, constant memory:** each character of the format string is read once, and output is written immediately. There is no intermediate buffer, so no dynamic allocation and no risk of memory leaks or `malloc` failures.
- **Simple return value:** since every handler returns the number of bytes it wrote, the total length is just the sum of those values. This is exactly the value `printf` must return.
- **Separation of responsibilities:** parsing (`ft_printf`), dispatching (`ft_conversions`) and formatting (`ft_print_*`) are in separate functions. Each function stays short (Norm-compliant), is easy to test on its own, and adding a new specifier only requires a new handler and one new branch in the dispatcher.

### Data structures

| Structure            | Why it is used                                                                                                                                                                           |
|----------------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| `va_list`            | The standard mechanism to access a variable number of arguments. It is passed to each handler, which pulls out the argument it needs with `va_arg`, so the list advances as conversions are consumed. |
| Counter (`size_t`)   | Accumulates the number of characters written, to build the return value.                                                                                                                 |
| `if / else if` chain | Dispatches specifiers to their handler. With only 9 specifiers, a chain is clear, readable and fast enough. A lookup table of function pointers would be an alternative if many more conversions were supported. |
| `uintptr_t`          | An integer type large enough to hold a pointer, used to convert an address to hexadecimal safely for `%p`.                                                                               |

No dynamic data structure (linked list, hash table, etc.) is needed: the problem is a stateless, streaming transformation of text, so adding one would add complexity and overhead with no benefit.

### Number conversion

Numbers are converted to text by repeatedly dividing by the base (10 or 16) and emitting digits, using a base string such as `"0123456789abcdef"` or `"0123456789ABCDEF"`. Using a base string means `%x` and `%X` share the same code and differ only by the string passed in. For `%p`, the address is cast to `uintptr_t` and printed in hexadecimal with a `0x` prefix.

### Edge cases handled

- `format == NULL` returns `-1`.
- A lone `%` at the end of the string stops the parsing.
- `%%` prints a single `%`.
- Unknown specifiers are printed literally (`%` + the character).
- Return value always equals the number of characters actually written.

### Limitations

- Flags, width, precision and length modifiers (`-0.# +`, `l`, `h`, etc.) are not supported, as they are outside the mandatory part.
- Errors returned by `write` are not propagated.

## Resources

### References

- [`man 3 printf`](https://man7.org/linux/man-pages/man3/printf.3.html): behaviour and format of `printf`
- [`man 3 stdarg`](https://man7.org/linux/man-pages/man3/stdarg.3.html): `va_start`, `va_arg`, `va_end`, `va_copy`
- [`man 2 write`](https://man7.org/linux/man-pages/man2/write.2.html): the system call used for output
- [GNU C Library manual: Variadic Functions](https://www.gnu.org/software/libc/manual/html_node/Variadic-Functions.html)
- [cppreference: `printf` family](https://en.cppreference.com/w/c/io/fprintf)
- [cppreference: `<stdint.h>` (`uintptr_t`)](https://en.cppreference.com/w/c/types/integer)
- *The C Programming Language*, Kernighan and Ritchie (chapter on variable-length argument lists)

### Use of AI

AI (Claude) was used **only for documentation**: drafting and structuring this `README.md`, including the explanation of the algorithm and the justification of the design choices. All source code (parsing, conversions, helpers) was written, tested and understood by the author. [Edit this section if you used AI for anything else, such as debugging or generating test cases.]