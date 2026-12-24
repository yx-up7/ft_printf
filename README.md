*This project has been created as part of the 42 curriculum by yaabed.*

# ft_printf

## Description

**ft_printf** is a custom implementation of the standard C library function `printf()`, developed from scratch as part of the 42 School curriculum.

The project focuses on understanding and implementing **variadic functions** in C using `<stdarg.h>`, parsing formatted strings, handling different data types, and managing output through low-level system calls.

The objective is to reproduce the core behavior of `printf()` while building a modular and reusable implementation that handles multiple conversion specifiers and returns the total number of characters printed.

The implementation is compiled into a static library named `libftprintf.a`, which can be linked to other C programs.

### Function Prototype

```c
int ft_printf(const char *format, ...);
```

## Features

- **Variadic Arguments:** Handles a variable number of arguments using `va_list`.
- **Format String Parsing:** Processes format strings character by character.
- **Multiple Conversions:** Supports nine mandatory conversion specifiers.
- **Modular Architecture:** Separates parsing, conversion dispatching, and output handling into dedicated functions.
- **Character Counting:** Returns the total number of characters printed.
- **Hexadecimal Formatting:** Supports both lowercase and uppercase hexadecimal representations.
- **Pointer Formatting:** Converts memory addresses into hexadecimal representations.
- **Static Library:** Generates `libftprintf.a` for easy integration into other C projects.
- **Libft Integration:** Reuses utility functions from the personal Libft library.

## Supported Conversions

| Specifier | Description |
|:---:|---|
| `%c` | Prints a single character. |
| `%s` | Prints a string. |
| `%p` | Prints a pointer address in hexadecimal. |
| `%d` | Prints a signed decimal integer. |
| `%i` | Prints a signed integer in decimal notation. |
| `%u` | Prints an unsigned decimal integer. |
| `%x` | Prints an unsigned integer in lowercase hexadecimal. |
| `%X` | Prints an unsigned integer in uppercase hexadecimal. |
| `%%` | Prints a literal percent sign. |

Unknown conversion specifiers are handled by printing the percent sign followed by the unknown character, according to the implementation.

## Project Structure

The implementation follows a modular architecture, separating the main formatting logic from individual conversion handlers.

| File | Responsibility |
|---|---|
| `ft_printf.h` | Header file containing includes and function prototypes. |
| `ft_printf.c` | Main formatting function and conversion dispatcher. |
| `ft_print_char.c` | Handles character conversion (`%c`). |
| `ft_print_str.c` | Handles string conversion (`%s`). |
| `ft_print_int.c` | Handles signed integer conversions (`%d`, `%i`). |
| `ft_print_un.c` | Handles unsigned integer conversion (`%u`). |
| `ft_print_hex.c` | Handles hexadecimal conversions (`%x`, `%X`). |
| `ft_print_ptr.c` | Handles pointer conversion (`%p`). |
| `libft/` | Personal C library containing reusable utility functions. |

## Algorithm & Technical Implementation

### Overall Architecture

The core implementation uses a **single-pass, left-to-right parsing approach** to process the format string.

The formatting process is divided into three main stages:

1. **Parsing:** `ft_printf()` iterates through the format string and identifies ordinary characters and conversion specifiers.
2. **Dispatching:** `ft_conversions()` identifies the requested conversion and delegates the operation to the appropriate handler.
3. **Formatting:** Dedicated handler functions retrieve the corresponding argument, format its value, write the output, and return the number of characters printed.

### How It Works

1. **Initialization:** Initializes the variadic argument list using `va_start()`.
2. **Format Parsing:** Iterates through the format string one character at a time.
3. **Character Output:** Writes ordinary characters directly to standard output using `write()`.
4. **Conversion Detection:** When a `%` character is encountered, the next character is interpreted as a conversion specifier.
5. **Argument Retrieval:** Uses `va_arg()` to retrieve the corresponding argument with the appropriate data type.
6. **Conversion Handling:** Delegates formatting to the relevant conversion function.
7. **Character Counting:** Each handler returns the number of characters written, allowing the main function to maintain the total count.
8. **Cleanup:** Calls `va_end()` to finish processing the variadic argument list.
9. **Return:** Returns the total number of characters printed.

### Number Conversion

Integer formatting is implemented using arithmetic operations rather than relying on the standard `printf()` function.

The conversion process uses repeated division and modulo operations to extract individual digits according to the selected numerical base.

- **Decimal (Base 10):** Used for signed and unsigned integer conversions.
- **Hexadecimal (Base 16):** Used for lowercase and uppercase hexadecimal conversions.
- **Pointer Addresses:** Converts pointer values into hexadecimal representations with the appropriate `0x` prefix.

