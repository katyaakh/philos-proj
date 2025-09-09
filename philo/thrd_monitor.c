/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thrd_monitor.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ekakhmad <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 23:52:14 by ekakhmad          #+#    #+#             */
/*   Updated: 2025/09/09 23:34:50 by ekakhmad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static bool	check_meals(t_data *data, t_phil *temp, int *done)
{
	if (data->must_eat != -1 && temp->meals_eaten >= data->must_eat)
	{
		(*done)++;
		if (*done == data->total)
		{
			pthread_mutex_lock(&data->flag);
			data->dinner = false;
			pthread_mutex_unlock(&data->flag);
			return (true);
		}
	}
	return (false);
}

static bool	check_death(t_data *data, t_phil *temp, size_t time)
{
	if (time > temp->life)
	{
		pthread_mutex_lock(&data->flag);
		data->dinner = false;
		pthread_mutex_unlock(&data->flag);
		announcer(temp, died);
		return (true);
	}
	return (false);
}

void	*death_check(void *arg)
{
	t_data	*data;
	t_phil	*temp;
	size_t	time;
	int		done;

	data = (t_data *)arg;
	while (true)
	{
		temp = data->philos.first;
		done = 0;
		while (temp)
		{
			if (!get_time(&time))
				return (NULL);
			if (check_death(data, temp, time))
				return (NULL);
			if (check_meals(data, temp, &done))
				return (NULL);
			temp = temp->next;
		}
		usleep(50);
	}
	return (NULL);
}
