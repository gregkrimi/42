#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t dstsize)
{
	size_t len_dst;
	size_t len_src;
	size_t len_available;

	len_dst = ft_strlen(dst);
	len_src = ft_strlen(src);
	len_available = dstsize - len_dst;
	if (dstsize <= len_dst)
		return (dstsize + len_src);
	
}