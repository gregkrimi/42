#include "philo.h"

/*
** Alloue rules->forks puis initialise 1 mutex par fourchette (les fourchettes sont des mutex).
** En cas d'échec au milieu, on nettoie ce qui a déjà été fait.
*/
int	init_forks(t_rules *rules)
{
	int	i;

	rules->forks = malloc(sizeof(pthread_mutex_t) * rules->philosopher_count);
	if (!rules->forks)
		return (print_error("forks malloc failed"));
	i = 0;
	while (i < rules->philosopher_count)
	{
		if (pthread_mutex_init(&rules->forks[i], NULL) != 0)
		{
			destroy_forks(rules, i);
			return (print_error("fork mutex init failed"));
		}
		i++;
	}
	return (0);
}
/*
** Détruit les mutex forks déjà initialisés (count),
** puis libère le tableau.
*/
void	destroy_forks(t_rules *rules, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_mutex_destroy(&rules->forks[i]);
		i++;
	}
	free (rules->forks);
	rules->forks = NULL;
}