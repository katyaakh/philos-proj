/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ekakhmad <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 00:08:54 by ekakhmad          #+#    #+#             */
/*   Updated: 2025/09/09 23:15:49 by ekakhmad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static t_phil	*make_phil(t_data *data, int id)
{
	t_phil	*phil;
	size_t	start_time;

	phil = malloc(sizeof(t_phil));
	if (!phil)
		return (NULL);
	if (!get_time(&start_time))
	{
		free(phil);
		return (NULL);
	}
	phil->id = id;
	phil->next = NULL;
	phil->data = data;
	phil->meals_eaten = 0;
	phil->last_meal = start_time;
	phil->life = start_time + data->time_die;
	phil->l_fork = data->forks[id - 1];
	phil->r_fork = data->forks[id % data->total];
	return (phil);
}

bool	spawn_philo(t_data *data)
{
	t_phil	*phil;
	int		i;

	i = 0;
	while (i < data->total)
	{
		phil = make_phil(data, i + 1);
		if (!phil)
			return (false);
		if (!data->philos.first)
			data->philos.first = phil;
		else
			data->philos.last->next = phil;
		data->philos.last = phil;
		i++;
	}
	return (true);
}

bool	take_forks(t_phil *phil)
{
	pthread_mutex_lock(&phil->data->flag);
	pthread_mutex_lock(phil->l_fork);
	announcer(phil, take_fork);
	if (phil->data->total == 1)
	{
		pthread_mutex_unlock(&phil->data->flag);
		pthread_mutex_unlock(phil->l_fork);
		alarm_clock(phil->data, phil->life);
		return (false);
	}
	pthread_mutex_lock(phil->r_fork);
	announcer(phil, take_fork);
	pthread_mutex_unlock(&phil->data->flag);
	return (true);
}

bool	philo_eat(t_phil *phil)
{
	size_t	current_time;

	if (!get_time(&current_time))
		return (false);
	phil->last_meal = current_time;
	phil->life = current_time + phil->data->time_die;
	announcer(phil, eating);
	alarm_clock(phil->data, current_time + phil->data->time_eat);
	pthread_mutex_unlock(phil->r_fork);
	pthread_mutex_unlock(phil->l_fork);
	phil->meals_eaten++;
	return (true);
}

bool	sleep_think(t_phil *phil)
{
	size_t	current_time;

	if (!get_time(&current_time))
		return (false);
	announcer(phil, sleeping);
	alarm_clock(phil->data, current_time + phil->data->time_sleep);
	announcer(phil, thinking);
	return (true);
}