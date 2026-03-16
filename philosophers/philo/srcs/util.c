/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:51:12 by gpelmard          #+#    #+#             */
/*   Updated: 2026/03/16 14:51:13 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
** Compute the length of a C string (number of chars before '\0').
**
** This project uses a local helper to stay independent from external
** libraries and keep behavior explicit for beginners.
*/
size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

/*
** Print a standardized error line on stderr:
** "Error: <message>\n"
**
** Returning 1 allows compact call sites:
**   return (print_error("..."));
*/
int	print_error(const char *msg)
{
	write(2, "Error: ", 7);
	write(2, msg, ft_strlen(msg));
	write(2, "\n", 1);
	return (1);
}

/*
** Check if a string is a valid unsigned decimal number.
**
** Accepted examples: "3", "42", "0009"
** Rejected examples: "", NULL, "-2", "+7", "12a"
**
** Note: this function only validates syntax, not range.
*/
int	is_positive_number(const char *s)
{
	int	i;

	i = 0;
	if (!s || s[0] == '\0')
		return (0);
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

/*
** Convert a validated decimal string to long with overflow protection.
**
** Before doing "val = val * 10 + digit", we ensure it is safe:
**   val <= (LONG_MAX - digit) / 10
** If this condition is false, the next step would overflow a long.
**
** Returns:
** - 0 on success and writes result to *out.
** - 1 if the string is invalid or conversion would overflow.
*/
int	ft_atol(const char *s, long *out)
{
	int		i;
	long	val;
	int		digit;

	if (!is_positive_number(s))
		return (1);
	i = 0;
	val = 0;
	while (s[i])
	{
		digit = s[i] - '0';
		if (val > (LONG_MAX - digit) / 10)
			return (1);
		val = val * 10 + digit;
		i++;
	}
	*out = val;
	return (0);
}
