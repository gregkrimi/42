/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   meal2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:50:47 by gpelmard          #+#    #+#             */
/*   Updated: 2026/03/16 14:50:48 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
** Return 1 only when every philosopher reached must_eat_count.
**
** Behavior:
** - if must_eat_count is not set (< 0), this condition is disabled -> return 0
** - otherwise, scan all philosophers and compare meals_eaten under lock via
**   get_meals_eaten()
**
** This helper is used by the monitor to stop the simulation cleanly when the
** optional meal objective is fully reached.
*/
int	everyone_ate_enough(t_rules *rules)
{
	int	i;

	if (rules->must_eat_count < 0)
		return (0);
	i = 0;
	while (i < rules->philosopher_count)
	{
		if (get_meals_eaten(&rules->philos[i]) < rules->must_eat_count)
			return (0);
		i++;
	}
	return (1);
}
