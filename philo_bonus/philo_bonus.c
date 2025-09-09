/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ekakhmad <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 00:08:54 by ekakhmad          #+#    #+#             */
/*   Updated: 2025/09/09 23:15:49 by ekakhmad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"
#include <unistd.h>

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
	phil->forks = data->forks;
	phil->write_sem = data->write_sem;
	phil->dead_sem = data->dead_sem;
	phil->meals_sem = data->meals_sem;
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
	size_t	current_time;

	sem_wait(phil->forks);
	announcer(phil, take_fork);
	if (phil->data->total == 1)
	{
		if (!get_time(&current_time))
			return (false);
		alarm_clock(phil->data, current_time + phil->data->time_die);
		sem_post(phil->forks);
		return (false);
	}
	sem_wait(phil->forks);
	announcer(phil, take_fork);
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
	sem_post(phil->forks);
	sem_post(phil->forks);
	sem_wait(phil->meals_sem);
	phil->meals_eaten++;
	sem_post(phil->meals_sem);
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