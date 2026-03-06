#include "philo.h"

/*
** Initializes the simulation.
** Sets up the mutex used to protect printf from concurrent threads.
*/
int	init_simulation(t_rules *rules)
{
	rules->stop_simulation = 0;
	if (pthread_mutex_init(&rules->stop_mutex, NULL) != 0)
		return (print_error("stop mutex init failed"));
	if (pthread_mutex_init(&rules->print_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&rules->stop_mutex);
		return (print_error("print mutex init failed"));
	}
	return (0);
}
/*
** Destroy the mutex used for printing and clean simulation resources.
*/
void	cleanup_simulation(t_rules *rules)
{
	pthread_mutex_destroy(&rules->print_mutex);
	pthread_mutex_destroy(&rules->stop_mutex);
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