/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fork.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:50:26 by gpelmard          #+#    #+#             */
/*   Updated: 2026/03/16 14:50:27 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
** Try to take both forks and return success/failure.
**
** Why return an int:
** - The routine can fail early if simulation stop is requested.
** - Caller can stop its loop cleanly without keeping a fork locked.
**
** Stop-aware behavior:
** 1) If simulation already stopped, do nothing and return 0.
** 2) Lock first fork.
** 3) If stop happened after first lock, release it and return 0.
** 4) Lock second fork.
** 5) If stop happened after second lock, release both and return 0.
** 6) Otherwise both forks are held, return 1.
*/
int	take_forks(t_philo *philo)
{
	int	first;
	int	second;

	if (simulation_stopped(philo->rules))
		return (0);
	first = philo->left_fork;
	second = philo->right_fork;
	if (philo->id % 2 == 0)
	{
		first = philo->right_fork;
		second = philo->left_fork;
	}
	pthread_mutex_lock(&philo->rules->forks[first]);
	if (simulation_stopped(philo->rules))
		return (pthread_mutex_unlock(&philo->rules->forks[first]), 0);
	print_state(philo, "has taken a fork");
	pthread_mutex_lock(&philo->rules->forks[second]);
	if (simulation_stopped(philo->rules))
	{
		pthread_mutex_unlock(&philo->rules->forks[second]);
		pthread_mutex_unlock(&philo->rules->forks[first]);
		return (0);
	}
	print_state(philo, "has taken a fork");
	return (1);
}
