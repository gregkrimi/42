/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_check_duplicate_str.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 14:08:28 by gpelmard          #+#    #+#             */
/*   Updated: 2026/02/16 14:00:21 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_check_duplicate(char **tab, int start_index)
{
	int		i;
	int		j;

	i = start_index;
	while (tab[i])
	{
		j = i + 1;
		while (tab[j])
		{
			if (ft_l_atoi(tab[i]) == ft_l_atoi(tab[j]))
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}
