/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thrd_time.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ekakhmad <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/30 23:52:14 by ekakhmad          #+#    #+#             */
/*   Updated: 2025/09/09 23:34:50 by ekakhmad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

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
