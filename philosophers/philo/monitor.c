#include "philo.h"

/*
** Checks if every philosopher reached the required meal count.
*/
static int	everyone_ate_enough(t_rules *rules)
{
	int	i;

	if (rules->must_eat_count < 0)
		return (0);
	pthread_mutex_lock(&rules->meal_mutex);
	i = 0;
	while (i < rules->philosopher_count)
	{
		if (rules->philos[i].meals_eaten < rules->must_eat_count)
		{
			pthread_mutex_unlock(&rules->meal_mutex);
			return (0);
		}
		i++;
	}
	pthread_mutex_unlock(&rules->meal_mutex);
	return (1);
}

/*
** Creates all philosopher threads and records shared start timestamp.
*/
static int	launch_threads(t_rules *rules, int *created)
{
	int	i;

	rules->start_time_ms = current_time_ms();
	i = 0;
	while (i < rules->philosopher_count)
	{
		pthread_mutex_lock(&rules->meal_mutex);
		rules->philos[i].last_meal_ms = rules->start_time_ms;
		pthread_mutex_unlock(&rules->meal_mutex);
		if (pthread_create(&rules->philos[i].thread, NULL,
				philo_routine, &rules->philos[i]) != 0)
		{
			*created = i;
			set_sim_stop(rules, 1);
			return (print_error("pthread_create failed"));
		}
		i++;
	}
	*created = i;
	return (0);
}

/*
** Polls philosophers to detect death quickly and stop simulation.
*/
void	monitor_simulation(t_rules *rules)
{
	int		i;
	long	now;

	while (!sim_stopped(rules))
	{
		i = 0;
		while (i < rules->philosopher_count && !sim_stopped(rules))
		{
			now = current_time_ms();
			pthread_mutex_lock(&rules->meal_mutex);
			if (now - rules->philos[i].last_meal_ms >= rules->time_to_die)
			{
				pthread_mutex_unlock(&rules->meal_mutex);
				set_sim_stop(rules, 1);
				print_state(&rules->philos[i], "died", 1);
				return ;
			}
			pthread_mutex_unlock(&rules->meal_mutex);
			i++;
		}
		if (everyone_ate_enough(rules))
		{
			set_sim_stop(rules, 1);
			return ;
		}
		usleep(500);
	}
}

/*
** Starts the simulation, runs monitor logic, then joins all threads.
*/
int	start_simulation(t_rules *rules)
{
	int	i;
	int	created;

	created = 0;
	if (launch_threads(rules, &created) != 0)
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
