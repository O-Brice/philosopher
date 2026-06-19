/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: broboeuf <broboeuf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 13:07:44 by broboeuf          #+#    #+#             */
/*   Updated: 2025/06/17 16:24:17 by broboeuf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../incs/philo.h"

long long	gettime_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	precise_sleep(t_philo *philos, long long milisec)
{
	long long	start;

	start = gettime_ms();
	while ((gettime_ms() - start) < milisec && !is_end(philos))
		usleep(500);
}

void	ft_mutex(pthread_mutex_t *mutex, int flag)
{
	int	mutex_value;

	mutex_value = -1;
	if (flag == INIT)
		mutex_value = pthread_mutex_init(mutex, NULL);
	else if (flag == EXTERMINATE)
		mutex_value = pthread_mutex_destroy(mutex);
	else if (flag == LOCK)
		mutex_value = pthread_mutex_lock(mutex);
	else if (flag == UNLOCK)
		mutex_value = pthread_mutex_unlock(mutex);
	if (mutex_value != 0)
		print_error("The return (value of mutex func is bad...");
}
