/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_utils.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 22:17:46 by nlouis-a          #+#    #+#             */
/*   Updated: 2025/11/20 22:17:46 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	ftpf_putnchar(char c, int n)
{
	int	total;

	total = 0;
	while (n > 0)
	{
		if (write(1, &c, 1) < 0)
			return (-1);
		total++;
		n--;
	}
	return (total);
}

static size_t	ftpf_ulen(unsigned long n, size_t base_len)
{
	size_t	len;

	len = 1;
	while (n >= base_len)
	{
		n /= base_len;
		len++;
	}
	return (len);
}

char	*ftpf_utoa_base(unsigned long n, const char *base)
{
	size_t			base_len;
	size_t			len;
	char			*str;

	base_len = ft_strlen(base);
	if (base_len < 2)
		return (NULL);
	len = ftpf_ulen(n, base_len);
	str = (char *)ft_calloc(len + 1, sizeof(char));
	if (!str)
		return (NULL);
	while (len--)
	{
		str[len] = base[n % base_len];
		n /= base_len;
	}
	return (str);
}
