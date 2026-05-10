/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/08 18:50:29 by bconejo-          #+#    #+#             */
/*   Updated: 2026/05/10 15:13:48 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	only_one_philo(t_philo *philo)
{
	pthread_mutex_lock(&philo->config->forks[0]);
	print_message(philo, "has taken a fork");
	precise_sleep(philo->config->time_to_die, philo);
	pthread_mutex_unlock(&philo->config->forks[0]);
}

static void	take_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(&philo->config->forks[philo->right_fork]);
		print_message(philo, "has taken a fork");
		pthread_mutex_lock(&philo->config->forks[philo->left_fork]);
		print_message(philo, "has taken a fork");
	}
	else
	{
		precise_sleep(5, philo);
		pthread_mutex_lock(&philo->config->forks[philo->left_fork]);
		print_message(philo, "has taken a fork");
		pthread_mutex_lock(&philo->config->forks[philo->right_fork]);
		print_message(philo, "has taken a fork");
	}
	pthread_mutex_lock(&philo->config->mutex_last_meal);
	philo->last_meal = get_time();
	pthread_mutex_unlock(&philo->config->mutex_last_meal);
}

static void	philo_eat(t_philo *philo)
{
	take_forks(philo);
	if (!philo->config->dead_flag)
		print_message(philo, "is eating");
	precise_sleep(philo->config->time_to_eat, philo);
	pthread_mutex_lock(&philo->config->mutex_dead);
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->config->mutex_dead);
	pthread_mutex_unlock(&philo->config->forks[philo->left_fork]);
	pthread_mutex_unlock(&philo->config->forks[philo->right_fork]);
}

static void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->config->n_philos == 1)
		only_one_philo(philo);
	else
	{
		if (philo->id % 2 == 0)
			precise_sleep(1, philo);
		pthread_mutex_lock(&philo->config->mutex_dead);
		while (philo->config->dead_flag == 0 && (philo->config->must_eat < 0
				|| philo->meals_eaten < philo->config->must_eat))
		{
			pthread_mutex_unlock(&philo->config->mutex_dead);
			print_message(philo, "is thinking");
			precise_sleep(10, philo);
			philo_eat(philo);
			print_message(philo, "is sleeping");
			precise_sleep(philo->config->time_to_sleep, philo);
			pthread_mutex_lock(&philo->config->mutex_dead);
		}
		pthread_mutex_unlock(&philo->config->mutex_dead);
	}
	return (NULL);
}

void	run_philosophers(t_config *config)
{
	int				i;

	config->start_time = get_time();
	i = 0;
	while (i < config->n_philos)
	{
		config->philos[i].last_meal = config->start_time;
		pthread_create(&config->philos[i].thread, NULL, philo_routine,
			&config->philos[i]);
		i++;
	}
	pthread_create(&config->philo_master, NULL, philo_master, config);
	i = 0;
	while (i < config->n_philos)
	{
		pthread_join(config->philos[i].thread, NULL);
		i++;
	}
	pthread_join(config->philo_master, NULL);
}
