#include "philo.h"

/*
** Initialize all shared simulation resources in a safe order.
**
** Order matters because if one step fails, cleanup_simulation() must know
** exactly what is already valid and can be destroyed.
**
** Initialization done here:
** 1) reset runtime pointers/flags in rules
** 2) create global mutexes: stop, print, meal
** 3) allocate + init forks mutex array
** 4) allocate + fill philosopher table
** 5) capture common simulation start timestamp
** 6) set each philosopher last_meal_ms to start timestamp
**
** Any failure triggers immediate cleanup and returns non-zero.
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
	return (0);
}

/*
** Free every resource created during initialization/execution.
**
** This function is safe to call on partial initialization because it checks:
** - whether pointers are non-NULL before free/destroy
** - whether each global mutex was actually initialized (ready flags)
**
** Destruction order used here:
** 1) forks mutex array
** 2) philosophers array
** 3) print/stop/meal global mutexes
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
		free(rules->forks);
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
** Read stop_simulation in a thread-safe way.
**
** Why lock for a simple int read?
** - multiple threads may read/write this field concurrently
** - without synchronization this is a data race (undefined behavior)
**
** This accessor centralizes the mutex protocol to avoid mistakes.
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
** Write stop_simulation in a thread-safe way.
**
** Used when one thread decides that the simulation must end
** (for example death detected, or stopping condition reached later).
*/
void	set_simulation_stop(t_rules *rules, int value)
{
	pthread_mutex_lock(&rules->stop_mutex);
	rules->stop_simulation = value;
	pthread_mutex_unlock(&rules->stop_mutex);
}
