/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ekakhmad <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/01 00:08:54 by ekakhmad          #+#    #+#             */
/*   Updated: 2025/09/09 23:15:49 by ekakhmad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_BONUS_H
# define PHILO_BONUS_H

# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>
# include <stdbool.h>
# include <limits.h>
# include <signal.h>
# include <fcntl.h>
# include <semaphore.h>
# include <sys/wait.h>

# define SEM_FORKS "/philo_forks"
# define SEM_WRITE "/philo_write"
# define SEM_DEAD "/philo_dead"
# define SEM_MEALS "/philo_meals"

typedef enum e_psa
{
	take_fork,
	eating,
	sleeping,
	thinking,
	died
}	t_psa;

struct s_data;

typedef struct s_phil
{
	int				id;
	int				meals_eaten;
	size_t			last_meal;
	size_t			life;
	pid_t			pid;
	pthread_t		monitor;
	sem_t			*forks;
	sem_t			*write_sem;
	sem_t			*dead_sem;
	sem_t			*meals_sem;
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
	t_list	philos;
	pid_t	*pids;
	sem_t	*forks;
	sem_t	*write_sem;
	sem_t	*dead_sem;
	sem_t	*meals_sem;
	int		total;
	int		time_die;
	int		time_eat;
	int		time_sleep;
	int		must_eat;
	size_t	start;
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
void	cleanup_semaphores(void);

#endif