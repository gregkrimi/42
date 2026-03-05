#include "philo.h"

/*
** Parses one mandatory numeric argument, ensures it is > 0,
** then stores it in a long destination.
** Short-circuit with ||:
** if ft_atol(arg, &value) fails, value <= 0 is not evaluated.
** So value  <= 0 is only read after a successful conversion.
*/
int	parse_long_positive(const char *arg, long *dst, const char *err_msg)
{
	long value;

	if (ft_atol(arg, &value) || value <= 0)
		return (print_error(err_msg));
	*dst = value;
	return (0);
}
int	parse_optional_meals(int argc, char **argv, t_rules *rules)
{
	long value;

	rules->must_eat_count = -1;
	if (argc == 5)
		return (0);
	if (parse_long_positive(argv[5], &value, "number_of_times_each_philosopher_must_eat must be a positive integer"))
		return (1);
	if (value > INT_MAX)
		return (print_error("number_of_times_each_philosopher_must_eat is too large"));
	rules->must_eat_count = (int)value;
	return (0);
}
int	parse_arguments(int argc, char **argv, t_rules *rules)
{
	long	value;

	if (argc != 5 && argc != 6)
		return (print_error("usage: ./philo n_philo t_die t_eat t_sleep [n_meals]"));
	if (parse_long_positive(argv[1], &value, "number_of_philosophers must be a positive integer"))
		return (1);
	if (value > INT_MAX)
		return (print_error("number_of_philosophers is too large"));
	rules->philosopher_count = (int)value;
	if (parse_long_positive(argv[2], &rules->time_to_die, "time_to_die must be a positive integer")
		|| parse_long_positive(argv[3], &rules->time_to_eat, "time_to_eat must be a positive integer")
		|| parse_long_positive(argv[4], &rules->time_to_sleep, "time_to_sleep must be a positive integer"))
		return (1);
	if (parse_optional_meals(argc, argv, rules))
		return (1);
	return (0);
}
