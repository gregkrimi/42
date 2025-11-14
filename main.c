#include "libft.h"
#include <stdio.h>

int main(void)
{
    char word_memset[] = "Hello";
    char    char_memset;
    int     number_memset;

	char	word_bzero[] = "I Am Batman";
	int		number_bzero = 5;

    number_memset = 2;
    char_memset = 'w';

    printf("\n\nft_isalpha = %d\n\n", ft_isalpha('@'));

    printf("\n\n ft_isdigit = %d\n\n", ft_isdigit('1'));

    printf("\n\nft_isalnum = %d\n\n", ft_isalnum('@'));

    printf("\n\nft_isascii = %d\n\n", ft_isascii('$'));

    printf("\n\n ft_isprint = %d\n\n", ft_isprint('\t'));

    printf("\n\nft_strlen = %ld\n\n", ft_strlen("I am batman"));

    printf("\n\nft_memset\nremplace les %d premieres lettres de \"%s\" par %c",number_memset, word_memset, char_memset);
    printf(" = %s\n\n", (char *)ft_memset(word_memset, char_memset, number_memset));

	printf("\n\nft_bzero\nremplace les %d premieres lettres de \"%s\" par NULL",number_bzero, word_bzero);
    ft_bzero(word_bzero, number_bzero);
	printf(" = %s\n", word_bzero + number_bzero);


    return (0);
}