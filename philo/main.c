/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 11:57:57 by mkugan            #+#    #+#             */
/*   Updated: 2025/09/18 14:27:06 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_check_philo(t_sim *sim, int i)
{
	time_t	last;
	time_t	now;

	now = ft_get_time_ms();
	pthread_mutex_lock(&sim->philos[i].last_meal_lock);
	last = sim->philos[i].last_meal_ms;
	pthread_mutex_unlock(&sim->philos[i].last_meal_lock);
	if (now - last >= sim->settings->die)
	{
		pthread_mutex_lock(&sim->printer);
		if (ft_is_running(sim))
		{
			printf("%ld %d %s",
				ft_get_time_ms() - sim->start, i + 1, ACTION_DIE);
			ft_stop(sim);
		}
		pthread_mutex_unlock(&sim->printer);
		return (1);
	}
	return (0);
}

void	*ft_monitor(void *arg)
{
	t_sim	*sim;
	int		i;

	sim = (t_sim *)arg;
	while (ft_get_time_ms() < sim->start)
		usleep(50);
	while (ft_is_running(sim))
	{
		i = 0;
		while (i < sim->settings->n && ft_is_running(sim))
		{
			if (ft_check_philo(sim, i++) == 1)
				break ;
		}
		if (!ft_is_running(sim))
			break ;
		if (ft_all_done(sim))
		{
			ft_stop(sim);
			break ;
		}
		usleep(100);
	}
	return (NULL);
}

int	main(int argc, char *argv[])
{
	t_sim			sim;
	t_settings		settings;
	pthread_mutex_t	printer;
	pthread_mutex_t	state_lock;

	settings = (t_settings){0, 0, 0, 0, 0, 0};
	pthread_mutex_init(&state_lock, NULL);
	pthread_mutex_init(&printer, NULL);
	sim = (t_sim){&settings, 0, 1,
		state_lock, printer, NULL,
		NULL, NULL, 0};
	if (ft_setup(&sim, argc, argv))
		return (1);
	if (ft_allocate(&sim))
		return (1);
	ft_free(&sim);
	return (0);
}
