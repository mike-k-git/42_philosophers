/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 12:31:26 by mkugan            #+#    #+#             */
/*   Updated: 2025/08/14 16:47:39 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_init_forks(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->settings->n)
	{
		if (pthread_mutex_init(&sim->forks[i].lock, NULL))
			return (-1);
		sim->forks[i++].state = 0;
	}
	return (0);
}

int	ft_init_philos(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->settings->n)
	{
		sim->philos[i].id = i + 1;
		sim->philos[i].sim = sim;
		sim->philos[i].meals = 0;
		sim->philos[i].left_fork = i;
		sim->philos[i].right_fork = (i + 1) % sim->settings->n;
		sim->philos[i].has_left_fork = 0;
		sim->philos[i].has_right_fork = 0;
		sim->philos[i].last_meal_ms = sim->start;
		if (pthread_mutex_init(&sim->philos[i].meals_lock, NULL))
			return (-1);
		if (pthread_mutex_init(&sim->philos[i].last_meal_lock, NULL))
			return (-1);
		i++;
	}
	return (0);
}

int	ft_init_monitor(t_sim *sim)
{
	if (pthread_create(&sim->monitor, NULL, ft_monitor, sim))
		return (-1);
	if (pthread_join(sim->monitor, NULL))
		return (-1);
	return (0);
}

int	ft_init_threads(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->settings->n)
	{
		if (pthread_create(&sim->threads[i], NULL, ft_routine, &sim->philos[i]))
			return (-1);
		i++;
	}
	if (ft_init_monitor(sim))
		return (-1);
	i = 0;
	while (i < sim->settings->n)
	{
		if (pthread_join(sim->threads[i++], NULL))
			return (-1);
	}
	return (0);
}
