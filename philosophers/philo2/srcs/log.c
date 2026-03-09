#include "philo.h"

void	print_state(t_philo *philo, const char *msg)
{
	t_rules *rules;

	rules = philo->rules;
	pthread_mutex_lock(&rules->print_mutex);
	if (is_simulation_stopped(rules) == 0)
		printf("time elapsed = %ldms,  id = %d,  %s\n", time_since_start_ms(rules), philo->id, msg);
	pthread_mutex_unlock(&rules->print_mutex);
}
