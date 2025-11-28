#include "libft.h"
#include <stdio.h>

char    f_upper(unsigned int i, char c)
{
    (void)i;                 // On n'utilise pas l'index ici
    return (ft_toupper(c));  // Simple : transforme en majuscule
}

void    f_upper_void(unsigned int i, char *c)
{
    (void)i;
    if (*c >= 'a' && *c <= 'z')
        *c = *c - 32;                 // On n'utilise pas l'index ici
    return;
}
int main(void)
{
    
    char word_memset[] = "Hello";
    char    char_memset = 'w';
    int     number_memset = 2;

	char	word_bzero[] = "I Am Batman";
	int		number_bzero = 5;

	char	src_memcpy[] = "Batman";
	char	dst_memcpy[50];
	int		number_memcpy = 5;

    char    src_memmove[] = "123456";
    int     number_memmove = 4;
    int     from_memmove = 2;
    int     to_memmove = 0;

    char dst20[20];
    char dst5[5];
    //char dst0[0];
    const char *src = "Hello World!";

    char dst2[20] = "Hello ";
    char src2[] = "World!";
    //char dst5_2[5] = "Hello ";
    //char dst0_2[0] = "Hello ";

    char toupper = 'b';
    char tolower = 'G';

    char strchr_str[] = "Hello World!";
	char strchr_char = 'W';
    
	char strrchr_str[] = "Hello World!";
	char strrchr_char = 'o';

	char strncmp1[] = "Hello World!";
	char strncmp2[] = "Hello There!";
	size_t  strncmp_n = 5;
	
    char memchr_str[] = "Bonjour!";

    

    //number_memset = 2;
    //char_memset = 'w';

    printf("\n\nft_isalpha = %d\n\n", ft_isalpha('@'));

    printf("\n\n ft_isdigit = %d\n\n", ft_isdigit('1'));

    printf("\n\nft_isalnum = %d\n\n", ft_isalnum('@'));

    printf("\n\nft_isascii = %d\n\n", ft_isascii('$'));

    printf("\n\n ft_isprint = %d\n\n", ft_isprint('\t'));

    printf("\n\nft_strlen = %ld\n\n", ft_strlen("I am batman"));

    printf("\n\nft_memset\nremplace les %d premiers octets de \"%s\" par \'%c\'",number_memset, word_memset, char_memset);
    printf(" = %s\n\n", (char *)ft_memset(word_memset, char_memset, number_memset));

	printf("\n\nft_bzero\nremplace les %d premiers octets de \"%s\" par NULL",number_bzero, word_bzero);
    ft_bzero(word_bzero, number_bzero);
	printf(" = %s\n", word_bzero + number_bzero);


	printf("\n\ncopie les %d premiers octets de src dans dst\navant ; src = %s, dst = %s\n",number_memcpy, src_memcpy, dst_memcpy);
	ft_memcpy(dst_memcpy, src_memcpy, number_memcpy);
	printf("apres ; src = %s, dst = %s\n", src_memcpy, dst_memcpy);

    printf("\n\nsrc_memmove = %s\n", src_memmove);
    printf("Copy %d characters ", number_memmove);
    printf("To index %d (%c) ",to_memmove, src_memmove[to_memmove]);
    printf("From index %d (%c)\n",from_memmove, src_memmove[from_memmove]);



    ft_memmove(src_memmove + to_memmove, src_memmove + from_memmove, number_memmove);
    printf("src_memmove = %s\n\n", src_memmove);

    char    src_memmove2[] = "123456";
    number_memmove = 4;
    from_memmove = 0;
    to_memmove = 2;

    printf("\nsrc_memmove = %s\n", src_memmove2);
    printf("Copy %d characters ", number_memmove);
    printf("To index %d (%c) ",to_memmove, src_memmove2[to_memmove]);
    printf("From index %d (%c)\n",from_memmove, src_memmove2[from_memmove]);

    ft_memmove(src_memmove2 + to_memmove, src_memmove2 + from_memmove, number_memmove);
    printf("src_memmove = %s\n\n", src_memmove2);

    printf("ft_strlcpy dstsize 20: copied %zu characters\n", ft_strlcpy(dst20, src, 20));
    printf("Result: %s\n", dst20);
    printf("ft_strlcpy dstsize 5: copied %zu characters\n", ft_strlcpy(dst5, src, 5));
    printf("Result: %s\n\n", dst5);
    //printf("ft_strlcpy dstsize 0: copied %zu characters\n", ft_strlcpy(dst0, src, 0));
    //printf("Result: %s\n\n", dst0);

    printf("ft_strlcat dstsize 20: copied %zu characters\n", ft_strlcat(dst2, src2, 20));
    printf("Result: %s\n\n", dst2);
    //printf("ft_strlcat dstsize 5: copied %zu characters\n", ft_strlcat(dst5_2, src2, 5));
    //printf("Result: %s\n", dst5_2);
    //printf("ft_strlcat dstsize 0: copied %zu characters\n", ft_strlcat(dst0_2, src2, 0));
    //printf("Result: %s\n\n", dst0_2); 
    
    printf("ft_toupper of '%c' is '%c'\n\n", toupper, ft_toupper(toupper));
    
    printf("ft_tolower of '%c' is '%c'\n\n", tolower, ft_tolower(tolower));

	printf("ft_strchr in \"%s\" for '%c' is \"%s\"\n", strchr_str, strchr_char, ft_strchr(strchr_str, strchr_char));
	printf("ft_strchr in \"%s\" for '%c' is \"%s\"\n", strchr_str, '\0', ft_strchr(strchr_str, '\0'));
	printf("ft_strchr in \"%s\" for '%c' is \"%s\"\n", strchr_str, 'z', ft_strchr(strchr_str, 'z'));

	printf("\nft_strrchr in \"%s\" for '%c' is \"%s\"\n", strrchr_str, strrchr_char, ft_strrchr(strrchr_str, strrchr_char));
	printf("ft_strrchr in \"%s\" for '%c' is \"%s\"\n", strrchr_str, '\0', ft_strrchr(strrchr_str, '\0'));
	printf("ft_strrchr in \"%s\" for '%c' is \"%s\"\n", strrchr_str, 'z', ft_strrchr(strrchr_str, 'z'));

	printf("\nft_strncmp between \"%s\" and \"%s\" for first %zu characters is %d", strncmp1, strncmp2, strncmp_n, ft_strncmp(strncmp1, strncmp2, strncmp_n));
	printf("\nft_strncmp between \"%s\" and \"%s\" for first %d characters is %d", strncmp1, strncmp2, 10, ft_strncmp(strncmp1, strncmp2, 10));
	printf("\nft_strncmp between \"%s\" and \"%s\" for first %d characters is %d\n", strncmp2, strncmp1, 10, ft_strncmp(strncmp2, strncmp1, 10));

    printf("\nft_memchr in \"%s\" for 'o' is \"%s\"\n", memchr_str, (char *)ft_memchr(memchr_str, 'o', ft_strlen(memchr_str)));
    printf("ft_memchr in \"%s\" for 'z' is \"%s\"\n", memchr_str, (char *)ft_memchr(memchr_str, 'z', ft_strlen(memchr_str)));
    printf("ft_memchr in \"%s\" for 'o' with n=1 is \"%s\"\n", memchr_str, (char *)ft_memchr(memchr_str, 'o', 1));
    printf("ft_memchr in \"%s\" for 'o' with n=4 is \"%s\"\n", memchr_str, (char *)ft_memchr(memchr_str, 'o', 4));

    printf("\nft_memcmp between \"%s\" and \"%s\" for first %d characters is %d", "Hello", "Hello", 5, ft_memcmp("Hello", "Hello", 5));
    printf("\nft_memcmp between \"%s\" and \"%s\" for first %d characters is %d", "Hello", "Hella", 5, ft_memcmp("Hello", "Hella", 5));
    printf("\nft_memcmp between \"%s\" and \"%s\" for first %d characters is %d", "Hella", "Hello", 5, ft_memcmp("Hella", "Hello", 5));
    printf("\nft_memcmp between \"%s\" and \"%s\" for first %d characters is %d\n", "Hello", "Hella", 3, ft_memcmp("Hello", "Hella", 3));   

    printf("\nft_strnstr in \"%s\" for \"%s\" with len=%d is \"%s\"\n", "Hello World", "World", 11, ft_strnstr("Hello World", "World", 11));
    printf("ft_strnstr in \"%s\" for \"%s\" with len=%d is \"%s\"\n", "Hello World", "World", 7, ft_strnstr("Hello World", "World", 7));
    printf("ft_strnstr in \"%s\" for \"%s\" with len=%d is \"%s\"\n", "Hello World", "", 5, ft_strnstr("Hello World", "", 5));
    printf("ft_strnstr in \"%s\" for \"%s\" with len=%d is \"%s\"\n", "Hello World", "Hello World!!!", 20, ft_strnstr("Hello World", "Hello World!!!", 20));
    
    printf("\nft_atoi of \"%s\" is %d\n", "   -1234abc", ft_atoi("   -1234abc"));
    printf("ft_atoi of \"%s\" is %d\n", "42 is the answer", ft_atoi("42 is the answer"));
    printf("ft_atoi of \"%s     \" is %d\n", "   +0", ft_atoi("   +0"));
    printf("ft_atoi of \"%s\" is %d\n", "   -00123", ft_atoi("   -00123"));
    printf("ft_atoi of \"%s is %d\n", "abc123", ft_atoi("abc123")); 

    printf("\nft_calloc for count=%d and size=%lu\n", 5, sizeof(int));
    int *arr;
    
    arr = ft_calloc(5, sizeof(int));
    if (arr == NULL)
    {
        printf("ft_calloc failed\n");
        return (1);
    }
    for (int i = 0; i < 5; i++)
    {
        printf("arr[%d] = %d\n", i, arr[i]);
    }
    free(arr);

    printf("\nft_strdup of \"%s\"\n", "Hello, 42!");
    char *dup_str = ft_strdup("Hello, 42!");
    if (dup_str == NULL)
    {
        printf("ft_strdup failed\n");
        return (1);
    }
    printf("Duplicated string: \"%s\"\n", dup_str);
    free(dup_str);
    

    printf("\nft_substr of \"%s\" from index %d with length %d\n", "Hello, 42!", 7, 2);
    char *substr = ft_substr("Hello, 42!", 7, 2);
    if (substr == NULL)
    {
        printf("ft_substr failed\n");
        return (1);
    }
    printf("Substring: \"%s\"\n", substr);
    free(substr);

    printf("\nft_strjoin of \"%s\" and \"%s\"\n", "Hello, ", "42!");
    char *joined = ft_strjoin("Hello, ", "42!");
    if (joined == NULL)
    {
        printf("ft_strjoin failed\n");
        return (1);
    }
    printf("Joined string: \"%s\"\n", joined);
    free(joined);   

    printf("\nft_strtrim of \"%s\" with set \"%s\"\n", "  Hello, 42!  ", " ");
    char *trimmed = ft_strtrim("  Hello, 42!  ", " ");
    if (trimmed == NULL)
    {
        printf("ft_strtrim failed\n");
        return (1);
    }
    printf("Trimmed string: \"%s\"\n", trimmed);
    free(trimmed);

    printf("\nft_split of \"%s\" by '%c'\n", "_HelloBoy_I_Am_Batman_", '_');
    char **split = ft_split("_HelloBoy_I_Am_Batman_", '_');
    if (split == NULL)
    {
        printf("ft_split failed\n");
        return (1);
    }
    for (int i = 0; split[i] != NULL; i++)
    {
        printf("split[%d]: \"%s\"\n", i, split[i]);
        free(split[i]);
    }
    free(split);


    printf("\n\nft_itoa of %d\n", 0);
    char *itoa_str = ft_itoa(0);
    if (itoa_str == NULL)
    {
        printf("ft_itoa failed\n");
        return (1);
    }
    printf("Converted string: \"%s\"\n", itoa_str);
    free(itoa_str); 



    printf("\nft_strmapi of \"%s\" with function to uppercase\n", "abcdef");
    char *strmapi_str = ft_strmapi("abcdef", f_upper);
    if (strmapi_str == NULL)
    {
        printf("ft_strmapi failed\n");
        return (1);
    }
    printf("Mapped string: \"%s\"\n\n", strmapi_str);
    free(strmapi_str); 



    char    str_riteri[20] = "Hello Batman";
    printf("ft_striteri of \"%s\" with f_upper = ", str_riteri); 
    ft_striteri(str_riteri, f_upper_void);
    printf("\"%s\"\n\n", str_riteri);

    printf("ft_putchar_fd de \"B\"  sur fd1 = \n");
    ft_putchar_fd('B', 1);
    printf("\nft_putchar_fd de \"B\"  sur fd2 = \n");
    ft_putchar_fd('B', 2);
    
    printf("\n\nft_putstr_fd de \" Baby Bat\" With fd = 1\n");
    ft_putendl_fd("Baby Jok", 1);
    printf("\nft_putstr_fd de \" Baby Bat\" With fd = 2\n");
    ft_putendl_fd("Baby Jok", 2);

    printf("\n\nwrite \"256\" at screen with putnbr_fd on fd = 1\n");
    ft_putnbr_fd(256, 1);
    return (0);
}