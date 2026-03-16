/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:50:41 by gpelmard          #+#    #+#             */
/*   Updated: 2026/03/16 14:50:42 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
** Program entry point.
**
** Step-by-step flow:
** 1) Validate and parse command-line arguments.
** 2) Initialize every shared resource (mutexes, forks, philosophers).
** 3) Start the simulation logic (thread creation + execution + join).
** 4) Release all resources before exiting.
**
** Return value:
** - 0 when everything succeeds.
** - 1 as soon as one step fails.
*/
int	main(int argc, char **argv)
{
	t_rules	rules;

	if (parse_arguments(argc, argv, &rules) != 0)
		return (1);
	if (init_simulation(&rules) != 0)
		return (1);
	if (start_simulation(&rules) != 0)
	{
		cleanup_simulation(&rules);
		return (1);
	}
	cleanup_simulation(&rules);
	return (0);
}
