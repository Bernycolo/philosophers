/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 14:14:12 by bconejo-          #+#    #+#             */
/*   Updated: 2026/05/04 19:40:12 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	init_config(t_config *config)
{
	config->n_philos = 0;
	config->start_timestamp = 0;
	config->time_to_die = 0;
	config->time_to_eat = 0;
	config->time_to_sleep = 0;
	config->must_eat = -1;
}

int	main(int ac, char **av)
{
	t_config		config;
	struct timeval	tv;

	init_config(&config);
	if (ac == 5 || ac == 6)
	{
		parse_in(ac, av, &config);
		gettimeofday(&tv, NULL);
		config.start_timestamp = (tv.tv_sec * 1000) + (tv.tv_usec / 1000);
		printf("philos: %d\n", config.n_philos);
		printf("start: %ld\n", config.start_timestamp);
		printf("die: %d\n", config.time_to_die);
		printf("eat: %d\n", config.time_to_eat);
		printf("sleep: %d\n", config.time_to_sleep);
		printf("must eat: %d\n", config.must_eat);
	}
	return (0);
}
