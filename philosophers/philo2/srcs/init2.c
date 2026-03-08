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
/*
Pour faire un cercle : (i + 1) % n
Exemple avec n = 5 :
(4 + 1) % 5 = 5 % 5 = 0
Donc on revient au premier index.
C’est ce qui permet que le dernier philosophe prenne la fourchette 0.
give each philo access to global rules
*/
int	init_philos(t_rules *rules)
{
	int	i;

	rules->philos = malloc(sizeof(t_philo) * rules->philosopher_count);
	if (!rules->philos)
		return(print_error("philos malloc failed"));
	i = 0;
	while (i < rules->philosopher_count)
	{
		rules->philos[i].id = i + 1;
		rules->philos[i].meals_eaten = 0;
		rules->philos[i].last_meal_ms = 0;
		rules->philos[i].left_fork = i;
		rules->philos[i].right_fork = (i + 1) % rules->philosopher_count;
		rules->philos[i].rules = rules;
		i++;
	}
	return (0);
}
void	destroy_philos(t_rules *rules)
{
	if (rules->philos)
	{
		free(rules->philos);
		rules->philos = NULL;
	}
}