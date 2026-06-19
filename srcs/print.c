/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: broboeuf <broboeuf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 13:07:44 by broboeuf          #+#    #+#             */
/*   Updated: 2025/06/17 16:24:09 by broboeuf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../incs/philo.h"

size_t	ft_strlen(const char *str)
{
	ssize_t	count;

	count = 0;
	while (str[count] != '\0')
		count++;
	return (count);
}

void	print_error(const char *message)
{
	write(STDERR_FILENO, message, ft_strlen(message));
	write(STDERR_FILENO, "\n", 1);
}

void	print_state(int id, const char *state, t_table *table)
{
	long long	timestamp;

	timestamp = gettime_ms() - table->start_time;
	ft_mutex(&table->write, LOCK);
	if (!is_end(table->philos))
		printf("%lld %d %s\n", timestamp, id, state);
	ft_mutex(&table->write, UNLOCK);
}
