#include "philo.h"

/*
** Retourne le timestamp actuel en millisecondes.
** sec = secondes , usec = micro secondes   on veut tous en mili secondes.
** Le nombre 1000 de type long  1000L    sinon 1000 c'est en  int.
*/
long	current_time_ms(void)
{
	struct timeval	tv;
	
	if (gettimeofday(&tv, NULL) != 0)
		return (-1);
	return (tv.tv_sec * 1000L + tv.tv_usec / 1000L);
	
}
long	time_since_start_ms(t_rules *rules)
{
	long	now;

	now = current_time_ms();
	if (now < 0)
		return (0);
	return (now - rules->start_time_ms);
}
