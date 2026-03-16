/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gpelmard <gpelmard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 14:51:33 by gpelmard          #+#    #+#             */
/*   Updated: 2026/03/16 14:51:34 by gpelmard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_rules	t_rules;

typedef struct s_philo
{
	int					id;
	int					meals_eaten;
	long				last_meal_ms;
	int					left_fork;
	int					right_fork;
	pthread_t			thread;
	t_rules				*rules;
}						t_philo;

typedef struct s_rules
{
	int					stop_mutex_ready;
	int					print_mutex_ready;
	int					meal_mutex_ready;

	int					philosopher_count;
	long				time_to_die;
	long				time_to_eat;
	long				time_to_sleep;
	int					must_eat_count;

	long				start_time_ms;
	int					stop_simulation;

	pthread_mutex_t		stop_mutex;
	pthread_mutex_t		meal_mutex;
	pthread_mutex_t		print_mutex;
	pthread_mutex_t		*forks;

	t_philo				*philos;
}						t_rules;

/* parsing / utils (ce que tu as deja) */
int						ft_atol(const char *s, long *out);
int						is_positive_number(const char *s);
int						print_error(const char *msg);
size_t					ft_strlen(const char *s);
int						parse_long_positive(const char *arg, long *dst,
							const char *err_msg);
int						parse_arguments(int argc, char **argv, t_rules *rules);
int						init_simulation(t_rules *rules);
void					cleanup_simulation(t_rules *rules);
int						simulation_stopped(t_rules *rules);
void					set_simulation_stop(t_rules *rules, int value);
int						init_forks(t_rules *rules);
void					destroy_forks(t_rules *rules, int count);
int						init_philos(t_rules *rules);
void					destroy_philos(t_rules *rules);
long					current_time_ms(void);
void					set_last_meal(t_philo *philo, long value);
long					get_last_meal(t_philo *philo);
void					increment_meals(t_philo *philo);
int						get_meals_eaten(t_philo *philo);
long					time_since_start_ms(t_rules *rules);
void					print_state(t_philo *philo, const char *msg);
int						start_simulation(t_rules *rules);
void					*philo_routine(void *arg);
void					smart_sleep(long duration_ms, t_rules *rules);
void					eat_once(t_philo *philo);
void					single_philo_case(t_philo *philo);
void					drop_forks(t_philo *philo);
int						take_forks(t_philo *philo);
void					monitor_simulation(t_rules *rules);
void					print_death(t_philo *philo);
int						everyone_ate_enough(t_rules *rules);
void					thinking_desync(t_philo *philo);
#endif
