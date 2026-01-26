#include "libft.h"

int	ft_is_valid_int(long nb)
{
	if (nb >= INT_MIN && nb <= INT_MAX)
		return (1);
	return (0); 
}