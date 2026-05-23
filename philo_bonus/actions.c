/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 16:15:52 by mkugan            #+#    #+#             */
/*   Updated: 2025/09/22 16:52:46 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_take_forks(t_philo *p)
{
	sem_wait(p->sim->forks);
	if (ft_safe_print(p, ACTION_TAKE_FORK))
		return (1);
	sem_wait(p->sim->forks);
	if (ft_safe_print(p, ACTION_TAKE_FORK))
		return (1);
	return (0);
}

int	ft_take_fork(t_philo *p)
{
	sem_wait(p->sim->forks);
	if (ft_safe_print(p, ACTION_TAKE_FORK))
		return (1);
	return (0);
}

int	ft_release_forks(t_philo *p)
{
	sem_post(p->sim->forks);
	sem_post(p->sim->forks);
	if (ft_safe_print(p, ACTION_SLEEPING))
		return (1);
	ft_sleep(p->sim, p->sim->settings->sleep);
	if (ft_safe_print(p, ACTION_THINKING))
		return (1);
	return (0);
}

int	ft_eat(t_philo *p)
{
	int	meals;

	sem_wait(p->lock);
	p->last_meal_ms = ft_get_time_ms();
	sem_post(p->lock);
	if (ft_safe_print(p, ACTION_EATING))
		return (1);
	ft_sleep(p->sim, p->sim->settings->eat);
	sem_wait(p->lock);
	p->meals++;
	meals = p->meals;
	sem_post(p->lock);
	if (p->sim->settings->meals > 0 && meals >= p->sim->settings->meals)
	{
		ft_release_forks(p);
		return (1);
	}
	return (0);
}

void	ft_sleep(t_sim *sim, long ms)
{
	long	start;

	(void)sim;
	start = ft_get_time_ms();
	while (ft_get_time_ms() - start < ms)
		usleep(100);
}
