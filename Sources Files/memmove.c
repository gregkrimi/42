#include "libft.h"
// if src est avant dest  on copie en reculant depuis la fin de src
// if src est apres dest c est bon on copie normalement du debut a la fin
// attention l element a l index n est exclus
void    *ft_memmove(void *dst, const void * src, size_t n)
{
    unsigned char   *d;
    unsigned char   *s;
    size_t          i;

    d = (unsigned char *)dst;
    s = (unsigned  char *)src;
    i = 0;

    if (dst == NULL && src == NULL)
    {
        return (NULL);
    }
        if (dst < src)
        {
            while (i < n)
            {
                d[i] = s[i];
                i++;
            }
        }
        else
        {
            i = n;
            while (i > 0)
            {
                i--;
                d[i] = s[i];
                
            }
        }
    return (dst);
}