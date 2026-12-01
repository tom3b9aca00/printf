*This activity has been created as part of the 42 curriculum by tommilli.*

# ft_printf

## Description

`ft_printf` is a recreation of the `printf()` function from the C standard library (libc).
The goal of the project is to learn how **variadic functions** work in C (functions that take a variable number of arguments, using `stdarg.h`), and to practise number base conversion, careful return value handling and writing a reusable static library.

The function is compiled into a static library, `libftprintf.a`, that can be linked to any C project.

Prototype:

```c
int ft_printf(const char *format, ...);
```

Like the original `printf()`, it prints the formatted output to the standard output and returns the total number of characters printed (or `-1` if the format is `NULL`).

### Supported conversions

| Conversion | Description |
|---|---|
| `%c` | Prints a single character |
| `%s` | Prints a string (`(null)` if the pointer is `NULL`) |
| `%p` | Prints a `void *` pointer in hexadecimal, prefixed by `0x` (`(nil)` if `NULL`) |
| `%d` | Prints a signed decimal (base 10) number |
| `%i` | Prints a signed integer in base 10 |
| `%u` | Prints an unsigned decimal (base 10) number |
| `%x` | Prints a number in lowercase hexadecimal (base 16) |
| `%X` | Prints a number in uppercase hexadecimal (base 16) |
| `%%` | Prints a percent sign |

As required by the subject, the buffer management of the original `printf()` is **not** implemented: every character is written directly with `write()`.

## Instructions

### Compilation

At the root of the repository:

```bash
make        # builds libftprintf.a
make clean  # removes the object files
make fclean # removes the object files and libftprintf.a
make re     # rebuilds everything from scratch
```

The library is compiled with `cc -Wall -Wextra -Werror` and created with `ar`.

### Usage

Include the header in your code and link the library when compiling:

```c
#include "ft_printf.h"

int	main(void)
{
	int	len;

	len = ft_printf("Hello %s, you are %d years old!\n", "Tom", 20);
	ft_printf("%d characters printed\n", len);
	return (0);
}
```

```bash
cc main.c libftprintf.a -o program
./program
```

## Algorithm and data structure

### General algorithm

`ft_printf` reads the format string **once, from left to right**, character by character:

1. If the character is a regular character, it is printed directly.
2. If the character is a `%` followed by another character, the next character (the conversion specifier) is sent to a dispatcher function, which reads the next argument from the argument list with the correct type and calls the matching printing function.
3. Every printing function returns the number of characters it wrote. These values are added together in a counter, which `ft_printf` returns at the end.

This single-pass approach is simple and efficient: each character of the format is read only once, and no extra memory is allocated.

### Data structures

The project does not need complex data structures:

- **`va_list`** (from `stdarg.h`) stores the variable arguments. It is opened with `va_start`, read with `va_arg` and closed with `va_end`. It is passed **by pointer** to the dispatcher function, so the position in the argument list is kept correctly after each read.
- **Base strings** (`"0123456789"`, `"0123456789abcdef"`, `"0123456789ABCDEF"`) are used as lookup tables: the digit to print is simply `base[n % base_length]`. Passing the base as a parameter lets one single function handle both lowercase and uppercase hexadecimal.

### Technical choices

- **Recursive number printing:** to print a number, the function first calls itself with `n / base`, then prints `base[n % base]`. This prints the digits in the right order (most significant first) without storing them in a temporary buffer.
- **`long` for decimal numbers:** signed and unsigned integers are converted to `long` before printing. This handles `INT_MIN` correctly (its opposite does not fit in an `int`) and lets the same function print every `unsigned int` value.
- **`unsigned long` for pointers:** on 64-bit systems an address takes 8 bytes, which does not fit in an `unsigned int`. Pointers are therefore converted to `unsigned long` before being printed in hexadecimal.
- **Return values everywhere:** every printing function returns an `int` (the number of characters written), so that `ft_printf` can return the exact total, like the original `printf()`.
- **`NULL` safety:** a `NULL` string prints `(null)`, a `NULL` pointer prints `(nil)` (Linux behaviour), and a `NULL` format returns `-1` instead of crashing.

## Resources

### Documentation and references

- `man 3 printf`: the manual page of the original function
- `man 3 stdarg`: how `va_start`, `va_arg` and `va_end` work
- [cppreference: variadic functions](https://en.cppreference.com/w/c/variadic): how variadic functions work in C
- [printf format](https://www.lix.polytechnique.fr/~liberti/public/computing/prog/c/C/FUNCTIONS/format.html) : about every '% format'
- [printfTester by Tripouille](https://github.com/Tripouille/printfTester): tester used to compare the output with the real `printf()`

### Use of AI

An AI assistant (Claude, by Anthropic) was used during this project for:

- **Explanations:** understanding concepts such as variadic functions.
- **Testing:** simulating the "moulinette" (OK/KO verdicts per test, norm checks).
- **Documentation:** writing this README.

The final code was written, tested and understood by me.
