/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ekakhmad <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 00:08:54 by ekakhmad          #+#    #+#             */
/*   Updated: 2025/09/09 23:15:49 by ekakhmad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	cleanup_semaphores(void)
{
	sem_unlink(SEM_FORKS);
	sem_unlink(SEM_WRITE);
	sem_unlink(SEM_DEAD);
	sem_unlink(SEM_MEALS);
}

void	cleanup(t_data *data)
{
	t_phil	*temp;
	t_phil	*next;

	if (data->pids)
		free(data->pids);
	if (data->forks != SEM_FAILED)
		sem_close(data->forks);
	if (data->write_sem != SEM_FAILED)
		sem_close(data->write_sem);
	if (data->dead_sem != SEM_FAILED)
		sem_close(data->dead_sem);
	if (data->meals_sem != SEM_FAILED)
		sem_close(data->meals_sem);
	temp = data->philos.first;
	while (temp)
	{
		next = temp->next;
		free(temp);
		temp = next;
	}
}

static bool	init_semaphores(t_data *data)
{
	cleanup_semaphores();
	data->forks = sem_open(SEM_FORKS, O_CREAT, 0644, data->total);
	if (data->forks == SEM_FAILED)
		return (false);
	data->write_sem = sem_open(SEM_WRITE, O_CREAT, 0644, 1);
	if (data->write_sem == SEM_FAILED)
		return (false);
	data->dead_sem = sem_open(SEM_DEAD, O_CREAT, 0644, 1);
	if (data->dead_sem == SEM_FAILED)
		return (false);
	data->meals_sem = sem_open(SEM_MEALS, O_CREAT, 0644, 1);
	if (data->meals_sem == SEM_FAILED)
		return (false);
	return (true);
}

bool	init_data(t_data *data)
{
	size_t	start_time;

	data->philos.first = NULL;
	data->philos.last = NULL;
	data->pids = malloc(sizeof(pid_t) * data->total);
	if (!data->pids)
		return (false);
	if (!get_time(&start_time))
	{
		free(data->pids);
		return (false);
	}
	data->start = start_time;
	if (!init_semaphores(data))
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