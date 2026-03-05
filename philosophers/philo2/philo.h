#ifndef PHILO_H
# define PHILO_H

#include <unistd.h>
#include <limits.h>


typedef struct s_rules
{
	int		philosopher_count;
	long	time_to_die;
	long	time_to_eat;
	long	time_to_sleep;
	int		must_eat_count;
}	t_rules;

int	ft_atol(const char *s, long *out);
int	is_positive_number(const char *s);
int	print_error(const char *msg);
size_t ft_strlen(const char *s);
int	parse_long_positive(const char *arg, long *dst, const char *err_msg);
int	parse_arguments(int argc, char **argv, t_rules *rules);
#endif
