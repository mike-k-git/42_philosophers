/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 19:41:33 by mkugan            #+#    #+#             */
/*   Updated: 2025/09/18 15:53:03 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*ft_one(t_philo *p)
{
	pthread_mutex_lock(&p->sim->forks[p->left_fork].lock);
	ft_safe_print(p, ACTION_TAKE_FORK);
	ft_sleep(p->sim, p->sim->settings->die);
	pthread_mutex_unlock(&p->sim->forks[p->left_fork].lock);
	return (NULL);
}

void	*ft_routine(void *p_ptr)
{
	t_philo	*p;

	p = (t_philo *)p_ptr;
	while (ft_get_time_ms() < p->sim->start)
		usleep(100);
	if (p->id % 2 == 0)
		usleep(1000);
	if (p->sim->settings->n == 1)
		return (ft_one(p));
	while (ft_is_running(p->sim))
	{
		ft_take_forks(p);
		ft_eat(p);
		ft_release_fork(p);
		if (!ft_is_running(p->sim))
			break ;
		ft_safe_print(p, ACTION_SLEEPING);
		ft_sleep(p->sim, p->sim->settings->sleep);
		if (!ft_is_running(p->sim))
			break ;
		ft_safe_print(p, ACTION_THINKING);
		ft_sleep(p->sim, p->sim->settings->think);
	}
	return (NULL);
}
