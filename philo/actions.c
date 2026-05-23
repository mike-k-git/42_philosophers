/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 13:45:54 by mkugan            #+#    #+#             */
/*   Updated: 2025/09/18 15:52:35 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_take_second_fork(t_philo *p, int first, int second)
{
	pthread_mutex_lock(&p->sim->forks[second].lock);
	if (!ft_is_running(p->sim))
	{
		p->has_left_fork = 0;
		p->has_right_fork = 0;
		p->sim->forks[first].state = 0;
		pthread_mutex_unlock(&p->sim->forks[first].lock);
		pthread_mutex_unlock(&p->sim->forks[second].lock);
		return ;
	}
	p->sim->forks[second].state = 1;
	if (p->id % 2 == 0)
		p->has_right_fork = 1;
	else
		p->has_left_fork = 1;
	ft_safe_print(p, ACTION_TAKE_FORK);
}

void	ft_take_forks(t_philo *p)
{
	int	first;
	int	second;

	first = p->right_fork;
	second = p->left_fork;
	if (p->id % 2 == 0)
	{
		first = p->left_fork;
		second = p->right_fork;
	}
	pthread_mutex_lock(&p->sim->forks[first].lock);
	if (!ft_is_running(p->sim))
	{
		pthread_mutex_unlock(&p->sim->forks[first].lock);
		return ;
	}
	p->sim->forks[first].state = 1;
	if (p->id % 2 == 0)
		p->has_left_fork = 1;
	else
		p->has_right_fork = 1;
	ft_safe_print(p, ACTION_TAKE_FORK);
	ft_take_second_fork(p, first, second);
}

void	ft_release_fork(t_philo *p)
{
	if (p->has_left_fork)
	{
		p->sim->forks[p->left_fork].state = 0;
		pthread_mutex_unlock(&p->sim->forks[p->left_fork].lock);
		p->has_left_fork = 0;
	}
	if (p->has_right_fork)
	{
		p->sim->forks[p->right_fork].state = 0;
		pthread_mutex_unlock(&p->sim->forks[p->right_fork].lock);
		p->has_right_fork = 0;
	}
}

void	ft_eat(t_philo *p)
{
	pthread_mutex_lock(&p->last_meal_lock);
	p->last_meal_ms = ft_get_time_ms();
	pthread_mutex_unlock(&p->last_meal_lock);
	ft_safe_print(p, ACTION_EATING);
	if (ft_is_running(p->sim))
	{
		pthread_mutex_lock(&p->meals_lock);
		p->meals++;
		pthread_mutex_unlock(&p->meals_lock);
	}
	ft_sleep(p->sim, p->sim->settings->eat);
}

void	ft_sleep(t_sim *sim, long ms)
{
	long	start;

	start = ft_get_time_ms();
	while (ft_is_running(sim) && ft_get_time_ms() - start < ms)
		usleep(100);
}
