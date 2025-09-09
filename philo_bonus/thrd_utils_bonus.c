/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thrd_utils_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ekakhmad <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 23:52:14 by ekakhmad          #+#    #+#             */
/*   Updated: 2025/09/09 23:15:49 by ekakhmad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"
#include <unistd.h>

static void	print_msg(size_t time, int id, char *msg)
{
	char	buf[50];
	int		i;
	int		len;

	i = 0;
	len = 0;
	while (time > 0)
	{
		buf[len++] = (time % 10) + '0';
		time /= 10;
	}
	while (--len >= 0)
		write(1, &buf[len], 1);
	write(1, " ", 1);
	len = 0;
	while (id > 0)
	{
		buf[len++] = (id % 10) + '0';
		id /= 10;
	}
	while (--len >= 0)
		write(1, &buf[len], 1);
	write(1, " ", 1);
	while (msg[i])
		write(1, &msg[i++], 1);
	write(1, "\n", 1);
}

static void	print(t_phil *phil, int *act, size_t *time)
{
	if (*act == take_fork)
		print_msg(*time, phil->id, "has taken a fork");
	else if (*act == eating)
		print_msg(*time, phil->id, "is eating");
	else if (*act == sleeping)
		print_msg(*time, phil->id, "is sleeping");
	else if (*act == thinking)
		print_msg(*time, phil->id, "is thinking");
	else
		print_msg(*time, phil->id, "died");
}

bool	announcer(t_phil *phil, int act)
{
	size_t	time;

	if (!get_time(&time))
		return (false);
	sem_wait(phil->write_sem);
	time = time - phil->data->start;
	print(phil, &act, &time);
	if (act != died)
		sem_post(phil->write_sem);
	return (true);
}

bool	get_time(size_t *t)
{
	struct timeval	time;

	if (gettimeofday(&time, NULL))
		return (false);
	*t = time.tv_sec * 1000 + time.tv_usec / 1000;
	return (true);
}

bool	alarm_clock(t_data *data __attribute__((unused)), size_t time)
{
	size_t	cur_time;

	while (true)
	{
		if (!get_time(&cur_time))
			return (false);
		if (cur_time >= time)
			break ;
		usleep(100);
	}
	return (true);
}