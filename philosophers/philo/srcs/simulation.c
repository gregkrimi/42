/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:50:57 by gpelmard          #+#    #+#             */
/*   Updated: 2026/03/16 14:50:58 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
** Thread routine executed by each philosopher.
**
** Current pedagogical version:
** - small stagger for even IDs to reduce immediate contention
** - special path for the 1-philosopher case
** - run in a loop until global stop is requested
*/
void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		usleep(1000);
	if (philo->rules->philosopher_count == 1)
		return (single_philo_case(philo), NULL);
	while (!simulation_stopped(philo->rules))
	{
		if (!take_forks(philo))
			break ;
		eat_once(philo);
		drop_forks(philo);
		print_state(philo, "is sleeping");
		smart_sleep(philo->rules->time_to_sleep, philo->rules);
		print_state(philo, "is thinking");
		thinking_desync(philo);
	}
	return (NULL);
}

/*
** Create one thread per philosopher.
**
** "created" is an output parameter used for robust error handling:
** if thread creation fails at index i, caller can join only [0..i-1].
*/
int	create_threads(t_rules *rules, int *created)
{
	int	i;

	rules->start_time_ms = current_time_ms();
	if (rules->start_time_ms < 0)
		return (print_error("gettimeofday failed"));
	i = 0;
	while (i < rules->philosopher_count)
	{
		set_last_meal(&rules->philos[i], rules->start_time_ms);
		if (pthread_create(&rules->philos[i].thread, NULL, philo_routine,
				&rules->philos[i]) != 0)
		{
			*created = i;
			set_simulation_stop(rules, 1);
			return (print_error("pthread_create failed"));
		}
		i++;
	}
	*created = i;
	return (0);
}

/*
** Start simulation lifecycle from the main thread.
**
** Steps:
** 1) create all philosopher threads
** 2) if creation fails, join already-created threads
** 3) run monitor
** 4) join all threads
*/
int	start_simulation(t_rules *rules)
{
	int	i;
	int	created;

	if (create_threads(rules, &created) != 0)
	{
		i = 0;
		while (i < created)
		{
			pthread_join(rules->philos[i].thread, NULL);
			i++;
		}
		return (1);
	}
	monitor_simulation(rules);
	i = 0;
	while (i < rules->philosopher_count)
	{
		pthread_join(rules->philos[i].thread, NULL);
		i++;
	}
	return (0);
}

/*
** Special handling when there is only one philosopher.
**
** With one philosopher, left and right fork are the same fork index:
** the philosopher can pick one fork but can never pick a second one,
** so eating is impossible. We model this by:
** - taking the only fork
** - waiting time_to_die
** - releasing the fork
**
** Death printing/monitor logic can be added in a later step.
*/
void	single_philo_case(t_philo *philo)
{
	pthread_mutex_lock(&philo->rules->forks[philo->left_fork]);
	print_state(philo, "has taken a fork");
	smart_sleep(philo->rules->time_to_die, philo->rules);
	pthread_mutex_unlock(&philo->rules->forks[philo->left_fork]);
}
