#include "philo.h"

int	main(int argc, char **argv)
{
	t_rules	rules;

	if (parse_arguments(argc, argv, &rules) != 0)
		return (1);
	return (0);
}
