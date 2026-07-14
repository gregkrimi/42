/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nlouis-a <nlouis-a@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/15 00:00:00 by nlouis-a          #+#    #+#             */
/*   Updated: 2026/06/15 00:00:00 by nlouis-a         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/*
** free_split — free a NULL-terminated array of strings (e.g. from ft_split).
**   Safe on NULL. Used wherever we tokenize a line or own a string table.
*/
void	free_split(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

/*
** error_exit — the single failure path. Prints "Error\n" then an explicit
**   message (as the subject mandates), releases everything the game owns, and
**   exits with status 1. Returns int only so callers can `return
**   (error_exit(...))` from an int-returning function for brevity; it never
**   actually returns (exit() ends the process).
*/
int	error_exit(t_game *game, char *msg)
{
	write(2, "Error\n", 6);
	if (msg)
	{
		write(2, msg, ft_strlen(msg));
		write(2, "\n", 1);
	}
	free_game(game);
	exit(1);
	return (1);
}
