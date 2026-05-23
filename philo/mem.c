/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mem.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 12:31:33 by mkugan            #+#    #+#             */
/*   Updated: 2025/09/18 16:24:15 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_free(t_sim *sim)
{
	int	i;

	if (sim->forks)
	{
		i = 0;
		while (i < sim->settings->n)
			pthread_mutex_destroy(&sim->forks[i++].lock);
		free(sim->forks);
	}
	if (sim->threads)
		free(sim->threads);
	if (sim->philos)
		free(sim->philos);
	pthread_mutex_destroy(&sim->state_lock);
	pthread_mutex_destroy(&sim->printer);
}

int	ft_allocate(t_sim *sim)
{
	sim->forks = malloc(sizeof(t_fork) * sim->settings->n);
	sim->threads = malloc(sizeof(pthread_t) * sim->settings->n);
	sim->philos = malloc(sizeof(t_philo) * sim->settings->n);
	if (!sim->forks || !sim->threads || !sim->philos)
	{
		ft_free(sim);
		return (-1);
	}
	if (ft_init_forks(sim) || ft_init_philos(sim) || ft_init_threads(sim))
	{
		ft_free(sim);
		return (-1);
	}
	return (0);
}
