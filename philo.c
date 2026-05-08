/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 14:14:12 by bconejo-          #+#    #+#             */
/*   Updated: 2026/05/08 18:47:28 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	print_config(t_config *config)
{
	int	i;

	printf("philos: %d\n", config->n_philos);
	printf("start: %ld\n", config->start_time);
	printf("die: %d\n", config->time_to_die);
	printf("eat: %d\n", config->time_to_eat);
	printf("sleep: %d\n", config->time_to_sleep);
	printf("must eat: %d\n", config->must_eat);
	i = 0;
	while (i < config->n_philos)
	{
		printf("philo %i forks l: %i r: %i last meal: %ld\n",
			i + 1, config->philos[i].left_fork,
			config->philos[i].right_fork, config->philos[i].last_meal);
		i++;
	}
}

int	main(int ac, char **av)
{
	t_config		config;

	if (!parse_in(ac, av, &config))
		return (EXIT_FAILURE);
	if (!init(&config))
		return (write (2, "Memory allocated error\n", 23), EXIT_FAILURE);
	run_philosophers(&config);
	print_config(&config);
	free_all(&config);
	return (EXIT_SUCCESS);
}
