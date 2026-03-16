/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:50:31 by gpelmard          #+#    #+#             */
/*   Updated: 2026/03/16 14:50:32 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
** Reset runtime fields before any allocation/init call.
**
** Why:
** - init_simulation() may fail in the middle.
** - cleanup_simulation() must know exactly what is initialized.
**
** This function puts pointers to NULL and "ready" flags to 0 so cleanup
** can be called safely even after a partial initialization.
*/
static void	reset_runtime_state(t_rules *rules)
{
	rules->stop_simulation = 0;
	rules->philos = NULL;
	rules->forks = NULL;
	rules->stop_mutex_ready = 0;
	rules->print_mutex_ready = 0;
	rules->meal_mutex_ready = 0;
}

/*
** Initialize shared mutexes used by the whole simulation.
**
** Order:
** 1) stop_mutex
** 2) print_mutex
** 3) meal_mutex
**
** On failure after the first mutex, cleanup_simulation() is called to avoid
** leaking initialized resources.
*/
static int	init_global_mutexes(t_rules *rules)
{
	if (pthread_mutex_init(&rules->stop_mutex, NULL) != 0)
		return (print_error("stop mutex init failed"));
	rules->stop_mutex_ready = 1;
	if (pthread_mutex_init(&rules->print_mutex, NULL) != 0)
		return (cleanup_simulation(rules),
			print_error("print mutex init failed"));
	rules->print_mutex_ready = 1;
	if (pthread_mutex_init(&rules->meal_mutex, NULL) != 0)
		return (cleanup_simulation(rules),
			print_error("meal mutex init failed"));
	rules->meal_mutex_ready = 1;
	return (0);
}

/*
** Capture start timestamp and seed each philosopher last_meal_ms.
**
** The monitor compares current time against last_meal_ms to detect deaths.
** At simulation start, every philosopher is considered to have "just eaten"
** at start_time_ms, which becomes the common reference.
*/
static int	set_initial_meal_times(t_rules *rules)
{
	int	i;

	rules->start_time_ms = current_time_ms();
	if (rules->start_time_ms < 0)
		return (cleanup_simulation(rules), print_error("gettimeofday failed"));
	i = 0;
	while (i < rules->philosopher_count)
	{
		rules->philos[i].last_meal_ms = rules->start_time_ms;
		i++;
	}
	return (0);
}

/*
** Initialize all mandatory runtime resources for philosophers.
**
** Flow:
** 1) reset runtime state
** 2) init shared mutexes
** 3) init fork mutex array
** 4) init philosopher table
** 5) set initial timing data
**
** Returns 0 on success, 1 on any error.
*/
int	init_simulation(t_rules *rules)
{
	reset_runtime_state(rules);
	if (init_global_mutexes(rules) != 0)
		return (1);
	if (init_forks(rules) != 0)
		return (cleanup_simulation(rules), 1);
	if (init_philos(rules) != 0)
		return (cleanup_simulation(rules), 1);
	return (set_initial_meal_times(rules));
}
