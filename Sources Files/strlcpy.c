#include "libft.h"

size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize)
{
	size_t len_src;

	
	len_src = ft_strlen(src);
	if (dstsize == 0)
		return (len_src);
	if (src == NULL)
		return (0);
	if (dstsize > len_src + 1)
	{
		ft_memcpy(dst, src, len_src);
	}
	else if (dstsize <= len_src)
	{
		ft_memcpy(dst, src, dstsize - 1);
	}
	dst[dstsize] = '\0';
	return (len_src);
}