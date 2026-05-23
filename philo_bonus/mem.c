/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mem.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 12:31:33 by mkugan            #+#    #+#             */
/*   Updated: 2025/09/22 14:01:04 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_free(t_sim *sim, int n)
{
	int	i;

	if (sim->forks != SEM_FAILED)
		sem_close(sim->forks);
	sem_close(sim->printer);
	i = 0;
	while (i < n)
		sem_close(sim->philos[i++].lock);
	free(sim->philos);
}

int	ft_init_global_sem(t_sim *sim)
{
	sem_unlink(SEM_FORKS);
	sim->forks = sem_open(SEM_FORKS, O_CREAT, 0644, sim->settings->n);
	if (sim->forks == SEM_FAILED)
	{
		ft_free(sim, sim->settings->n);
		return (1);
	}
	sem_unlink(SEM_FORKS);
	sem_unlink(SEM_PRINTER);
	sim->printer = sem_open(SEM_PRINTER, O_CREAT, 0644, 1);
	if (sim->forks == SEM_FAILED)
	{
		ft_free(sim, sim->settings->n);
		return (1);
	}
	sem_unlink(SEM_PRINTER);
	return (0);
}

int	ft_allocate(t_sim *sim)
{
	sim->philos = malloc(sizeof(t_philo) * sim->settings->n);
	if (sim->philos == NULL)
		return (-1);
	if (ft_init_philos(sim) || ft_init_global_sem(sim) || ft_fork(sim))
		return (-1);
	return (0);
}
