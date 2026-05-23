/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 12:05:35 by mkugan            #+#    #+#             */
/*   Updated: 2025/09/18 15:58:12 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	ft_usage(void)
{
	printf("ERROR: invalid argument\n");
	printf("Usage: ./philo number_of_philosophers time_to_die \
time_to_eat time_to_sleep [number_of_times_each_philosophers_must_eat]\n");
	printf("\t 0 < number_of_philosophers < 201\n");
	printf("\t 0 < time_to_die < 10001 ms\n");
	printf("\t 0 < time_to_eat > 10001 ms\n");
	printf("\t 0 < time_to_sleep < 10001 ms\n");
	printf("\t 1 < [number_of_times_each_philosophers_must_eat] < 10001\n");
}

static int	ft_get_int(const char *s)
{
	if (ft_validate_int(s))
		return (ft_atoi(s));
	return (-1);
}

static int	ft_settings(t_settings *s, int argc, char *argv[])
{
	s->n = ft_get_int(argv[1]);
	s->die = (long)ft_get_int(argv[2]);
	s->eat = (long)ft_get_int(argv[3]);
	s->sleep = (long)ft_get_int(argv[4]);
	if (argc == 6)
	{
		s->meals = ft_get_int(argv[5]);
		if (s->meals < 1 || s->meals > 1000)
			return (-1);
	}
	if (s->n < 1 || s->n > 200 || s->die < 1 || s->die > 10000
		|| s->eat < 1 || s->eat > 10000 || s->sleep < 1 || s->sleep > 10000)
		return (-1);
	if (s->n % 2 == 0)
		s->think = 0;
	else
		s->think = s->eat * 2 - s->sleep;
	if (s->think < 0)
		s->think = 0;
	return (0);
}

int	ft_setup(t_sim *sim, int argc, char *argv[])
{
	if ((argc != 5 && argc != 6) || ft_settings(sim->settings, argc, argv))
	{
		ft_usage();
		return (-1);
	}
	sim->start = ft_get_time_ms() + sim->settings->n * 4;
	return (0);
}
