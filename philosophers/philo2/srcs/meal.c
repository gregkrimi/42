#include "philo.h"

void	set_last_meal(t_philo *philo, long value)
{
	pthread_mutex_lock(&philo->rules->meal_mutex);
	philo->last_meal_ms = value;
	pthread_mutex_unlock(&philo->rules->meal_mutex);
}
long	get_last_meal(t_philo *philo)
{
	long	value;

	pthread_mutex_lock(&philo->rules->meal_mutex);
	value = philo->last_meal_ms;
	pthread_mutex_unlock(&philo->rules->meal_mutex);
	return (value);
}
void	increment_meals(t_philo *philo)
{
	pthread_mutex_lock(&philo->rules->meal_mutex);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->rules->meal_mutex);
}
int	get_meals_eaten(t_philo *philo)
{
	int	value;

	pthread_mutex_lock(&philo->rules->meal_mutex);
	value = philo->meals_eaten;
	pthread_mutex_unlock(&philo->rules->meal_mutex);
	return (value);
}