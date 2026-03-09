#include "philo.h"

void *philo_routine(void *arg)
{
	t_philo *philo;

	philo = (t_philo *)arg;
	print_state(philo, "is thinking");
	return (NULL);
}
int	create_threads(t_rules *rules, int	*created)
{
	int	i;

	i = 0;
	while (i < rules->philosopher_count)
	{
		if (pthread_create(&rules->philos[i].thread, NULL, philo_routine, &rules->philos[i]) != 0)
		{
			*created = i;
			return (print_error("pthread_create failed"));
		}
		i++;
	}
	*created = i;
	return (0);
}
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
	i = 0;
	while (i < rules->philosopher_count)
	{
		pthread_join(rules->philos[i].thread, NULL);
		i++;
	}
	return (0);
}