/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: broboeuf <broboeuf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 13:11:32 by broboeuf          #+#    #+#             */
/*   Updated: 2025/06/17 16:24:02 by broboeuf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../incs/philo.h"

static int	clean(t_table *table, char *message, void (*func)(t_table *))
{
	if (message != NULL)
		print_error(message);
	if (func != NULL)
		func(table);
	return (EXIT_FAILURE);
}

static void	exterminate_data(t_table *table)
{
	int	i;

	ft_mutex(&table->write, EXTERMINATE);
	ft_mutex(&table->_end.lock, EXTERMINATE);
	i = 0;
	while (i < table->philo_nbr)
	{
		ft_mutex(&table->forks[i + 1], EXTERMINATE);
		ft_mutex(&table->philos[i]._meal.lock, EXTERMINATE);
		ft_mutex(&table->philos[i]._time.lock, EXTERMINATE);
		i++;
	}
	free(table->philos);
	free(table->forks);
	if (table->philo_nbr % 2 != 0)
		free(table->queue.memory);
}

int	main(int argc, char *argv[])
{
	t_table	table;

	if (5 == argc || 6 == argc)
	{
		if (parse_input(&table, argv) == PARSE_ERR)
			return (clean(&table, "parse error", NULL));
		if (data_init(&table) == 1)
			return (clean(&table, "data init error", NULL));
		if (create_threads(&table) == THREAD_ERR)
			return (clean(&table, "thread init error", exterminate_data));
		if (join_threads(&table) == JOIN_ERR)
			return (clean(&table, "thread join error", exterminate_data));
		clean(&table, NULL, exterminate_data);
	}
	else
	{
		print_error(RED "Wrong input:");
		print_error(GREEN "example)  ./philo 5 800 200 200 [5]" RESET);
	}
}
