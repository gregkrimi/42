/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   meal.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:50:44 by gpelmard          #+#    #+#             */
/*   Updated: 2026/03/16 14:50:45 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
** Thread-safe setter for last_meal_ms.
**
** Protected by meal_mutex because monitor logic and philosopher routine
** can access this field concurrently.
*/
void	set_last_meal(t_philo *philo, long value)
{
	pthread_mutex_lock(&philo->rules->meal_mutex);
	philo->last_meal_ms = value;
	pthread_mutex_unlock(&philo->rules->meal_mutex);
}

/*
** Thread-safe getter for last_meal_ms.
**
** Accessing under lock prevents race conditions with simultaneous writes.
*/
long	get_last_meal(t_philo *philo)
{
	long	value;

	pthread_mutex_lock(&philo->rules->meal_mutex);
	value = philo->last_meal_ms;
	pthread_mutex_unlock(&philo->rules->meal_mutex);
	return (value);
}

/*
** Thread-safe increment of meals_eaten.
**
** This counter is shared with potential monitor/check logic.
*/
void	increment_meals(t_philo *philo)
{
	pthread_mutex_lock(&philo->rules->meal_mutex);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->rules->meal_mutex);
}

/*
** Thread-safe getter for meals_eaten.
*/
int	get_meals_eaten(t_philo *philo)
{
	int	value;

	pthread_mutex_lock(&philo->rules->meal_mutex);
	value = philo->meals_eaten;
	pthread_mutex_unlock(&philo->rules->meal_mutex);
	return (value);
}

/*
** Execute the "eat" phase once for one philosopher.
**
** Sequence:
** 1) store meal timestamp (used later for death detection)
** 2) increment meal counter
** 3) print eating state
** 4) stay in eating state during time_to_eat
*/
void	eat_once(t_philo *philo)
{
	set_last_meal(philo, current_time_ms());
	increment_meals(philo);
	print_state(philo, "is eating");
	smart_sleep(philo->rules->time_to_eat, philo->rules);
}
