#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_rules	t_rules;

typedef struct s_philo
{
	int				id;
	int				left_fork;
	int				right_fork;
	long			last_meal_ms;
	int				meals_eaten;
	pthread_t		thread;
	t_rules			*rules;
}	t_philo;

typedef struct s_rules
{
	int				philosopher_count;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat_count;
	long			start_time_ms;
	int				stop_simulation;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	meal_mutex;
	int				stop_mutex_ready;
	int				print_mutex_ready;
	int				meal_mutex_ready;
	pthread_mutex_t	*forks;
	int				forks_initialized;
	t_philo			*philos;
}	t_rules;

int		parse_arguments(int argc, char **argv, t_rules *rules);
int		init_simulation(t_rules *rules);
int		start_simulation(t_rules *rules);
void	cleanup_simulation(t_rules *rules);

long	current_time_ms(void);
long	time_since_start_ms(t_rules *rules);
void	smart_sleep(long duration_ms, t_rules *rules);

int		sim_stopped(t_rules *rules);
void	set_sim_stop(t_rules *rules, int value);

void	print_state(t_philo *philo, const char *state, int force);
void	*philo_routine(void *arg);
void	monitor_simulation(t_rules *rules);

int		print_error(const char *message);

#endif
