/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:51:01 by gpelmard          #+#    #+#             */
/*   Updated: 2026/03/16 14:51:02 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
** Small desync delay to reduce fork contention when N is odd.
**
** Why:
** - With an odd number of philosophers, lock attempts can stay aligned.
** - A tiny delay after thinking spreads lock attempts over time.
*/
void	thinking_desync(t_philo *philo)
{
	long	delay;

	if (philo->rules->philosopher_count % 2 == 0)
		return ;
	delay = philo->rules->time_to_eat / 2;
	if (delay < 1)
		delay = 1;
	smart_sleep(delay, philo->rules);
}
