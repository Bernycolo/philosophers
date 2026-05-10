/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_in.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bconejo- <bconejo-@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/04 16:56:16 by bconejo-          #+#    #+#             */
/*   Updated: 2026/05/10 18:28:59 by bconejo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static long	ft_atol(char *str)
{
	long	n;
	int		i;
	int		signal;

	signal = 1;
	i = 0;
	n = 0;
	if (str[i] == '-')
	{
		signal = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		n = (10 * n + (str[i] - '0'));
		i++;
	}
	if (str[i])
		return (-1);
	return (n * signal);
}

static int	check_in(int ac, char **av)
{
	long	check_arg;
	int		i;

	i = 1;
	while (i < ac)
	{
		check_arg = ft_atol(av[i]);
		if (check_arg <= 0 || check_arg > INT_MAX)
			return (FAILURE);
		i++;
	}
	return (SUCCESS);
}

int	parse_in(int ac, char **av, t_config *config)
{
	if (ac != 5 && ac != 6)
	{
		write (2, "Invalid number of arguments\n", 28);
		write (2, "\tUsage: ./philo <n of philos>", 29);
		write (2, " <ms to die> <ms to eat> <ms to sleep> ", 39);
		write (2, "[times must eat]\n", 17);
		return (FAILURE);
	}
	else
	{
		if (check_in(ac, av))
		{
			config->n_philos = ft_atol(av[1]);
			config->time_to_die = ft_atol(av[2]);
			config->time_to_eat = ft_atol(av[3]);
			config->time_to_sleep = ft_atol(av[4]);
			if (ac == 6)
				config->must_eat = ft_atol(av[5]);
			else
				config->must_eat = -1;
		}
		else
			return (write(2, "Invalid argument\n", 17), FAILURE);
	}
	return (SUCCESS);
}
