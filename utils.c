/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/08 20:02:44 by bconejo-          #+#    #+#             */
/*   Updated: 2026/05/10 16:09:35 by bconejo-         ###   ########.fr       */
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
	while (1)
	{
		pthread_mutex_lock(&philo->config->mutex_dead);
		if (philo->config->dead_flag)
		{
			pthread_mutex_unlock(&philo->config->mutex_dead);
			return ;
		}
		pthread_mutex_unlock(&philo->config->mutex_dead);
		if (get_time() - start >= duration_ms)
			return ;
		usleep(200);
	}
}

void	print_message(t_philo *philo, char *message, int must_die)
{
	long	timestamp;

	pthread_mutex_lock(&philo->config->mutex_dead);
	if (philo->config->dead_flag)
	{
		pthread_mutex_unlock(&philo->config->mutex_dead);
		if (must_die)
		{
			pthread_mutex_lock(&philo->config->mutex_print);
			timestamp = get_time() - philo->config->start_time;
			printf("%ld %i died\n", timestamp, philo->id + 1);
			pthread_mutex_unlock(&philo->config->mutex_print);
		}
		return ;
	}
	pthread_mutex_unlock(&philo->config->mutex_dead);
	pthread_mutex_lock(&philo->config->mutex_print);
	timestamp = get_time() - philo->config->start_time;
	printf("%ld %i %s\n", timestamp, philo->id + 1, message);
	pthread_mutex_unlock(&philo->config->mutex_print);
}
