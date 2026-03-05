#include "philo.h"

/*
** Unlocks both forks held by a philosopher.
*/
static void	drop_forks(t_philo *philo)
{
	pthread_mutex_unlock(&philo->rules->forks[philo->left_fork]);
	pthread_mutex_unlock(&philo->rules->forks[philo->right_fork]);
}

/*
** Locks two forks using alternating order to reduce deadlock risk.
*/
static int	take_forks(t_philo *philo)
{
	int	first;
	int	second;

	first = philo->left_fork;
	second = philo->right_fork;
	if (philo->id % 2 == 0)
	{
		first = philo->right_fork;
		second = philo->left_fork;
	}
	pthread_mutex_lock(&philo->rules->forks[first]);
	print_state(philo, "has taken a fork", 0);
	if (sim_stopped(philo->rules))
	{
		pthread_mutex_unlock(&philo->rules->forks[first]);
		return (0);
	}
	pthread_mutex_lock(&philo->rules->forks[second]);
	print_state(philo, "has taken a fork", 0);
	if (sim_stopped(philo->rules))
	{
		pthread_mutex_unlock(&philo->rules->forks[second]);
		pthread_mutex_unlock(&philo->rules->forks[first]);
		return (0);
	}
	return (1);
}

/*
** Updates meal metadata and performs the eating phase.
*/
static void	eat(t_philo *philo)
{
	pthread_mutex_lock(&philo->rules->meal_mutex);
	philo->last_meal_ms = current_time_ms();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->rules->meal_mutex);
	print_state(philo, "is eating", 0);
	smart_sleep(philo->rules->time_to_eat, philo->rules);
}

/*
** Handles the special case where only one fork exists.
*/
static void	single_philo_case(t_philo *philo)
{
	pthread_mutex_lock(&philo->rules->forks[philo->left_fork]);
	print_state(philo, "has taken a fork", 0);
	smart_sleep(philo->rules->time_to_die, philo->rules);
	pthread_mutex_unlock(&philo->rules->forks[philo->left_fork]);
}

/*
** Main loop executed by each philosopher thread.
*/
void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		usleep(1000);
	if (philo->rules->philosopher_count == 1)
	{
		single_philo_case(philo);
		return (NULL);
	}
	while (!sim_stopped(philo->rules))
	{
		if (!take_forks(philo))
			break ;
		eat(philo);
		drop_forks(philo);
		print_state(philo, "is sleeping", 0);
		smart_sleep(philo->rules->time_to_sleep, philo->rules);
		print_state(philo, "is thinking", 0);
	}
	return (NULL);
}
