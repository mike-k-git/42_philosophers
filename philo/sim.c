/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 13:23:46 by mkugan            #+#    #+#             */
/*   Updated: 2025/08/14 13:28:40 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_stop(t_sim *sim)
{
	pthread_mutex_lock(&sim->state_lock);
	sim->running = 0;
	pthread_mutex_unlock(&sim->state_lock);
}

int	ft_is_running(t_sim *sim)
{
	int	r;

	pthread_mutex_lock(&sim->state_lock);
	r = sim->running;
	pthread_mutex_unlock(&sim->state_lock);
	return (r);
}

int	ft_all_done(t_sim *sim)
{
	int	i;
	int	done;

	if (sim->settings->meals == 0)
		return (0);
	i = 0;
	while (i < sim->settings->n)
	{
		pthread_mutex_lock(&sim->philos[i].meals_lock);
		done = sim->philos[i].meals >= sim->settings->meals;
		pthread_mutex_unlock(&sim->philos[i].meals_lock);
		if (!done)
			return (0);
		i++;
	}
	return (1);
}
