/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: broboeuf <broboeuf@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 11:47:06 by broboeuf          #+#    #+#             */
/*   Updated: 2025/06/17 16:33:52 by broboeuf         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../incs/philo.h"

void	queue_init(t_table *table)
{
	int	i;

	table->queue.head = 0;
	table->queue.tail = 0;
	i = 1;
	ft_mutex(&table->queue.lock, INIT);
	while (i <= table->philo_nbr / 2)
	{
		enqueue(table, i * 2);
		i++;
	}
	i = 0;
	while (i <= table->philo_nbr / 2)
	{
		enqueue(table, i * 2 + 1);
		i++;
	}
}

void	enqueue(t_table *table, int id)
{
	ft_mutex(&table->queue.lock, LOCK);
	table->queue.memory[table->queue.tail] = id;
	table->queue.tail++;
	if (table->queue.tail == table->philo_nbr)
		table->queue.tail = 0;
	ft_mutex(&table->queue.lock, UNLOCK);
}

int	call_queue_head(t_table *table, int id)
{
	int	head;

	ft_mutex(&table->queue.lock, LOCK);
	head = table->queue.memory[table->queue.head];
	if (head != id)
	{
		ft_mutex(&table->queue.lock, UNLOCK);
		return (-1);
	}
	ft_mutex(&table->queue.lock, UNLOCK);
	return (head);
}

void	increase_queue_head(t_table *table)
{
	ft_mutex(&table->queue.lock, LOCK);
	table->queue.head = (table->queue.head + 1) % table->philo_nbr;
	ft_mutex(&table->queue.lock, UNLOCK);
}
