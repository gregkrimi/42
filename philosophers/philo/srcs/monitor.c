/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:50:51 by gpelmard          #+#    #+#             */
/*   Updated: 2026/03/16 14:50:52 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
** Check whether philosopher i has reached starvation timeout.
**
** Condition:
**   current_time - last_meal >= time_to_die
**
** If true, this function triggers global stop and prints the death message.
** Returns 1 when a death was detected, 0 otherwise.
*/
static int	check_death_and_stop(t_rules *rules, int i)
{
	long	now;
	long	last_meal;

	now = current_time_ms();
	last_meal = get_last_meal(&rules->philos[i]);
	if (now >= 0 && now - last_meal >= rules->time_to_die)
	{
		set_simulation_stop(rules, 1);
		print_death(&rules->philos[i]);
		return (1);
	}
	return (0);
}

/*
** Iterate over all philosophers and stop as soon as one death is found.
**
** The extra simulation_stopped() check avoids unnecessary work once a stop
** was already requested by another thread/context.
*/
static int	scan_for_death(t_rules *rules)
{
	int	i;

	i = 0;
	while (i < rules->philosopher_count && !simulation_stopped(rules))
	{
		if (check_death_and_stop(rules, i))
			return (1);
		i++;
	}
	return (0);
}

/*
** Main monitor loop executed by the main thread.
**
** Responsibilities:
** - detect starvation and end simulation
** - detect "everyone ate enough" condition (optional argument)
**
** Polling interval uses a short usleep to stay reactive while not busy-waiting.
*/
void	monitor_simulation(t_rules *rules)
{
	while (!simulation_stopped(rules))
	{
		if (scan_for_death(rules))
			return ;
		if (everyone_ate_enough(rules) == 1)
		{
			set_simulation_stop(rules, 1);
			return ;
		}
		usleep(200);
	}
}
