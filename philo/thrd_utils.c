/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thrd_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ekakhmad <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 23:52:14 by ekakhmad          #+#    #+#             */
/*   Updated: 2025/09/09 23:34:50 by ekakhmad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
#include <unistd.h>

static void	write_number(size_t num)
{
	char	buf[50];
	int		len;

	len = 0;
	while (num > 0)
	{
		buf[len++] = (num % 10) + '0';
		num /= 10;
	}
	while (--len >= 0)
		write(1, &buf[len], 1);
}

static void	print_msg(size_t time, int id, char *msg)
{
	int	i;

	write_number(time);
	write(1, " ", 1);
	write_number(id);
	write(1, " ", 1);
	i = 0;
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
	pthread_mutex_lock(&phil->data->sync);
	time = time - phil->data->start;
	print(phil, &act, &time);
	if (act != died)
		pthread_mutex_unlock(&phil->data->sync);
	return (true);
}