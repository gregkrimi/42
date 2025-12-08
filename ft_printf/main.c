#include <stdio.h>      // for printf
#include "ft_printf.h"  // your ft_printf prototype

int main(void)
{
    int r_ft;
    int r_pf;

    char c = 'A';

    // 1) Simple %c
    printf("Test 1: simple %%c\n");
    r_ft = ft_printf("ft_printf: [%c]\n", c);
    r_pf = printf("printf   : [%c]\n", c);
    printf("return ft_printf = %d | return printf = %d\n\n", r_ft, r_pf);

    // 2) %c between other characters
    printf("Test 2: %%c between text\n");
    r_ft = ft_printf("ft_printf: [Hello %c!]\n", 'Z');
    r_pf = printf("printf   : [Hello %c!]\n", 'Z');
    printf("return ft_printf = %d | return printf = %d\n\n", r_ft, r_pf);

    // 3) Several %c in a row
    printf("Test 3: multiple %%c\n");
    r_ft = ft_printf("ft_printf: [%c%c%c]\n", 'A', 'B', 'C');
    r_pf = printf("printf   : [%c%c%c]\n", 'A', 'B', 'C');
    printf("return ft_printf = %d | return printf = %d\n\n", r_ft, r_pf);

    // 4) %c stuck to another char
    printf("Test 4: %%c followed by another char\n");
    r_ft = ft_printf("ft_printf: [Test:%cX]\n", 'Q');
    r_pf = printf("printf   : [Test:%cX]\n", 'Q');
    printf("return ft_printf = %d | return printf = %d\n\n", r_ft, r_pf);

    // 5) %c at the very end
    printf("Test 5: %%c at end of string\n");
    r_ft = ft_printf("ft_printf: [->%c]\n", 'Z');
    r_pf = printf("printf   : [->%c]\n", 'Z');
    printf("return ft_printf = %d | return printf = %d\n\n", r_ft, r_pf);

    // 6) null character with %c
    printf("Test 6: null character (\\\\0) with %%c\n");
    r_ft = ft_printf("ft_printf: [A%cB]\n", '\0');
    printf("\n");
    r_pf = printf("printf   : [A%cB]\n", '\0');
    printf("\n");
    printf("return ft_printf = %d | return printf = %d\n\n", r_ft, r_pf);
    // Visually you see "A B", but the return values must include the '\0'.

    // 7) %% and %c mixed
    printf("Test 7: mixing %% and %%c\n");
    r_ft = ft_printf("ft_printf: [%% %c %%]\n", 'X');
    r_pf = printf("printf   : [%% %c %%]\n", 'X');
    printf("return ft_printf = %d | return printf = %d\n\n", r_ft, r_pf);

    // 8) Unknown format (only tested with ft_printf)
    printf("Test 8: unknown format (ft_printf only)\n");
    r_ft = ft_printf("ft_printf: [Hello %q %c]\n", 'A');
    printf("printf   : [Hello %%q %c]\n", 'A');
    printf("return ft_printf = %d (printf not called with %%q)\n\n", r_ft);

    // 9) Incomplete format % at end
    printf("Test 9: incomplete %% (ft_printf only)\n");
    r_ft = ft_printf("ft_printf: [Hello %]\n");
    printf("printf   : [Hello %%]\n");
    printf("return ft_printf = %d (printf uses \"%%\" literal)\n\n", r_ft);

    return (0);
}


