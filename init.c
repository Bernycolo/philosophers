/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 12:44:24 by bconejo-          #+#    #+#             */
/*   Updated: 2026/05/07 13:34:28 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	init_config(t_config *config)
{
	config->start_time = 0;
	config->dead_flag = 0;
	pthread_mutex_init(&config->mutex_dead, NULL);
	pthread_mutex_init(&config->mutex_print, NULL);
	config->forks = NULL;
}

static void	init_forks(t_config *config)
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

static void	init_philos(t_config *config)
{
	int	i;

	config->philos = malloc(sizeof(*config->philos) * config->n_philos);
	i = 0;
	while (i < config->n_philos)
	{
		config->philos[i].id = i;
		config->philos[i].left_fork = config->philos[i].id;
		if (i == 0)
			config->philos[i].left_fork = config->n_philos;
		config->philos[i].right_fork = config->philos[i].id + 1 % 2;
		config->philos[i].meals_eaten = 0;
		config->philos[i].last_meal = config->start_time;
		config->philos[i].config = config;
		i++;
	}
}

void	init(t_config *config)
{
	struct timeval	tv;

	init_config(config);
	init_forks(config);
	gettimeofday(&tv, NULL);
	config->start_time = (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
	init_philos(config);
}
