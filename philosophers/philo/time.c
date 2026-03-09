#include "philo.h"

/*
** Returns current wall-clock time in milliseconds.
*/
long	current_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000L);
}

/*
** Returns elapsed milliseconds since simulation start.
*/
long	time_since_start_ms(t_rules *rules)
{
	return (current_time_ms() - rules->start_time_ms);
}

/*
** Reads the stop flag in a thread-safe way.
*/
int	sim_stopped(t_rules *rules)
{
	int	value;

	pthread_mutex_lock(&rules->stop_mutex);
	value = rules->stop_simulation;
	pthread_mutex_unlock(&rules->stop_mutex);
	return (value);
}

/*
** Updates the stop flag in a thread-safe way.
*/
void	set_sim_stop(t_rules *rules, int value)
{
	pthread_mutex_lock(&rules->stop_mutex);
	rules->stop_simulation = value;
	pthread_mutex_unlock(&rules->stop_mutex);
}

/*
** Sleeps in short slices to react quickly when simulation must stop.
*/
void	smart_sleep(long duration_ms, t_rules *rules)
{
	long	start;

	start = current_time_ms();
	while (!sim_stopped(rules))
	{
		if (current_time_ms() - start >= duration_ms)
			break ;
		usleep(200);
	}
}