Separate digit lookup strings are used for lowercase and uppercase hexadecimal output, allowing the same conversion logic to handle both `%x` and `%X`.

## Data Structures & C Concepts

This project introduces several important C programming concepts:

### Variadic Functions

The `<stdarg.h>` library provides the mechanisms required to handle a variable number of function arguments.

The implementation uses:

- `va_list`: Maintains the state of the argument list.
- `va_start()`: Initializes access to the variadic arguments.
- `va_arg()`: Retrieves the next argument with its specified type.
- `va_end()`: Ends the argument list processing.

### Function Pointers & Dispatching

The implementation uses a conversion dispatcher based on conditional branching (`if / else if`) to select the appropriate formatting handler.

This keeps conversion logic separated and makes the implementation easier to maintain and extend.

### Memory & Data Handling

Unlike implementations that build a complete formatted string in a dynamically allocated buffer, this implementation writes output directly to standard output.

This avoids the need for an intermediate output buffer and reduces additional memory management.

### Character Counting

Each output operation contributes to a shared character count.

This allows `ft_printf()` to reproduce the return-value behavior of the original function by reporting the total number of characters printed.

## Compilation & Usage

### Requirements

- C compiler (`cc`, `gcc`, or `clang`).
- GNU Make.
- Libft source files included in the repository.

### Building the Library

Clone the repository:

```bash
git clone <repository-url>
cd ft_printf
```

Compile the library:

```bash
make
```

The compilation generates:

```text
libftprintf.a
```

### Makefile Commands

| Command | Description |
|---|---|
| `make` | Compiles the project and generates the static library. |
| `make clean` | Removes object files. |
| `make fclean` | Removes object files and the static library. |
| `make re` | Performs a complete rebuild. |

### Using ft_printf

Include the project header in your C source file:

```c
#include "ft_printf.h"

int main(void)
{
    int n;

    n = ft_printf("Hello %s! %d + %i = %u\n",
            "42", 1, 2, 3);

    ft_printf("Hex: %x | %X | Ptr: %p | %%\n",
            255, 255, &n);

    return (0);
}
```

Compile your program and link it against the library:

```bash
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o test
```

Run the executable:

```bash
./test
```

## Testing & Validation

Testing is an essential part of verifying the behavior of a custom `printf()` implementation.

The output and return value can be compared against the original C standard library function.

### Example Comparison

```c
int original;
int custom;

original = printf("%s %d %x\n", "test", -42, 3735928559u);
custom = ft_printf("%s %d %x\n", "test", -42, 3735928559u);
```

Both implementations should produce identical output and return the same character count for supported conversions and valid inputs.

### Important Test Cases

- Empty format strings.
- Multiple conversion specifiers in one format string.
- Negative and positive integers.
- Zero values.
- Null strings.
- Null pointers.
- Large unsigned integers.
- Lowercase and uppercase hexadecimal output.
- Literal percent characters.
- Unknown conversion specifiers.
- Different combinations of ordinary text and conversions.

## Limitations

This implementation focuses on the mandatory requirements of the 42 ft_printf project.

The following features are not included in the mandatory implementation:

- Field width.
- Precision.
- Flags such as `-`, `0`, `#`, `+`, and space.
- Length modifiers such as `l`, `ll`, `h`, and `hh`.

Error propagation from `write()` is also not fully implemented.

## Resources

### Documentation & References

- [printf() - Linux Manual Page](https://man7.org/linux/man-pages/man3/printf.3.html)
- [stdarg.h - Linux Manual Page](https://man7.org/linux/man-pages/man3/stdarg.3.html)
- [write() - Linux Manual Page](https://man7.org/linux/man-pages/man2/write.2.html)
- [GNU C Library - Variadic Functions](https://www.gnu.org/software/libc/manual/html_node/Variadic-Functions.html)
- [cppreference - printf](https://en.cppreference.com/w/c/io/fprintf)
- [cppreference - Integer Types](https://en.cppreference.com/w/c/types/integer)

## What I Learned

Through this project, I developed a deeper understanding of:

- Variadic functions and argument management in C.
- Parsing and interpreting formatted strings.
- Converting numerical values between different bases.
- Working with pointers and memory addresses.
- Using low-level system calls for output operations.
- Designing modular and reusable C code.
- Managing static libraries and Makefile compilation workflows.
- Understanding the internal behavior of a widely used standard library function.

## AI Usage

AI was used for README documentation, content organization, and improving technical explanations. The source code and core implementation logic were developed and tested by the author.

---

**42 School | 42 Amman**
