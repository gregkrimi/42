/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:51:09 by gpelmard          #+#    #+#             */
/*   Updated: 2026/03/16 14:51:10 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
** Return current wall-clock time in milliseconds.
**
** gettimeofday gives:
** - tv_sec  : whole seconds
** - tv_usec : microseconds inside current second
**
** Conversion to milliseconds:
**   tv_sec * 1000 + tv_usec / 1000
**
** Returns -1 only if gettimeofday fails.
*/
long	current_time_ms(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) != 0)
		return (-1);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000L);
}

/*
** Return elapsed milliseconds since simulation start.
**
** start_time_ms is captured once in init_simulation().
** This helper standardizes timestamp printing in logs.
*/
long	time_since_start_ms(t_rules *rules)
{
	long	now;

	now = current_time_ms();
	if (now < 0)
		return (0);
	return (now - rules->start_time_ms);
}

/*
** Sleep for approximately duration_ms while staying reactive.
**
** Why not a single usleep(duration_ms * 1000)?
** - A long sleep would not react quickly if stop_simulation is set.
** - We want threads to wake up frequently and check stop condition.
**
** Strategy:
** - record start time
** - loop in small chunks (200 microseconds)
** - break when elapsed time reached OR simulation stopped
*/
void	smart_sleep(long duration_ms, t_rules *rules)
{
	long	start;
	long	now;

	start = current_time_ms();
	if (start < 0)
		return ;
	while (!simulation_stopped(rules))
	{
		now = current_time_ms();
		if (now < 0 || now - start >= duration_ms)
			break ;
		usleep(200);
	}
}
