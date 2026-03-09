#include "philo.h"

/*
** Prints one simulation state line without interleaving with other threads.
** If force is true, the message is printed even after stop was requested.
*/
void	print_state(t_philo *philo, const char *state, int force)
{
	pthread_mutex_lock(&philo->rules->print_mutex);
	if (force || !sim_stopped(philo->rules))
		printf("%ld %d %s\n", time_since_start_ms(philo->rules), philo->id, state);
	pthread_mutex_unlock(&philo->rules->print_mutex);
}
