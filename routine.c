/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/08 18:50:29 by bconejo-          #+#    #+#             */
/*   Updated: 2026/05/08 20:57:41 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	philo_think(t_philo *philo)
{
	long			now;
	long			timestamp;

	now = get_time();
	pthread_mutex_lock(&philo->config->mutex_print);
	timestamp = now - philo->config->start_time;
	printf("%ld %i is thinking\n", timestamp, philo->id);
	pthread_mutex_unlock(&philo->config->mutex_print);
}

void	philo_eat(t_philo *philo)
{
	long			now;
	long			timestamp;

	now = get_time();
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(&philo->config->forks[philo->right_fork]);
		timestamp = now - philo->config->start_time;
		printf("%ld %i has taken a fork\n", timestamp, philo->id);
		pthread_mutex_lock(&philo->config->forks[philo->left_fork]);
		timestamp = now - philo->config->start_time;
		printf("%ld %i has taken a fork\n", timestamp, philo->id);
	}
	else
	{
		pthread_mutex_lock(&philo->config->forks[philo->left_fork]);
		timestamp = now - philo->config->start_time;
		printf("%ld %i has taken a fork\n", timestamp, philo->id);
		pthread_mutex_lock(&philo->config->forks[philo->right_fork]);
		timestamp = now - philo->config->start_time;
		printf("%ld %i has taken a fork\n", timestamp, philo->id);
	}
	pthread_mutex_lock(&philo->config->mutex_print);
	timestamp = now - philo->config->start_time;
	printf("%ld %i is eating\n", timestamp, philo->id);
	pthread_mutex_unlock(&philo->config->mutex_print);
	pthread_mutex_lock(&philo->config->mutex_dead);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->config->mutex_dead);
	precise_sleep(philo->config->time_to_eat, philo);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		usleep(500);
	while (philo->config->dead_flag == 0 && philo->config->must_eat > 0)
	{
		philo_think(philo);
		take_fork();
		philo_eat();
		drop_fork();
		philo_sleep();
	}
}

void	run_philosophers(t_config *config)
{
	struct timeval	tv;
	int				i;

	i = 0;
	gettimeofday(&tv, NULL);
	config->start_time = (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
	while (i < config->n_philos)
		config->philos[i++].last_meal = config->start_time;
}
