/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:50:54 by gpelmard          #+#    #+#             */
/*   Updated: 2026/03/16 15:16:33 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

/*
** Parse one CLI value that must be a strictly positive integer.
**
** This helper centralizes three things:
** - syntax validation (only digits) via ft_atol()
** - overflow detection (also done inside ft_atol())
** - semantic rule "value must be > 0"
**
** Inputs:
** - arg: raw argument string (example: argv[2])
** - dst: destination where parsed value is written
** - err_msg: specific message to print on failure
**
** Returns:
** - 0 on success
** - 1 on failure (and prints err_msg)
*/
int	parse_long_positive(const char *arg, long *dst, const char *err_msg)
{
	long	value;

	if (ft_atol(arg, &value) || value <= 0)
		return (print_error(err_msg));
	*dst = value;
	return (0);
}

/*
** Parse the optional meals argument:
** number_of_times_each_philosopher_must_eat
**
** Convention in this project:
** - If argc == 5, optional value is absent and we store -1.
**   -1 means "no meal limit configured".
** - If argc == 6, argv[5] must be a strictly positive integer.
**
** Because must_eat_count is an int in the struct, we also verify the parsed
** long value does not exceed INT_MAX before casting.
*/
int	parse_optional_meals(int argc, char **argv, t_rules *rules)
{
	long	value;
	char	*msg1;
	char	*msg2;

	msg1 = "each_philosopher_must_eat must be a positive integer";
	msg2 = "each_philosopher_must_eat is too large";
	rules->must_eat_count = -1;
	if (argc == 5)
		return (0);
	if (parse_long_positive(argv[5], &value, msg1))
		return (1);
	if (value > INT_MAX)
		return (print_error(msg2));
	rules->must_eat_count = (int)value;
	return (0);
}

/*
** Parse and validate all command-line arguments for philosophers.
**
** Accepted forms:
** - ./philo n_philo t_die t_eat t_sleep
** - ./philo n_philo t_die t_eat t_sleep n_meals
**
** Validation sequence:
** 1) Validate argument count.
** 2) Parse mandatory values as strictly positive.
** 3) Check int-range fields before casting (philosopher_count).
** 4) Parse optional n_meals via parse_optional_meals().
**
** On success, "rules" contains a fully validated configuration.
*/
int	parse_arguments(int argc, char **argv, t_rules *rules)
{
	long	value;
	char	*msg[6];

	msg[0] = "usage: ./philo n_philo t_die t_eat t_sleep [n_meals]";
	msg[1] = "number_of_philosophers must be a positive integer";
	msg[2] = "number_of_philosophers is too large";
	msg[3] = "time_to_die must be a positive integer";
	msg[4] = "time_to_eat must be a positive integer";
	msg[5] = "time_to_sleep must be a positive integer";
	if (argc != 5 && argc != 6)
		return (print_error(msg[0]));
	if (parse_long_positive(argv[1], &value, msg[1]))
		return (1);
	if (value > INT_MAX)
		return (print_error(msg[2]));
	rules->philosopher_count = (int)value;
	if (parse_long_positive(argv[2], &rules->time_to_die, msg[3])
		|| parse_long_positive(argv[3], &rules->time_to_eat, msg[4])
		|| parse_long_positive(argv[4], &rules->time_to_sleep, msg[5]))
		return (1);
	if (parse_optional_meals(argc, argv, rules))
		return (1);
	return (0);
}
