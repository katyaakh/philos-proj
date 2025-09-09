/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ekakhmad <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 00:08:54 by ekakhmad          #+#    #+#             */
/*   Updated: 2025/09/09 22:38:24 by ekakhmad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

static bool parse_arg(const char *str, int *val)
{
    long    result;
    int     i;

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

static bool validate_args(int argc, char **argv, t_data *data)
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

static void kill_processes(t_data *data)
{
    int i;

    i = 0;
    while (i < data->total)
    {
        if (data->pids[i] > 0)
            kill(data->pids[i], SIGTERM);
        i++;
    }
}

int main(int argc, char **argv)
{
    t_data  data;
    int     status;
    int     i;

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
        write(2, "Error: Process creation failed\n", 30);
        cleanup(&data);
        return (1);
    }
    i = 0;
    while (i < data.total)
    {
        waitpid(-1, &status, 0);
        if (WEXITSTATUS(status) == 1)
        {
            kill_processes(&data);
            break;
        }
        i++;
    }
    cleanup(&data);
    cleanup_semaphores();
    return (0);
}