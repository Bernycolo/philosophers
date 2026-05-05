/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 14:14:12 by bconejo-          #+#    #+#             */
/*   Updated: 2026/05/05 20:02:48 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	init_config(t_config *config)
{
	config->n_philos = 0;
	config->start_time = 0;
	config->time_to_die = 0;
	config->time_to_eat = 0;
	config->time_to_sleep = 0;
	config->must_eat = -1;
	config->dead_flag = 0;
	pthread_mutex_init(&config->mutex_dead, NULL);
	pthread_mutex_init(&config->mutex_print, NULL);
	config->forks = NULL;
}

void	init_forks(t_config *config)
{
	int	i;

	i = 0;
	config->forks = malloc(sizeof(*config->forks) * config->n_philos);
	while (i < config->n_philos)
	{
		pthread_mutex_init(&config->forks[i], NULL);
		i++;
	}
}

void	init_philos(t_config *config)
{
	int	i;

	config->philos = malloc(sizeof(*config->philos) * config->n_philos);
	i = 0;
	while (i < config->n_philos)
	{
		config->philos[i].id = i;
		config->philos[i].left_fork = config->philos[i].id;
		config->philos[i].right_fork = config->philos[i].id + 1 % 2;
		config->philos[i].meals_eaten = 0;
		config->philos[i].last_meal = config->start_time;
		config->philos[i].config = config;
		i++;
	}
}

int	main(int ac, char **av)
{
	t_config		config;
	struct timeval	tv;

	init_config(&config);
	if (ac == 5 || ac == 6)
	{
		if (parse_in(ac, av, &config))
		{
			init_forks(&config);
			init_philos(&config);
			gettimeofday(&tv, NULL);
			config.start_time = (tv.tv_sec) + (tv.tv_usec * 1e-6);
			printf("philos: %d\n", config.n_philos);
			printf("start: %ld\n", config.start_time);
			printf("die: %d\n", config.time_to_die);
			printf("eat: %d\n", config.time_to_eat);
			printf("sleep: %d\n", config.time_to_sleep);
			printf("must eat: %d\n", config.must_eat);
			printf("forks l: %i r: %i\n", config.philos[3].left_fork,
				config.philos[3].right_fork);
			printf("forks l: %i r: %i\n", config.philos[4].left_fork,
				config.philos[4].right_fork);
		}
		else
			write (2, "Number wrong\n", 13);
	}
	else
		write (2, "Wrong arguments number\n", 23);
	return (0);
}
