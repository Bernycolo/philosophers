/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/08 20:02:44 by bconejo-          #+#    #+#             */
/*   Updated: 2026/05/09 03:17:30 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	precise_sleep(int duration_ms, t_philo *philo)
{
	long	start;

	start = get_time();
	while (get_time() - start < duration_ms)
	{
		pthread_mutex_lock(&philo->config->mutex_dead);
		if (philo->config->dead_flag)
		{
			pthread_mutex_unlock(&philo->config->mutex_dead);
			return ;
		}
		pthread_mutex_unlock(&philo->config->mutex_dead);
		usleep(100);
	}
}

void	print_message(t_philo *philo, char *message)
{
	long	timestamp;

	timestamp = get_time() - philo->config->start_time;
	pthread_mutex_lock(&philo->config->mutex_dead);
	if (philo->config->dead_flag)
	{
		pthread_mutex_unlock(&philo->config->mutex_dead);
		return ;
	}
	pthread_mutex_lock(&philo->config->mutex_print);
	printf("%ld %i %s\n", timestamp, philo->id, message);
	pthread_mutex_unlock(&philo->config->mutex_print);
	pthread_mutex_unlock(&philo->config->mutex_dead);
}
