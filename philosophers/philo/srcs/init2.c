/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init2.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:50:34 by gpelmard          #+#    #+#             */
/*   Updated: 2026/03/16 14:50:35 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
** Allocate and initialize one mutex per fork.
**
** There are exactly philosopher_count forks in the classic circular table.
** Each fork is modeled by a pthread_mutex_t.
**
** Failure handling:
** - If one mutex init fails in the middle, we destroy only the mutexes that
**   were already initialized (0..i-1) and free the array.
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
** Destroy "count" fork mutexes then release the forks array.
**
** This function is used both in normal cleanup and in partial-failure cleanup.
** "count" allows us to safely handle the case where only part of the array
** was initialized.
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
	free(rules->forks);
	rules->forks = NULL;
}

/*
** Allocate and initialize philosopher structures.
**
** Mapping logic:
** - id is 1-based for display clarity (1..N)
** - left_fork is index i
** - right_fork is (i + 1) % N to close the circle
**   example for N=5: philosopher index 4 uses right fork 0
**
** Each philosopher also receives:
** - meals_eaten initialized to 0
** - last_meal_ms initialized to 0 (updated later at simulation start)
** - pointer to shared rules structure
*/
int	init_philos(t_rules *rules)
{
	int	i;

	rules->philos = malloc(sizeof(t_philo) * rules->philosopher_count);
	if (!rules->philos)
		return (print_error("philos malloc failed"));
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

/*
** Release philosopher array and reset pointer.
**
** Kept as a dedicated helper to keep cleanup_simulation() readable.
*/
void	destroy_philos(t_rules *rules)
{
	if (rules->philos)
	{
		free(rules->philos);
		rules->philos = NULL;
	}
}
