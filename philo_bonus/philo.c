/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 19:41:33 by mkugan            #+#    #+#             */
/*   Updated: 2025/09/22 17:00:36 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*ft_check_last_meal(t_philo *p)
{
	time_t	last;
	time_t	now;

	sem_post(p->lock);
	now = ft_get_time_ms();
	sem_wait(p->lock);
	last = p->last_meal_ms;
	sem_post(p->lock);
	if (now - last >= p->sim->settings->die)
	{
		sem_wait(p->lock);
		p->dead = 1;
		sem_post(p->lock);
		sem_wait(p->sim->printer);
		printf("%ld %d %s", ft_get_time_ms() - p->sim->start,
			p->id, ACTION_DIE);
		return ((void *)PHILO_DIED);
	}
	return (NULL);
}

void	*ft_local_monitor(void *arg)
{
	t_philo	*p;

	p = (t_philo *)arg;
	while (ft_get_time_ms() < p->sim->start)
		usleep(50);
	while (1)
	{
		sem_wait(p->lock);
		if (p->sim->settings->meals != 0 && p->meals == p->sim->settings->meals)
		{
			sem_post(p->lock);
			return (NULL);
		}
		if (ft_check_last_meal(p) == (void *)PHILO_DIED)
			return ((void *)PHILO_DIED);
		usleep(100);
	}
}

int	ft_dead_check(t_philo *p)
{
	int	dead;

	sem_wait(p->lock);
	dead = p->dead;
	sem_post(p->lock);
	return (dead);
}

void	ft_routine_one(void *p_ptr)
{
	t_philo	*p;

	p = (t_philo *)p_ptr;
	while (ft_get_time_ms() < p->sim->start)
		usleep(100);
	ft_take_fork(p);
	ft_sleep(p->sim, p->sim->settings->die);
	sem_wait(p->sim->printer);
	printf("%ld %d %s", ft_get_time_ms() - p->sim->start,
		p->id, ACTION_DIE);
	ft_free(p->sim, p->sim->settings->n);
	exit(PHILO_DIED);
}

void	ft_routine(void *p_ptr)
{
	t_philo	*p;
	void	*ret;

	p = (t_philo *)p_ptr;
	pthread_create(&p->local_monitor, NULL, ft_local_monitor, p);
	while (ft_get_time_ms() < p->sim->start)
		usleep(100);
	if (p->id % 2 == 0)
		usleep(100 * p->sim->settings->n);
	while (1)
	{
		if (ft_take_forks(p))
			break ;
		if (ft_eat(p))
			break ;
		if (ft_release_forks(p))
			break ;
		if (p->sim->settings->n % 2 != 0)
			ft_sleep(p->sim, p->sim->settings->think);
	}
	pthread_join(p->local_monitor, &ret);
	ft_free(p->sim, p->sim->settings->n);
	if (ret == (void *)PHILO_DIED)
		exit(PHILO_DIED);
	exit(PHILO_DONE);
}
