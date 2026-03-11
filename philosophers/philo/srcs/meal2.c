#include "philo.h"

int	everyone_ate_enough(t_rules *rules)
{
	int	i;

	if (rules->must_eat_count < 0)
		return (0);
	i = 0;
	while (i < rules->philosopher_count)
	{
		if (get_meals_eaten(&rules->philos[i]) < rules->must_eat_count)
			return (0);
		i++;
	}
	return (1);
}