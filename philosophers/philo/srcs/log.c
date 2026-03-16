/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:50:37 by gpelmard          #+#    #+#             */
/*   Updated: 2026/03/16 14:52:00 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
** Print one synchronized state line for a philosopher.
**
** Why print_mutex is mandatory:
** - Without it, lines from different threads can interleave and become
**   unreadable/corrupted.
**
** Why we check simulation_stopped() while holding print_mutex:
** - Ensures "check + print" happens atomically from a logging perspective.
** - Prevents printing late actions after a global stop was requested.
**
** Output format follows project convention:
**   <elapsed_ms> <philo_id> <message>
*/
void	print_state(t_philo *philo, const char *msg)
{
	t_rules	*rules;

	rules = philo->rules;
	pthread_mutex_lock(&rules->print_mutex);
	if (simulation_stopped(rules) == 0)
		printf("%ld %d %s\n", time_since_start_ms(rules), philo->id, msg);
	pthread_mutex_unlock(&rules->print_mutex);
}

/*
** Print death message once, without passer par print_state(),
** because print_state() blocks messages after stop_simulation = 1.
*/
void	print_death(t_philo *philo)
{
	pthread_mutex_lock(&philo->rules->print_mutex);
	printf("%ld %d died\n", time_since_start_ms(philo->rules), philo->id);
	pthread_mutex_unlock(&philo->rules->print_mutex);
}
