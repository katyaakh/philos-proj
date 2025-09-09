/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ekakhmad <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 00:08:54 by ekakhmad          #+#    #+#             */
/*   Updated: 2025/09/09 23:34:50 by ekakhmad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>
# include <stdbool.h>
# include <limits.h>

typedef enum e_psa
{
	take_fork,
	eating,
	sleeping,
	thinking,
	died
}	t_psa;

struct	s_data;

typedef struct s_phil
{
	int				id;
	int				meals_eaten;
	size_t			last_meal;
	size_t			life;
	pthread_t		thread;
	pthread_mutex_t	*l_fork;
	pthread_mutex_t	*r_fork;
	struct s_data	*data;
	struct s_phil	*next;
}	t_phil;

typedef struct s_list
{
	t_phil	*first;
	t_phil	*last;
}	t_list;

typedef struct s_data
{
	t_list			philos;
	pthread_mutex_t	**forks;
	pthread_mutex_t	sync;
	pthread_mutex_t	flag;
	int				total;
	int				time_die;
	int				time_eat;
	int				time_sleep;
	int				must_eat;
	size_t			start;
	bool			dinner;
}	t_data;

bool	spawn_philo(t_data *data);
bool	thrd_start(t_data *data);
bool	take_forks(t_phil *phil);
bool	philo_eat(t_phil *phil);
bool	sleep_think(t_phil *phil);
bool	get_time(size_t *t);
bool	announcer(t_phil *phil, int act);
bool	alarm_clock(t_data *data, size_t time);
bool	init_data(t_data *data);
void	cleanup(t_data *data);
void	*death_check(void *arg);
void	*thrd(void *arg);

#endif