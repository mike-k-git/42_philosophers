/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 12:31:26 by mkugan            #+#    #+#             */
/*   Updated: 2025/09/22 16:58:21 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static char	*ft_sem_gen(int i)
{
	char	*id;
	char	*full_name;

	id = ft_itoa(i);
	if (id == NULL)
		return (NULL);
	full_name = ft_strjoin("/philos_", id);
	if (full_name == NULL)
	{
		free(id);
		return (NULL);
	}
	free(id);
	return (full_name);
}

int	ft_init_philos(t_sim *sim)
{
	int		i;
	char	*lock;

	i = 0;
	while (i < sim->settings->n)
	{
		sim->philos[i].id = i + 1;
		sim->philos[i].sim = sim;
		sim->philos[i].meals = 0;
		sim->philos[i].last_meal_ms = sim->start;
		sim->philos[i].local_monitor = 0;
		sim->philos[i].dead = 0;
		lock = ft_sem_gen(i + 1);
		if (lock == NULL)
		{
			ft_free(sim, i);
			return (1);
		}
		sem_unlink(lock);
		sim->philos[i].lock = sem_open(lock, O_CREAT, 0644, 1);
		sem_unlink(lock);
		free(lock);
		i++;
	}
	return (0);
}

int	ft_fork(t_sim *sim)
{
	int		i;

	i = 0;
	while (i < sim->settings->n)
	{
		sim->philos[i].pid = fork();
		if (sim->philos[i].pid == 0 && sim->settings->n > 1)
			ft_routine(&sim->philos[i]);
		else if (sim->philos[i].pid == 0)
			ft_routine_one(&sim->philos[i]);
		i++;
	}
	return (0);
}
