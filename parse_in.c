/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_in.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 16:56:16 by bconejo-          #+#    #+#             */
/*   Updated: 2026/05/04 19:34:10 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long	ft_atol(char *str)
{
	long	n;
	int		i;

	i = 0;
	n = 0;
	if (str[i] == '-')
		return (0);
	while (str[i] >= '0' && str[i] <= '9')
	{
		n = (10 * n + (str[i] - '0'));
		i++;
	}
	return (n);
}

int	parse_in(int i, char **str, t_config *config)
{
	config->n_philos = ft_atol(str[1]);
	config->time_to_die = ft_atol(str[2]);
	config->time_to_eat = ft_atol(str[3]);
	config->time_to_sleep = ft_atol(str[4]);
	if (i == 6)
		config->must_eat = ft_atol(str[5]);
	return (0);
}
