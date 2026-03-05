#include "philo.h"

/*
** Destroys already initialized fork mutexes when initialization fails.
*/
static void	destroy_partial_forks(t_rules *rules, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_mutex_destroy(&rules->forks[i]);
		i++;
	}
}

/*
** Initializes one mutex per fork.
*/
static int	init_forks(t_rules *rules)
{
	int	i;

	rules->forks = malloc(sizeof(pthread_mutex_t) * rules->philosopher_count);
	if (rules->forks == NULL)
		return (print_error("malloc failed for forks"));
	rules->forks_initialized = 0;
	i = 0;
	while (i < rules->philosopher_count)
	{
		if (pthread_mutex_init(&rules->forks[i], NULL) != 0)
		{
			destroy_partial_forks(rules, i);
			return (print_error("pthread_mutex_init failed for a fork"));
		}
		rules->forks_initialized++;
		i++;
	}
	return (0);
}

/*
** Fills each philosopher struct with identifiers and fork indexes.
*/
static void	setup_philosophers(t_rules *rules)
{
	int	i;

	i = 0;
	while (i < rules->philosopher_count)
	{
		rules->philos[i].id = i + 1;
		rules->philos[i].left_fork = i;
		rules->philos[i].right_fork = (i + 1) % rules->philosopher_count;
		rules->philos[i].last_meal_ms = 0;
		rules->philos[i].meals_eaten = 0;
		rules->philos[i].rules = rules;
		i++;
	}
}

/*
** Initializes every mutex and data array needed by the simulation.
*/
int	init_simulation(t_rules *rules)
{
	if (pthread_mutex_init(&rules->stop_mutex, NULL) != 0)
		return (print_error("pthread_mutex_init failed for stop_mutex"));
	rules->stop_mutex_ready = 1;
	if (pthread_mutex_init(&rules->print_mutex, NULL) != 0)
		return (print_error("pthread_mutex_init failed for print_mutex"));
	rules->print_mutex_ready = 1;
	if (pthread_mutex_init(&rules->meal_mutex, NULL) != 0)
		return (print_error("pthread_mutex_init failed for meal_mutex"));
	rules->meal_mutex_ready = 1;
	if (init_forks(rules) != 0)
		return (1);
	rules->philos = malloc(sizeof(t_philo) * rules->philosopher_count);
	if (rules->philos == NULL)
		return (print_error("malloc failed for philosophers"));
	setup_philosophers(rules);
	return (0);
}
