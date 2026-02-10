#include <stdio.h>      // for printf
#include "ft_printf.h"  // your ft_printf prototype

void    print_status(const char *test_name, int printf_ret, int ft_ret)
{
    if (printf_ret == ft_ret)
        printf("%s -> \033[32m[OK]\033[0m (printf=%d, ft_printf=%d)\n\n",
               test_name, printf_ret, ft_ret);
    else
        printf("%s -> \033[31m[KO]\033[0m (printf=%d, ft_printf=%d)\n\n",
               test_name, printf_ret, ft_ret);
}
int main(void)
{
	

     int r_ft;
    int r_pf;

    char c = 'A';

    // 1) Simple %c
    printf("Test 1: simple %%c\n");
    r_ft = ft_printf("ft_printf: [%c]\n", c);
    r_pf = printf("printf   : [%c]\n", c);
    print_status("Test 1", r_ft, r_pf);

    // 2) %c between other characters
    printf("Test 2: %%c between text\n");
    r_ft = ft_printf("ft_printf: [Hello %c!]\n", 'Z');
    r_pf = printf("printf   : [Hello %c!]\n", 'Z');
    print_status("Test 2", r_ft, r_pf);

    // 3) Several %c in a row
    printf("Test 3: multiple %%c\n");
    r_ft = ft_printf("ft_printf: [%c%c%c]\n", 'A', 'B', 'C');
    r_pf = printf("printf   : [%c%c%c]\n", 'A', 'B', 'C');
    print_status("Test 3", r_ft, r_pf);

    // 4) %c stuck to another char
    printf("Test 4: %%c followed by another char\n");
    r_ft = ft_printf("ft_printf: [Test:%cX]\n", 'Q');
    r_pf = printf("printf   : [Test:%cX]\n", 'Q');
    print_status("Test 4", r_ft, r_pf);

    // 5) %c at the very end
    printf("Test 5: %%c at end of string\n");
    r_ft = ft_printf("ft_printf: [->%c]\n", 'Z');
    r_pf = printf("printf   : [->%c]\n", 'Z');
    print_status("Test 5", r_ft, r_pf);

    // 6) null character with %c
    printf("Test 6: null character (\\\\0) with %%c\n");
    r_ft = ft_printf("ft_printf: [A%cB]\n", '\0');
    printf("\n"); // just to keep visual separation
    r_pf = printf("printf   : [A%cB]\n", '\0');
    printf("\n");
    print_status("Test 6", r_ft, r_pf);
    // Visually you see "A B", but the return values must include the '\0'.

    // 7) %% and %c mixed
    printf("Test 7: mixing %% and %%c\n");
    r_ft = ft_printf("ft_printf: [%% %c %%]\n", 'X');
    r_pf = printf("printf   : [%% %c %%]\n", 'X');
    print_status("Test 7", r_ft, r_pf);

    // 8) Unknown format (only tested with ft_printf)
    printf("Test 8: unknown format (ft_printf only)\n");
    r_ft = ft_printf("ft_printf: [Hello %q %c]\n", 'A');
    printf("printf   : [Hello %%q %c]\n", 'A');
    printf("Test 8 -> \033[33m[INFO]\033[0m ft_printf return = %d (printf not called with %%q)\n\n", r_ft);

    // 9) Incomplete format % at end
    printf("Test 9: incomplete %% (ft_printf only)\n");
    r_ft = ft_printf("ft_printf: [Hello %]\n");
    printf("printf   : [Hello %%]\n");
    printf("Test 9 -> \033[33m[INFO]\033[0m ft_printf return = %d (printf uses \"%%\" literal)\n\n", r_ft);

	
	    int r1, r2;

    /* ========== BASIC VALUES ========== */

    // Test 1: zero
    printf("=== Test 1: zero ===\n");
    r1 = printf("printf   : [%d]\n", 0);
    r2 = ft_printf("ft_printf: [%d]\n", 0);
    print_status("Test 1", r1, r2);

    // Test 2: simple positive
    printf("=== Test 2: simple positive ===\n");
    r1 = printf("printf   : [%d]\n", 42);
    r2 = ft_printf("ft_printf: [%d]\n", 42);
    print_status("Test 2", r1, r2);

    // Test 3: simple negative
    printf("=== Test 3: simple negative ===\n");
    r1 = printf("printf   : [%d]\n", -42);
    r2 = ft_printf("ft_printf: [%d]\n", -42);
    print_status("Test 3", r1, r2);


    /* ========== SINGLE DIGIT RANGE ========== */

    // Test 4: from -9 to 9
    printf("=== Test 4: from -9 to 9 ===\n");
    r1 = printf("printf   : [%d] [%d] [%d] [%d] [%d]\n", -9, -1, 0, 1, 9);
    r2 = ft_printf("ft_printf: [%d] [%d] [%d] [%d] [%d]\n", -9, -1, 0, 1, 9);
    print_status("Test 4", r1, r2);


    /* ========== MULTIPLE DIGITS / BOUNDARIES ========== */

    // Test 5: boundaries around 2 digits
    printf("=== Test 5: boundaries around 2 digits ===\n");
    r1 = printf("printf   : [%d] [%d] [%d] [%d]\n", -10, -99, 10, 99);
    r2 = ft_printf("ft_printf: [%d] [%d] [%d] [%d]\n", -10, -99, 10, 99);
    print_status("Test 5", r1, r2);

    // Test 6: larger positives and negatives
    printf("=== Test 6: larger positives and negatives ===\n");
    r1 = printf("printf   : [%d] [%d] [%d]\n", 12345, -12345, 987654321);
    r2 = ft_printf("ft_printf: [%d] [%d] [%d]\n", 12345, -12345, 987654321);
    print_status("Test 6", r1, r2);


    /* ========== EXTREME LIMITS (INT_MIN / INT_MAX) ========== */

    // Test 7: INT_MAX
    printf("=== Test 7: INT_MAX ===\n");
    r1 = printf("printf   : [%d]\n", INT_MAX);
    r2 = ft_printf("ft_printf: [%d]\n", INT_MAX);
    print_status("Test 7", r1, r2);

    // Test 8: INT_MIN
    printf("=== Test 8: INT_MIN ===\n");
    r1 = printf("printf   : [%d]\n", INT_MIN);
    r2 = ft_printf("ft_printf: [%d]\n", INT_MIN);
    print_status("Test 8", r1, r2);


    /* ========== MULTIPLE %d IN ONE FORMAT ========== */

    // Test 9: multiple %d in one line
    printf("=== Test 9: multiple %%d in one line ===\n");
    r1 = printf("printf   : a=%d, b=%d, c=%d\n", -1, 0, 1);
    r2 = ft_printf("ft_printf: a=%d, b=%d, c=%d\n", -1, 0, 1);
    print_status("Test 9", r1, r2);

    // Test 10: consecutive %d without spaces
    printf("=== Test 10: consecutive %%d without spaces ===\n");
    r1 = printf("printf   : [%d%d%d]\n", -1, 0, 1);
    r2 = ft_printf("ft_printf: [%d%d%d]\n", -1, 0, 1);
    print_status("Test 10", r1, r2);


    /* ========== POSITION OF %d IN THE STRING ========== */

    // Test 11: %d at the beginning
    printf("=== Test 11: %%d at the beginning ===\n");
    r1 = printf("printf   : %d is the number.\n", 42);
    r2 = ft_printf("ft_printf: %d is the number.\n", 42);
    print_status("Test 11", r1, r2);

    // Test 12: %d in the middle
    printf("=== Test 12: %%d in the middle ===\n");
    r1 = printf("printf   : The number is %d, ok.\n", -42);
    r2 = ft_printf("ft_printf: The number is %d, ok.\n", -42);
    print_status("Test 12", r1, r2);

    // Test 13: %d at the end, no newline inside format
    printf("=== Test 13: %%d at the end, no newline in format ===\n");
    r1 = printf("printf   : Number=%d", 100);
    r2 = ft_printf("ft_printf: Number=%d", 100);
    printf("\n"); // just to separate visually
    print_status("Test 13", r1, r2);


    /* ========== RETURN VALUE FOCUS ========== */

    // Test 14: return value check (many digits)
    printf("=== Test 14: return value check (many digits) ===\n");
    r1 = printf("printf   : [%d]\n", -123456789);
    r2 = ft_printf("ft_printf: [%d]\n", -123456789);
    print_status("Test 14", r1, r2);

    // Test 15: multiple separate calls, check no static accumulation
    printf("=== Test 15: multiple separate calls ===\n");
    r1  = printf("printf   : [%d]\n", 1);
    r1 += printf("printf   : [%d]\n", 22);
    r1 += printf("printf   : [%d]\n", 333);
    r2  = ft_printf("ft_printf: [%d]\n", 1);
    r2 += ft_printf("ft_printf: [%d]\n", 22);
    r2 += ft_printf("ft_printf: [%d]\n", 333);
    print_status("Test 15 (sum of 3 calls)", r1, r2);







	char *normal   = "Hello World";
    char *empty    = "";
    char *null_str = NULL;

    /*==============================================================
    **  TEST 1: Simple %s
    ==============================================================*/
    printf("=== Test 1: simple %%s ===\n");
    r_pf = printf("printf   : [%s]\n", normal);
    r_ft = ft_printf("ft_printf: [%s]\n", normal);
    print_status("Test 1", r_pf, r_ft);

    /*==============================================================
    **  TEST 2: Empty string
    ==============================================================*/
    printf("=== Test 2: empty string ===\n");
    r_pf = printf("printf   : [%s]\n", empty);
    r_ft = ft_printf("ft_printf: [%s]\n", empty);
    print_status("Test 2", r_pf, r_ft);

    /*==============================================================
    **  TEST 3: NULL string
    ==============================================================*/
    printf("=== Test 3: NULL string ===\n");
    r_pf = printf("printf   : [%s]\n", null_str);
    r_ft = ft_printf("ft_printf: [%s]\n", null_str);
    print_status("Test 3", r_pf, r_ft);
    // Must print "(null)" normally

    /*==============================================================
    **  TEST 4: Multiple %s in one line
    ==============================================================*/
    printf("=== Test 4: multiple %%s ===\n");
    r_pf = printf("printf   : [%s] [%s] [%s]\n", "A", "B", "C");
    r_ft = ft_printf("ft_printf: [%s] [%s] [%s]\n", "A", "B", "C");
    print_status("Test 4", r_pf, r_ft);

    /*==============================================================
    **  TEST 5: %s between text
    ==============================================================*/
    printf("=== Test 5: %%s between text ===\n");
    r_pf = printf("printf   : Hello %s !\n", "World");
    r_ft = ft_printf("ft_printf: Hello %s !\n", "World");
    print_status("Test 5", r_pf, r_ft);

    /*==============================================================
    **  TEST 6: %s at the end of the string
    ==============================================================*/
    printf("=== Test 6: %%s at end ===\n");
    r_pf = printf("printf   : string=%s\n", "END");
    r_ft = ft_printf("ft_printf: string=%s\n", "END");
    print_status("Test 6", r_pf, r_ft);

    /*==============================================================
    **  TEST 7: Long string
    ==============================================================*/
    printf("=== Test 7: long string ===\n");
    r_pf = printf("printf   : %s\n",
        "Lorem ipsum dolor sit amet, consectetur adipiscing elit. "
        "Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua.");
    r_ft = ft_printf("ft_printf: %s\n",
        "Lorem ipsum dolor sit amet, consectetur adipiscing elit. "
        "Sed do eiusmod tempor incididunt ut labore et dolore magna aliqua.");
    print_status("Test 7", r_pf, r_ft);

    /*==============================================================
    **  TEST 8: Mixed NULL + normal strings
    ==============================================================*/
    printf("=== Test 8: mix NULL and normal ===\n");
    r_pf = printf("printf   : [%s] [%s]\n", null_str, "OK");
    r_ft = ft_printf("ft_printf: [%s] [%s]\n", null_str, "OK");
    print_status("Test 8", r_pf, r_ft);

    /*==============================================================
    **  TEST 9: Many %s in one line (stress test return value)
    ==============================================================*/
    printf("=== Test 9: many %%s ===\n");
    r_pf = printf("printf   : %s %s %s %s %s\n", "A", "BB", "CCC", "DDDD", "EEEEE");
    r_ft = ft_printf("ft_printf: %s %s %s %s %s\n", "A", "BB", "CCC", "DDDD", "EEEEE");
    print_status("Test 9", r_pf, r_ft);

    /*==============================================================
    **  TEST 10: consecutive %s without spaces
    ==============================================================*/
    printf("=== Test 10: consecutive %%s ===\n");
    r_pf = printf("printf   : [%s%s%s]\n", "A", "BC", "DEF");
    r_ft = ft_printf("ft_printf: [%s%s%s]\n", "A", "BC", "DEF");
    print_status("Test 10", r_pf, r_ft);














    /*==============================================================
    ** TEST 1: simple %i
    ==============================================================*/
    printf("=== Test 1: simple %%i ===\n");
    r_pf = printf("printf   : [%i]\n", 42);
    r_ft = ft_printf("ft_printf: [%i]\n", 42);
    print_status("Test 1", r_pf, r_ft);

    /*==============================================================
    ** TEST 2: negative integer
    ==============================================================*/
    printf("=== Test 2: negative number ===\n");
    r_pf = printf("printf   : [%i]\n", -42);
    r_ft = ft_printf("ft_printf: [%i]\n", -42);
    print_status("Test 2", r_pf, r_ft);

    /*==============================================================
    ** TEST 3: zero
    ==============================================================*/
    printf("=== Test 3: zero ===\n");
    r_pf = printf("printf   : [%i]\n", 0);
    r_ft = ft_printf("ft_printf: [%i]\n", 0);
    print_status("Test 3", r_pf, r_ft);

    /*==============================================================
    ** TEST 4: multiple %i in one call
    ==============================================================*/
    printf("=== Test 4: multiple %%i ===\n");
    r_pf = printf("printf   : [%i] [%i] [%i]\n", -1, 0, 1);
    r_ft = ft_printf("ft_printf: [%i] [%i] [%i]\n", -1, 0, 1);
    print_status("Test 4", r_pf, r_ft);

    /*==============================================================
    ** TEST 5: %i between text
    ==============================================================*/
    printf("=== Test 5: %%i between text ===\n");
    r_pf = printf("printf   : Number=%i is here.\n", 123);
    r_ft = ft_printf("ft_printf: Number=%i is here.\n", 123);
    print_status("Test 5", r_pf, r_ft);

    /*==============================================================
    ** TEST 6: %i at end
    ==============================================================*/
    printf("=== Test 6: %%i at end ===\n");
    r_pf = printf("printf   : End=%i", 777);
    r_ft = ft_printf("ft_printf: End=%i", 777);
    printf("\n"); // separation
    print_status("Test 6", r_pf, r_ft);

    /*==============================================================
    ** TEST 7: INT_MAX
    ==============================================================*/
    printf("=== Test 7: INT_MAX ===\n");
    r_pf = printf("printf   : [%i]\n", INT_MAX);
    r_ft = ft_printf("ft_printf: [%i]\n", INT_MAX);
    print_status("Test 7", r_pf, r_ft);

    /*==============================================================
    ** TEST 8: INT_MIN
    ==============================================================*/
    printf("=== Test 8: INT_MIN ===\n");
    r_pf = printf("printf   : [%i]\n", INT_MIN);
    r_ft = ft_printf("ft_printf: [%i]\n", INT_MIN);
    print_status("Test 8", r_pf, r_ft);

    /*==============================================================
    ** TEST 9: boundary values
    ==============================================================*/
    printf("=== Test 9: boundaries ===\n");
    r_pf = printf("printf   : [%i] [%i] [%i] [%i]\n", -10, -9, 9, 10);
    r_ft = ft_printf("ft_printf: [%i] [%i] [%i] [%i]\n", -10, -9, 9, 10);
    print_status("Test 9", r_pf, r_ft);

    /*==============================================================
    ** TEST 10: consecutive %i without spaces
    ==============================================================*/
    printf("=== Test 10: consecutive %%i ===\n");
    r_pf = printf("printf   : [%i%i%i]\n", -1, 0, 1);
    r_ft = ft_printf("ft_printf: [%i%i%i]\n", -1, 0, 1);
    print_status("Test 10", r_pf, r_ft);

    /*==============================================================
    ** TEST 11: Large positive & negative
    ==============================================================*/
    printf("=== Test 11: large numbers ===\n");
    r_pf = printf("printf   : [%i] [%i]\n", 987654321, -987654321);
    r_ft = ft_printf("ft_printf: [%i] [%i]\n", 987654321, -987654321);
    print_status("Test 11", r_pf, r_ft);

    /*==============================================================
    ** TEST 12: return value accuracy
    ==============================================================*/
    printf("=== Test 12: return value check ===\n");
    r_pf = printf("printf   : [%i] [%i]\n", -123456789, 123456789);
    r_ft = ft_printf("ft_printf: [%i] [%i]\n", -123456789, 123456789);
    print_status("Test 12", r_pf, r_ft);

    /*==============================================================
    ** TEST 13: multiple separate calls (catch static bugs)
    ==============================================================*/
    printf("=== Test 13: multiple separate calls ===\n");
    int sum_pf = 0;
    int sum_ft = 0;

    sum_pf += printf("printf   : [%i]\n", 1);
    sum_pf += printf("printf   : [%i]\n", 22);
    sum_pf += printf("printf   : [%i]\n", 333);

    sum_ft += ft_printf("ft_printf: [%i]\n", 1);
    sum_ft += ft_printf("ft_printf: [%i]\n", 22);
    sum_ft += ft_printf("ft_printf: [%i]\n", 333);

    print_status("Test 13 (sum of calls)", sum_pf, sum_ft);

























	/*==============================================================
    ** TEST 1: simple %u (small numbers)
    ==============================================================*/
    printf("=== Test 1: simple %%u ===\n");
    r_pf = printf("printf   : [%u]\n", 42u);
    r_ft = ft_printf("ft_printf: [%u]\n", 42u);
    print_status("Test 1", r_pf, r_ft);

    /*==============================================================
    ** TEST 2: zero
    ==============================================================*/
    printf("=== Test 2: zero ===\n");
    r_pf = printf("printf   : [%u]\n", 0u);
    r_ft = ft_printf("ft_printf: [%u]\n", 0u);
    print_status("Test 2", r_pf, r_ft);

    /*==============================================================
    ** TEST 3: medium-size numbers
    ==============================================================*/
    printf("=== Test 3: medium values ===\n");
    r_pf = printf("printf   : [%u]\n", 123456u);
    r_ft = ft_printf("ft_printf: [%u]\n", 123456u);
    print_status("Test 3", r_pf, r_ft);

    /*==============================================================
    ** TEST 4: UINT_MAX
    ==============================================================*/
    printf("=== Test 4: UINT_MAX ===\n");
    r_pf = printf("printf   : [%u]\n", UINT_MAX);
    r_ft = ft_printf("ft_printf: [%u]\n", UINT_MAX);
    print_status("Test 4", r_pf, r_ft);
    // UINT_MAX = 4294967295 on 32-bit unsigned

    /*==============================================================
    ** TEST 5: Passing negative numbers (undefined, but printf does it)
    ==============================================================*/
    printf("=== Test 5: negative values (auto-converted) ===\n");
    r_pf = printf("printf   : [%u] [%u] [%u]\n", -1, -42, -123456);
    r_ft = ft_printf("ft_printf: [%u] [%u] [%u]\n", -1, -42, -123456);
    print_status("Test 5", r_pf, r_ft);
    // Expected: negative numbers are converted (mod 2^32)
    // e.g. -1 becomes 4294967295

    /*==============================================================
    ** TEST 6: multiple %u in one call
    ==============================================================*/
    printf("=== Test 6: multiple %%u ===\n");
    r_pf = printf("printf   : [%u] [%u] [%u]\n", 1u, 22u, 333u);
    r_ft = ft_printf("ft_printf: [%u] [%u] [%u]\n", 1u, 22u, 333u);
    print_status("Test 6", r_pf, r_ft);

    /*==============================================================
    ** TEST 7: %u between text
    ==============================================================*/
    printf("=== Test 7: %%u between text ===\n");
    r_pf = printf("printf   : Value=%u OK!\n", 55555u);
    r_ft = ft_printf("ft_printf: Value=%u OK!\n", 55555u);
    print_status("Test 7", r_pf, r_ft);

    /*==============================================================
    ** TEST 8: %u at end of format
    ==============================================================*/
    printf("=== Test 8: %%u at the end ===\n");
    r_pf = printf("printf   : END=%u", 7777u);
    r_ft = ft_printf("ft_printf: END=%u", 7777u);
    printf("\n");
    print_status("Test 8", r_pf, r_ft);

    /*==============================================================
    ** TEST 9: consecutive %u without spaces
    ==============================================================*/
    printf("=== Test 9: consecutive %%u ===\n");
    r_pf = printf("printf   : [%u%u%u]\n", 1u, 22u, 333u);
    r_ft = ft_printf("ft_printf: [%u%u%u]\n", 1u, 22u, 333u);
    print_status("Test 9", r_pf, r_ft);

    /*==============================================================
    ** TEST 10: stress test with large values
    ==============================================================*/
    printf("=== Test 10: large values ===\n");
    r_pf = printf("printf   : [%u] [%u]\n", 4000000000u, 3000000000u);
    r_ft = ft_printf("ft_printf: [%u] [%u]\n", 4000000000u, 3000000000u);
    print_status("Test 10", r_pf, r_ft);

    /*==============================================================
    ** TEST 11: return value correctness
    ==============================================================*/
    printf("=== Test 11: return value check ===\n");
    r_pf = printf("printf   : [%u]\n", 1234567890u);
    r_ft = ft_printf("ft_printf: [%u]\n", 1234567890u);
    print_status("Test 11", r_pf, r_ft);

    /*==============================================================
    ** TEST 12: multiple separate calls (detect static bugs)
    ==============================================================*/
    printf("=== Test 12: multiple separate calls ===\n");


    sum_pf += printf("printf   : [%u]\n", 1u);
    sum_pf += printf("printf   : [%u]\n", 22u);
    sum_pf += printf("printf   : [%u]\n", UINT_MAX);

    sum_ft += ft_printf("ft_printf: [%u]\n", 1u);
    sum_ft += ft_printf("ft_printf: [%u]\n", 22u);
    sum_ft += ft_printf("ft_printf: [%u]\n", UINT_MAX);

    print_status("Test 12 (sum of calls)", sum_pf, sum_ft);









	/*==============================================================
	** TEST 1: simple %x
	==============================================================*/
	printf("=== Test 1: simple %%x ===\n");
	r_pf = printf("printf   : [%x]\n", 42);
	r_ft = ft_printf("ft_printf: [%x]\n", 42);
	print_status("Test 1", r_pf, r_ft);

	/*==============================================================
	** TEST 2: simple %X
	==============================================================*/
	printf("=== Test 2: simple %%X ===\n");
	r_pf = printf("printf   : [%X]\n", 42);
	r_ft = ft_printf("ft_printf: [%X]\n", 42);
	print_status("Test 2", r_pf, r_ft);

	/*==============================================================
	** TEST 3: zero
	==============================================================*/
	printf("=== Test 3: zero ===\n");
	r_pf = printf("printf   : [%x] [%X]\n", 0, 0);
	r_ft = ft_printf("ft_printf: [%x] [%X]\n", 0, 0);
	print_status("Test 3", r_pf, r_ft);

	/*==============================================================
	** TEST 4: petites valeurs
	==============================================================*/
	printf("=== Test 4: small values ===\n");
	r_pf = printf("printf   : [%x] [%x] [%x]\n", 1, 10, 15);
	r_ft = ft_printf("ft_printf: [%x] [%x] [%x]\n", 1, 10, 15);
	print_status("Test 4", r_pf, r_ft);

	/*==============================================================
	** TEST 5: limites importantes
	==============================================================*/
	printf("=== Test 5: important boundaries ===\n");
	r_pf = printf("printf   : [%x] [%x]\n", 16, 255);
	r_ft = ft_printf("ft_printf: [%x] [%x]\n", 16, 255);
	print_status("Test 5", r_pf, r_ft);

	/*==============================================================
	** TEST 6: UINT_MAX
	==============================================================*/
	printf("=== Test 6: UINT_MAX ===\n");
	r_pf = printf("printf   : [%x] [%X]\n", UINT_MAX, UINT_MAX);
	r_ft = ft_printf("ft_printf: [%x] [%X]\n", UINT_MAX, UINT_MAX);
	print_status("Test 6", r_pf, r_ft);

	/*==============================================================
	** TEST 7: valeurs négatives (comportement unsigned)
	==============================================================*/
	printf("=== Test 7: negative values (treated as unsigned) ===\n");
	r_pf = printf("printf   : [%x] [%x] [%x]\n", -1, -42, -123456);
	r_ft = ft_printf("ft_printf: [%x] [%x] [%x]\n", -1, -42, -123456);
	print_status("Test 7", r_pf, r_ft);
	/* printf convertit -1, -42, etc. en unsigned (mod 2^32) */

	/*==============================================================
	** TEST 8: multiple %x + %X dans une même ligne
	==============================================================*/
	printf("=== Test 8: multiple %%x / %%X in one line ===\n");
	r_pf = printf("printf   : [%x] [%X] [%x] [%X]\n", 1, 2, 255, 4096);
	r_ft = ft_printf("ft_printf: [%x] [%X] [%x] [%X]\n", 1, 2, 255, 4096);
	print_status("Test 8", r_pf, r_ft);

	/*==============================================================
	** TEST 9: %x dans du texte
	==============================================================*/
	printf("=== Test 9: %%x inside text ===\n");
	r_pf = printf("printf   : Value=%x, OK=%X!\n", 48879, 48879);
	r_ft = ft_printf("ft_printf: Value=%x, OK=%X!\n", 48879, 48879);
	print_status("Test 9", r_pf, r_ft);

	/*==============================================================
	** TEST 10: %x à la fin de la chaîne
	==============================================================*/
	printf("=== Test 10: %%x at end ===\n");
	r_pf = printf("printf   : end=%x", 3735928559u);
	r_ft = ft_printf("ft_printf: end=%x", 3735928559u);
	printf("\n");
	print_status("Test 10", r_pf, r_ft);

	/*==============================================================
	** TEST 11: %x / %X consécutifs sans espaces
	==============================================================*/
	printf("=== Test 11: consecutive %%x / %%X ===\n");
	r_pf = printf("printf   : [%x%X%x]\n", 10, 11, 12);
	r_ft = ft_printf("ft_printf: [%x%X%x]\n", 10, 11, 12);
	print_status("Test 11", r_pf, r_ft);

	/*==============================================================
	** TEST 12: gros nombres pour stress test
	==============================================================*/
	printf("=== Test 12: large values ===\n");
	r_pf = printf("printf   : [%x] [%X]\n", 4000000000u, 3000000000u);
	r_ft = ft_printf("ft_printf: [%x] [%X]\n", 4000000000u, 3000000000u);
	print_status("Test 12", r_pf, r_ft);

	/*==============================================================
	** TEST 13: plusieurs appels séparés (détecter bug de static)
	==============================================================*/
	printf("=== Test 13: multiple separate calls ===\n");
	{
		

		sum_pf = 0;
		sum_ft = 0;
		sum_pf += printf("printf   : [%x]\n", 1);
		sum_pf += printf("printf   : [%x]\n", 255);
		sum_pf += printf("printf   : [%X]\n", 4096);

		sum_ft += ft_printf("ft_printf: [%x]\n", 1);
		sum_ft += ft_printf("ft_printf: [%x]\n", 255);
		sum_ft += ft_printf("ft_printf: [%X]\n", 4096);

		print_status("Test 13 (sum of calls)", sum_pf, sum_ft);
	}






	











	int x = 42;
	int *ptr = &x;
	int **pptr = &ptr;

	/*==============================================================
	** TEST 1: NULL pointer
	==============================================================*/
	printf("=== Test 1: NULL pointer ===\n");
	r_pf = printf("printf   : [%p]\n", NULL);
	r_ft = ft_printf("ft_printf: [%p]\n", NULL);
	print_status("Test 1", r_pf, r_ft);

	/*==============================================================
	** TEST 2: pointer to int
	==============================================================*/
	printf("=== Test 2: pointer to int ===\n");
	r_pf = printf("printf   : [%p]\n", ptr);
	r_ft = ft_printf("ft_printf: [%p]\n", ptr);
	print_status("Test 2", r_pf, r_ft);

	/*==============================================================
	** TEST 3: pointer to pointer (double pointer)
	==============================================================*/
	printf("=== Test 3: pointer to pointer ===\n");
	r_pf = printf("printf   : [%p]\n", pptr);
	r_ft = ft_printf("ft_printf: [%p]\n", pptr);
	print_status("Test 3", r_pf, r_ft);

	/*==============================================================
	** TEST 4: pointer to malloc'd memory
	==============================================================*/
	printf("=== Test 4: malloc pointer ===\n");
	int *m = malloc(sizeof(int));
	*m = 1234;
	r_pf = printf("printf   : [%p]\n", m);
	r_ft = ft_printf("ft_printf: [%p]\n", m);
	print_status("Test 4", r_pf, r_ft);
	free(m);

	/*==============================================================
	** TEST 5: pointer inside arrays
	==============================================================*/
	printf("=== Test 5: array elements addresses ===\n");
	int arr[3] = {1, 2, 3};
	r_pf = printf("printf   : [%p] [%p] [%p]\n", &arr[0], &arr[1], &arr[2]);
	r_ft = ft_printf("ft_printf: [%p] [%p] [%p]\n", &arr[0], &arr[1], &arr[2]);
	print_status("Test 5", r_pf, r_ft);

	/*==============================================================
	** TEST 6: multiple %p in one line
	==============================================================*/
	printf("=== Test 6: multiple %%p ===\n");
	r_pf = printf("printf   : [%p] [%p]\n", &x, ptr);
	r_ft = ft_printf("ft_printf: [%p] [%p]\n", &x, ptr);
	print_status("Test 6", r_pf, r_ft);

	/*==============================================================
	** TEST 7: %p inside text
	==============================================================*/
	printf("=== Test 7: %%p inside text ===\n");
	r_pf = printf("printf   : Address=%p OK!\n", ptr);
	r_ft = ft_printf("ft_printf: Address=%p OK!\n", ptr);
	print_status("Test 7", r_pf, r_ft);

	/*==============================================================
	** TEST 8: %p at end of string
	==============================================================*/
	printf("=== Test 8: %%p at end ===\n");
	r_pf = printf("printf   : pointer=%p", ptr);
	r_ft = ft_printf("ft_printf: pointer=%p", ptr);
	printf("\n");
	print_status("Test 8", r_pf, r_ft);

	/*==============================================================
	** TEST 9: random address cast
	==============================================================*/
	printf("=== Test 9: random casted address ===\n");
	r_pf = printf("printf   : [%p]\n", (void *)0x12345678ABCDEF);
	r_ft = ft_printf("ft_printf: [%p]\n", (void *)0x12345678ABCDEF);
	print_status("Test 9", r_pf, r_ft);

	/*==============================================================
	** TEST 10: multiple separate calls (check counter correctness)
	==============================================================*/
	printf("=== Test 10: separate calls ===\n");
	{
		

		sum_pf += printf("printf   : [%p]\n", ptr);
		sum_pf += printf("printf   : [%p]\n", &x);

		sum_ft += ft_printf("ft_printf: [%p]\n", ptr);
		sum_ft += ft_printf("ft_printf: [%p]\n", &x);

		print_status("Test 10 (sum)", sum_pf, sum_ft);
	}
	/*==============================================================
	** TEST 11: NULL
	==============================================================*/
	printf("=== Test 11: NULL ===\n");
	{
		

		sum_pf += printf(0);
		sum_pf += printf(NULL);

		sum_ft += ft_printf(0);
		sum_ft += ft_printf(NULL);

		print_status("Test 11 (sum)", sum_pf, sum_ft);
	}




    return (0); 
}


