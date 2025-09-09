/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ekakhmad <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 00:08:54 by ekakhmad          #+#    #+#             */
/*   Updated: 2025/09/09 23:34:50 by ekakhmad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static bool	parse_arg(const char *str, int *val)
{
	long	result;
	int		i;

	result = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9' || i > 9)
			return (false);
		result = result * 10 + (str[i] - '0');
		i++;
	}
	if (result > INT_MAX || result <= 0)
		return (false);
	*val = (int)result;
	return (true);
}

static bool	validate_args(int argc, char **argv, t_data *data)
{
	if (argc != 5 && argc != 6)
		return (false);
	if (!parse_arg(argv[1], &data->total))
		return (false);
	if (!parse_arg(argv[2], &data->time_die))
		return (false);
	if (!parse_arg(argv[3], &data->time_eat))
		return (false);
	if (!parse_arg(argv[4], &data->time_sleep))
		return (false);
	data->must_eat = -1;
	if (argc == 6 && !parse_arg(argv[5], &data->must_eat))
		return (false);
	return (true);
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (!validate_args(argc, argv, &data))
	{
		write(2, "Error: Invalid arguments\n", 24);
		return (1);
	}
	if (!init_data(&data))
	{
		write(2, "Error: Initialization failed\n", 28);
		return (1);
	}
	if (!thrd_start(&data))
	{
		write(2, "Error: Thread creation failed\n", 29);
		cleanup(&data);
		return (1);
	}
	cleanup(&data);
	return (0);
}
