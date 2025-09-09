/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thrd_start.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ekakhmad <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 23:52:14 by ekakhmad          #+#    #+#             */
/*   Updated: 2025/09/09 23:34:50 by ekakhmad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static bool	join_threads(t_data *data, pthread_t monitor)
{
	t_phil	*temp;

	temp = data->philos.first;
	while (temp)
	{
		if (pthread_join(temp->thread, NULL))
			return (false);
		temp = temp->next;
	}
	if (pthread_join(monitor, NULL))
		return (false);
	return (true);
}

static bool	create_threads(t_data *data)
{
	t_phil		*temp;
	pthread_t	monitor;

	temp = data->philos.first;
	while (temp)
	{
		if (pthread_create(&temp->thread, NULL, thrd, temp))
			return (false);
		temp = temp->next;
	}
	if (pthread_create(&monitor, NULL, death_check, data))
		return (false);
	return (join_threads(data, monitor));
}

bool	thrd_start(t_data *data)
{
	return (create_threads(data));
}