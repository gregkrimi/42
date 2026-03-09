#include "philo.h"

/*
** Initialise les ressources globales:
** - stop flag + stop mutex
** - print mutex
** - forks (tableau de mutex)
*/
int	init_simulation(t_rules *rules)
{
	int	i;

	rules->stop_simulation = 0;
	rules->philos = NULL;
	rules->forks = NULL;
	rules->stop_mutex_ready = 0;
	rules->print_mutex_ready = 0;
	rules->meal_mutex_ready = 0;
	if (pthread_mutex_init(&rules->stop_mutex, NULL) != 0)
		return (print_error("stop mutex init failed"));
	rules->stop_mutex_ready = 1;
	if (pthread_mutex_init(&rules->print_mutex, NULL) != 0)
		return (cleanup_simulation(rules), print_error("print mutex init failed"));
	rules->print_mutex_ready = 1;
	if (pthread_mutex_init(&rules->meal_mutex, NULL) != 0)
		return (cleanup_simulation(rules), print_error("meal mutex init failed"));
	rules->meal_mutex_ready = 1;
	if (init_forks(rules) != 0)
		return (cleanup_simulation(rules), 1);
	if (init_philos(rules) != 0)
		return (cleanup_simulation(rules), 1);
	rules->start_time_ms = current_time_ms();
	if (rules->start_time_ms < 0)
		return (cleanup_simulation(rules), print_error("gettimeofday failed"));
	i = 0;
	while (i < rules->philosopher_count)
	{
		rules->philos[i].last_meal_ms = rules->start_time_ms;
		i++;
	}
	print_state(&rules->philos[0], "is thinking");
	return (0);
}
/*
** Destroy the mutex created by init simulation and clean simulation resources.
*/
void	cleanup_simulation(t_rules *rules)
{
	int	i;

	if (rules->forks)
	{
		i = 0;
		while (i < rules->philosopher_count)
		{
			pthread_mutex_destroy(&rules->forks[i]);
			i++;
		}
		free (rules->forks);
		rules->forks = NULL;
	}
	destroy_philos(rules);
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
** Safely read the stop_simulation flag using a stop mutex.
*/
int	is_simulation_stopped(t_rules *rules)
{
	int	value;

	pthread_mutex_lock(&(rules->stop_mutex));
	value = rules->stop_simulation;
	pthread_mutex_unlock(&rules->stop_mutex);
	return (value);
}
/*
** Safely set the stop_simulation flag using the stop_mutex.
*/
void	set_simulation_stop(t_rules *rules, int	value)
{
	pthread_mutex_lock(&rules->stop_mutex);
	rules->stop_simulation = value;
	pthread_mutex_unlock(&rules->stop_mutex);
}