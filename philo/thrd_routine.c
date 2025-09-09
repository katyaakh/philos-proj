/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thrd_routine.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ekakhmad <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 23:52:14 by ekakhmad          #+#    #+#             */
/*   Updated: 2025/09/09 23:34:50 by ekakhmad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	unlock_forks(t_phil *phil)
{
	pthread_mutex_unlock(phil->r_fork);
	pthread_mutex_unlock(phil->l_fork);
}

static bool	check_dinner_status(t_phil *phil)
{
	pthread_mutex_lock(&phil->data->flag);
	if (!phil->data->dinner)
	{
		pthread_mutex_unlock(&phil->data->flag);
		return (false);
	}
	pthread_mutex_unlock(&phil->data->flag);
	return (true);
}

static bool	handle_actions(t_phil *phil)
{
	if (!check_dinner_status(phil))
		return (false);
	if (!take_forks(phil))
		return (false);
	if (!philo_eat(phil))
	{
		unlock_forks(phil);
		return (false);
	}
	if (!sleep_think(phil))
	{
		unlock_forks(phil);
		return (false);
	}
	return (true);
}

void	*thrd(void *arg)
{
	t_phil	*phil;
	size_t	current_time;

	phil = (t_phil *)arg;
	if (!get_time(&current_time))
		return (NULL);
	phil->last_meal = current_time;
	phil->life = current_time + phil->data->time_die;
	if (phil->id % 2 == 0)
		usleep(1000);
	while (true)
	{
		if (!handle_actions(phil))
			break ;
	}
	return (NULL);
}
