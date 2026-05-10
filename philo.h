/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 14:06:27 by bconejo-          #+#    #+#             */
/*   Updated: 2026/05/10 18:25:55 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef enum e_status
{
	SUCCESS = 1,
	FAILURE = 0
}	t_status;

typedef struct s_config	t_config;

typedef struct s_philo
{
	int				id;
	int				left_fork;
	int				right_fork;
	int				meals_eaten;
	long			last_meal;
	pthread_t		thread;
	t_config		*config;
}	t_philo;

typedef struct s_config
{
	int				n_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				must_eat;
	int				dead_flag;
	int				mutex_initialized;
	long			start_time;
	pthread_mutex_t	mutex_dead;
	pthread_mutex_t	mutex_last_meal;
	pthread_mutex_t	mutex_print;
	pthread_mutex_t	*forks;
	t_philo			*philos;
	pthread_t		philo_master;
}					t_config;

/*					Parse input				*/
int					parse_in(int i, char **av, t_config *config);

/*					Initialization				*/
int					init(t_config *config);

/*					Memory management			*/
void				free_all(t_config *config);
void				free_forks(t_config *config);

/*					Simulation				*/
void				run_philosophers(t_config *config);

/*					Utilities					*/
long				get_time(void);
void				precise_sleep(int duration_ms, t_philo *philo);
void				print_message(t_philo *philo, char *message, int must_die);

/*					Monitoring					*/
void				*philo_master(void *arg);

#endif