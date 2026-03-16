/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:51:04 by gpelmard          #+#    #+#             */
/*   Updated: 2026/03/16 14:51:05 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
** Destroy and free the fork mutex array when it exists.
**
** Each fork is one pthread mutex. We destroy each initialized element, then
** free the array and reset the pointer to NULL to prevent double free later.
*/
static void	cleanup_forks_array(t_rules *rules)
{
	int	i;

	if (!rules->forks)
		return ;
	i = 0;
	while (i < rules->philosopher_count)
	{
		pthread_mutex_destroy(&rules->forks[i]);
		i++;
	}
	free(rules->forks);
	rules->forks = NULL;
}

/*
** Destroy global mutexes only if they were successfully initialized.
**
** The *_ready flags are required because cleanup may run after partial init.
** Resetting flags to 0 keeps cleanup idempotent and safer on repeated calls.
*/
static void	cleanup_global_mutexes(t_rules *rules)
{
	if (rules->print_mutex_ready)
	{
		pthread_mutex_destroy(&rules->print_mutex);
		rules->print_mutex_ready = 0;
	}
	if (rules->stop_mutex_ready)
	{
		pthread_mutex_destroy(&rules->stop_mutex);
		rules->stop_mutex_ready = 0;
	}
	if (rules->meal_mutex_ready)
	{
		pthread_mutex_destroy(&rules->meal_mutex);
		rules->meal_mutex_ready = 0;
	}
}

/*
** Thread-safe getter for stop_simulation.
**
** Access is protected by stop_mutex so all threads observe a synchronized
** state without data races.
*/
int	simulation_stopped(t_rules *rules)
{
	int	value;

	pthread_mutex_lock(&rules->stop_mutex);
	value = rules->stop_simulation;
	pthread_mutex_unlock(&rules->stop_mutex);
	return (value);
}

/*
** Thread-safe setter for stop_simulation.
**
** Used by monitor or lifecycle code to request a global stop visible
** consistently by all philosopher threads.
*/
void	set_simulation_stop(t_rules *rules, int value)
{
	pthread_mutex_lock(&rules->stop_mutex);
	rules->stop_simulation = value;
	pthread_mutex_unlock(&rules->stop_mutex);
}

/*
** Centralized resource teardown for the simulation.
**
** Order:
** 1) forks mutex array
** 2) philosopher array
** 3) global mutexes
**
** Safe for partial initialization thanks to NULL checks and ready flags.
*/
void	cleanup_simulation(t_rules *rules)
{
	cleanup_forks_array(rules);
	destroy_philos(rules);
	cleanup_global_mutexes(rules);
}
