#include "philo.h"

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
