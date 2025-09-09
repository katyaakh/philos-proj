/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thrd_start_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ekakhmad <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 23:52:14 by ekakhmad          #+#    #+#             */
/*   Updated: 2025/09/09 23:15:49 by ekakhmad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

static void	*death_check(void *arg)
{
	t_phil	*phil;
	size_t	current_time;

	phil = (t_phil *)arg;
	while (1)
	{
		if (!get_time(&current_time))
			exit(1);
		if (current_time > phil->life)
		{
			announcer(phil, died);
			sem_wait(phil->dead_sem);
			exit(1);
		}
		if (phil->data->must_eat != -1)
		{
			sem_wait(phil->meals_sem);
			if (phil->meals_eaten >= phil->data->must_eat)
			{
				sem_post(phil->meals_sem);
				exit(0);
			}
			sem_post(phil->meals_sem);
		}
		usleep(50);
	}
	return (NULL);
}

static int	philo_proc(t_phil *phil)
{
	size_t	current_time;

	if (!get_time(&current_time))
		return (1);
	phil->last_meal = current_time;
	phil->life = current_time + phil->data->time_die;
	if (pthread_create(&phil->monitor, NULL, death_check, phil) != 0)
		return (1);
	pthread_detach(phil->monitor);
	if (phil->id % 2 == 0)
		usleep(1000);
	while (1)
	{
		if (!take_forks(phil))
			break ;
		if (!philo_eat(phil))
			break ;
		if (!sleep_think(phil))
			break ;
	}
	return (0);
}

bool	thrd_start(t_data *data)
{
	int		i;
	pid_t	pid;
	t_phil	*temp;

	i = 0;
	temp = data->philos.first;
	while (i < data->total)
	{
		pid = fork();
		if (pid < 0)
		{
			while (--i >= 0)
				kill(data->pids[i], SIGTERM);
			return (false);
		}
		if (pid == 0)
		{
			philo_proc(temp);
			exit(0);
		}
		data->pids[i] = pid;
		temp = temp->next;
		i++;
	}
	return (true);
}