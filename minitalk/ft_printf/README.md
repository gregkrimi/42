*This project has been created as part of the 42 curriculum by gpelmard*

#  ft_printf

## Description
The **ft_printf** project consists of recoding the famous `printf` function from the standard C library. The main goal is to learn how to handle a variable number of arguments using the `<stdarg.h>` macros and to manage different output format specifiers. 

This project is a deep dive into data conversion (integers, hexadecimals, pointers) and string manipulation in C.

-------------------------------------------------------------------------------------------------------------------------

##  Instructions

### Compilation
The project generates a static library named `libftprintf.a`. To compile it, use the provided Makefile at the root of the repository:

```bash
make
```
--------------------------------------------------------------------------------------------------------------------------
### Usage

To use the function in your own code, include the header and link the compiled library:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Hello %s, your score is %d\n", "gpelmard", 42);
    return (0);
}
```
Then compile your program with:

```Bash
cc main.c libftprintf.a
```
-----------------------------------------------------------------------------------------------------------------------------
### Algorithm

The ft_printf algorithm follows a linear parsing logic of the format string combined with variadic function management:

    String Parsing: The function iterates through the format string character by character.

    Format Detection: When a % character is found, the function identifies the next character (the specifier) to determine the argument type.

    Variadic Management: We use va_start, va_arg, and va_end to retrieve arguments passed after the format string.

    Conversion & Display: Based on the specifier (c, s, p, d, i, u, x, X, %), the argument is converted to a string and printed. The function keeps track of the total number of characters printed to return it at the end.


The use of variadic functions is the only standard way in C to handle a flexible number of parameters. I implemented a dispatcher (using a series of if/else or switch statements) to handle each conversion type efficiently, ensuring the code remains modular and easy to debug.

----------------------------------------------------------------------------------------------------------------------------
### Ressources
AI Usage:

In accordance with the project requirements, AI (Gemini) was used for the following tasks:

    Theoretical Explanations: Understanding how va_list pointers move in memory.

    Algorithm Design: Assistance in structuring the recursive logic for hexadecimal and decimal conversions.

    Documentation: Help with the structure and English phrasing of this README.md file.