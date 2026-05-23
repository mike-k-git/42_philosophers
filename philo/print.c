/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 13:29:05 by mkugan            #+#    #+#             */
/*   Updated: 2025/08/14 16:40:12 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_safe_print(t_philo *p, const char *m)
{
	pthread_mutex_lock(&p->sim->printer);
	if (!ft_is_running(p->sim))
	{
		pthread_mutex_unlock(&p->sim->printer);
		return ;
	}
	printf("%ld %d %s", ft_get_time_ms() - p->sim->start, p->id, m);
	pthread_mutex_unlock(&p->sim->printer);
}
