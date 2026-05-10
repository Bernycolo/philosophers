/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 12:44:24 by bconejo-          #+#    #+#             */
/*   Updated: 2026/05/10 13:31:20 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	init_config(t_config *config)
{
	config->start_time = 0;
	config->dead_flag = 0;
	config->mutex_initialized = 0;
	config->forks = NULL;
	config->philos = NULL;
}

static int	init_forks(t_config *config)
{
	int	i;

	i = 0;
	config->forks = malloc(sizeof(*config->forks) * config->n_philos);
	if (!config->forks)
		return (FAILURE);
	while (i < config->n_philos)
	{
		if (pthread_mutex_init(&config->forks[i], NULL) != 0)
		{
			while (i-- > 0)
				pthread_mutex_destroy(&config->forks[i]);
			free(config->forks);
			config->forks = NULL;
			return (FAILURE);
		}
		i++;
	}
	return (SUCCESS);
}

static int	init_philos(t_config *config)
{
	int	i;

	config->philos = malloc(sizeof(*config->philos) * config->n_philos);
	if (!config->philos)
	{
		free_forks(config);
		return (FAILURE);
	}
	i = 0;
	while (i < config->n_philos)
	{
		config->philos[i].id = i;
		config->philos[i].left_fork = config->philos[i].id;
		config->philos[i].right_fork = (i + 1) % config->n_philos;
		config->philos[i].meals_eaten = 0;
		config->philos[i].last_meal = 0;
		config->philos[i].config = config;
		i++;
	}
	return (SUCCESS);
}

int	init(t_config *config)
{
	init_config(config);
	if (!init_forks(config))
		return (FAILURE);
	if (!init_philos(config))
		return (FAILURE);
	if (pthread_mutex_init(&config->mutex_dead, NULL) != 0)
		return (free_all(config), FAILURE);
	if (pthread_mutex_init(&config->mutex_last_meal, NULL) != 0)
	{
		pthread_mutex_destroy(&config->mutex_dead);
		return (free_all(config), FAILURE);
	}
	if (pthread_mutex_init(&config->mutex_print, NULL) != 0)
	{
		pthread_mutex_destroy(&config->mutex_last_meal);
		pthread_mutex_destroy(&config->mutex_dead);
		free_all(config);
		return (FAILURE);
	}
	config->mutex_initialized = 1;
	return (SUCCESS);
}
