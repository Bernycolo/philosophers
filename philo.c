/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 14:14:12 by bconejo-          #+#    #+#             */
/*   Updated: 2026/05/10 17:50:40 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char **av)
{
	t_config		config;

	if (!parse_in(ac, av, &config))
		return (EXIT_FAILURE);
	if (!init(&config))
		return (write (2, "Memory allocation error\n", 23), EXIT_FAILURE);
	run_philosophers(&config);
	free_all(&config);
	return (EXIT_SUCCESS);
}
