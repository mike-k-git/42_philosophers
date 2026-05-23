/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 11:57:57 by mkugan            #+#    #+#             */
/*   Updated: 2025/09/22 17:00:51 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_kill_all(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->settings->n)
	{
		kill(sim->philos[i].pid, SIGKILL);
		i++;
	}
}

void	ft_wait(t_sim *sim)
{
	int	status;
	int	i;

	i = 0;
	while (i < sim->settings->n)
	{
		waitpid(-1, &status, 0);
		if (WIFEXITED(status) && WEXITSTATUS(status) == PHILO_DIED)
		{
			ft_kill_all(sim);
			while (waitpid(-1, NULL, 0) > 0)
				continue ;
			break ;
		}
		i++;
	}
}

int	main(int argc, char *argv[])
{
	t_sim			sim;
	t_settings		settings;

	settings = (t_settings){0, 0, 0, 0, 0, 0};
	sim = (t_sim){&settings, 0, 1, NULL, NULL, NULL};
	if (ft_setup(&sim, argc, argv))
		return (1);
	if (ft_allocate(&sim))
		return (1);
	if (sim.settings->n > 1)
		ft_wait(&sim);
	else
		waitpid(-1, NULL, 0);
	ft_free(&sim, sim.settings->n);
	return (0);
}
