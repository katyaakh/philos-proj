/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ekakhmad <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 00:08:54 by ekakhmad          #+#    #+#             */
/*   Updated: 2025/09/09 23:34:50 by ekakhmad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	cleanup_mutexes(t_data *data)
{
	int	i;

	i = 0;
	if (data->forks)
	{
		while (i < data->total)
		{
			if (data->forks[i])
			{
				pthread_mutex_destroy(data->forks[i]);
				free(data->forks[i]);
			}
			i++;
		}
		free(data->forks);
	}
	pthread_mutex_destroy(&data->sync);
	pthread_mutex_destroy(&data->flag);
}

void	cleanup(t_data *data)
{
	t_phil	*temp;
	t_phil	*next;

	cleanup_mutexes(data);
	temp = data->philos.first;
	while (temp)
	{
		next = temp->next;
		free(temp);
		temp = next;
	}
}

static bool	init_single_mutex(pthread_mutex_t **mutex)
{
	*mutex = malloc(sizeof(pthread_mutex_t));
	if (!*mutex)
		return (false);
	if (pthread_mutex_init(*mutex, NULL))
	{
		free(*mutex);
		return (false);
	}
	return (true);
}

static bool	init_mutexes(t_data *data)
{
	int	i;

	data->forks = malloc(sizeof(pthread_mutex_t *) * data->total);
	if (!data->forks)
		return (false);
	i = 0;
	while (i < data->total)
	{
		if (!init_single_mutex(&data->forks[i]))
			return (false);
		i++;
	}
	if (pthread_mutex_init(&data->sync, NULL))
		return (false);
	if (pthread_mutex_init(&data->flag, NULL))
		return (false);
	return (true);
}

bool	init_data(t_data *data)
{
	size_t	start_time;

	data->philos.first = NULL;
	data->philos.last = NULL;
	data->forks = NULL;
	data->dinner = true;
	if (!get_time(&start_time))
		return (false);
	data->start = start_time;
	if (!init_mutexes(data))
	{
		cleanup(data);
		return (false);
	}
	if (!spawn_philo(data))
	{
		cleanup(data);
		return (false);
	}
	return (true);
}