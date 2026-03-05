#include "philo.h"

/*
** Destroys all initialized fork mutexes and frees fork array.
*/
static void	cleanup_forks(t_rules *rules)
{
	int	i;

	if (rules->forks == NULL)
		return ;
	i = 0;
	while (i < rules->forks_initialized)
	{
		pthread_mutex_destroy(&rules->forks[i]);
		i++;
	}
	free(rules->forks);
	rules->forks = NULL;
}

/*
** Releases all simulation resources in a safe order.
*/
void	cleanup_simulation(t_rules *rules)
{
	if (rules->philos != NULL)
	{
		free(rules->philos);
		rules->philos = NULL;
	}
	cleanup_forks(rules);
	if (rules->meal_mutex_ready)
	{
		pthread_mutex_destroy(&rules->meal_mutex);
		rules->meal_mutex_ready = 0;
	}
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
}
