#include "philo.h"

/*
** Returns the length of a C string without using non-authorized helpers.
*/
static size_t	msg_len(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i] != '\0')
		i++;
	return (i);
}

/*
** Prints an error message on stderr and returns a failure code.
*/
int	print_error(const char *message)
{
	write(2, "Error: ", 7);
	write(2, message, msg_len(message));
	write(2, "\n", 1);
	return (1);
}

/*
** Checks that a string only contains decimal digits.
*/
static int	is_number(const char *str)
{
	int	i;

	i = 0;
	if (str[i] == '\0')
		return (0);
	while (str[i] != '\0')
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

/*
** Converts a positive decimal string into a long with overflow checks.
*/
static int	parse_positive_long(const char *str, long *value)
{
	int		i;
	long	tmp;

	if (!is_number(str))
		return (1);
	i = 0;
	tmp = 0;
	while (str[i] != '\0')
	{
		if (tmp > (LONG_MAX - (str[i] - '0')) / 10)
			return (1);
		tmp = tmp * 10 + (str[i] - '0');
		i++;
	}
	if (tmp <= 0)
		return (1);
	*value = tmp;
	return (0);
}

/*
** Resets the simulation struct with safe defaults before filling it.
*/
static void	reset_rules(t_rules *rules)
{
	memset(rules, 0, sizeof(*rules));
	rules->must_eat_count = -1;
	rules->forks = NULL;
	rules->philos = NULL;
}

/*
** Parses and validates command-line arguments for the philosophers project.
*/
int	parse_arguments(int argc, char **argv, t_rules *rules)
{
	long	value;

	if (argc != 5 && argc != 6)
		return (print_error("usage: ./philo n_philo t_die t_eat t_sleep [n_meals]"));
	reset_rules(rules);
	if (parse_positive_long(argv[1], &value) != 0)
		return (print_error("number_of_philosophers must be a positive integer"));
	if (value > INT_MAX)
		return (print_error("number_of_philosophers is too large"));
	rules->philosopher_count = (int)value;
	if (parse_positive_long(argv[2], &rules->time_to_die) != 0
		|| parse_positive_long(argv[3], &rules->time_to_eat) != 0
		|| parse_positive_long(argv[4], &rules->time_to_sleep) != 0)
		return (print_error("time values must be positive integers"));
	if (argc == 6)
	{
		if (parse_positive_long(argv[5], &value) != 0)
			return (print_error("number_of_times_each_philosopher_must_eat invalid"));
		if (value > INT_MAX)
			return (print_error("number_of_times_each_philosopher_must_eat too large"));
		rules->must_eat_count = (int)value;
	}
	return (0);
}
