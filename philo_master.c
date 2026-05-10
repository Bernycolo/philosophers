/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_master.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/09 02:17:18 by bconejo-          #+#    #+#             */
/*   Updated: 2026/05/10 14:34:52 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_death(t_config *config)
{
	int		i;
	int		completed;
	long	timestamp;

	i = 0;
	while (i < config->n_philos)
	{
		pthread_mutex_lock(&config->mutex_dead);
		completed = (config->must_eat != -1
				&& (config->philos[i].meals_eaten >= config->must_eat));
		pthread_mutex_lock(&config->mutex_last_meal);
		if (!completed
			&& (get_time() - config->philos[i].last_meal) > config->time_to_die)
		{
			pthread_mutex_unlock(&config->mutex_last_meal);
			config->dead_flag = 1;
			pthread_mutex_unlock(&config->mutex_dead);
			pthread_mutex_lock(&config->mutex_print);
			timestamp = get_time() - config->start_time;
			printf("%ld %i died\n", timestamp, config->philos[i].id + 1);
			pthread_mutex_unlock(&config->mutex_print);
			return (SUCCESS);
		}
		pthread_mutex_unlock(&config->mutex_last_meal);
		pthread_mutex_unlock(&config->mutex_dead);
		i++;
	}
	return (FAILURE);
}

static int	check_must_eat(t_config *config)
{
	int	i;
	int	eat;

	if (config->must_eat == -1)
		return (FAILURE);
	i = 0;
	eat = 1;
	while (i < config->n_philos)
	{
		pthread_mutex_lock(&config->mutex_dead);
		if (config->must_eat > config->philos[i].meals_eaten)
			eat = 0;
		pthread_mutex_unlock(&config->mutex_dead);
		i++;
	}
	if (eat)
	{
		pthread_mutex_lock(&config->mutex_dead);
		config->dead_flag = 1;
		pthread_mutex_unlock(&config->mutex_dead);
	}
	return (eat);
}

void	*philo_master(void *arg)
{
	t_config	*config;

	config = (t_config *)arg;
	while (1)
	{
		pthread_mutex_lock(&config->mutex_dead);
		if (config->dead_flag == 1)
		{
			pthread_mutex_unlock(&config->mutex_dead);
			return (NULL);
		}
		pthread_mutex_unlock(&config->mutex_dead);
		if (check_death(config))
			return (NULL);
		if (check_must_eat(config))
			return (NULL);
		precise_sleep(5, &config->philos[0]);
	}
	return (NULL);
}
