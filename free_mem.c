/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_mem.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/07 14:52:53 by bconejo-          #+#    #+#             */
/*   Updated: 2026/05/07 18:48:39 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	free_forks(t_config *config)
{
	int	i;

	if (config->forks)
	{
		i = 0;
		while (i < config->n_philos)
		{
			pthread_mutex_destroy(&config->forks[i]);
			i++;
		}
		free(config->forks);
		config->forks = NULL;
	}
}

void	free_all(t_config *config)
{
	free_forks(config);
	if (config->philos)
		free(config->philos);
	config->philos = NULL;
	if (config->mutex_initialized)
	{
		pthread_mutex_destroy(&config->mutex_dead);
		pthread_mutex_destroy(&config->mutex_print);
	}
}
