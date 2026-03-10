#include "philo.h"

/*
** Release both forks owned by one philosopher.
**
** The routine assumes both locks are currently held by this thread.
** Unlock order is not critical here because both are simply released.
*/
void	drop_forks(t_philo *philo)
{
	pthread_mutex_unlock(&philo->rules->forks[philo->left_fork]);
	pthread_mutex_unlock(&philo->rules->forks[philo->right_fork]);
}

/*
** Acquire the two forks needed to eat.
**
** Deadlock reduction idea:
** - Odd philosophers lock left then right.
** - Even philosophers lock right then left.
** This breaks the "everyone waits in same order" pattern.
**
** After each successful lock, we print "has taken a fork".
*/
void	take_forks(t_philo *philo)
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
	print_state(philo, "has taken a fork");
	pthread_mutex_lock(&philo->rules->forks[second]);
	print_state(philo, "has taken a fork");
}
