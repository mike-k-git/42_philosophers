/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 13:29:05 by mkugan            #+#    #+#             */
/*   Updated: 2025/09/22 15:51:02 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_safe_print(t_philo *p, const char *m)
{
	int	dead;

	sem_wait(p->lock);
	dead = p->dead;
	sem_post(p->lock);
	if (dead)
		return (1);
	sem_wait(p->sim->printer);
	printf("%ld %d %s", ft_get_time_ms() - p->sim->start, p->id, m);
	sem_post(p->sim->printer);
	return (0);
}
