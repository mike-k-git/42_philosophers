/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 19:34:36 by mkugan            #+#    #+#             */
/*   Updated: 2025/08/07 19:44:40 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <limits.h>

static int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

int	ft_validate_int(const char *s)
{
	int	i;

	i = 0;
	if (!s || !s[0] || s[0] == '-')
		return (0);
	if (s[0] == '+')
		i++;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (!ft_isdigit(s[i]))
			return (0);
		i++;
	}
	return (1);
}

int	ft_atoi(const char *nptr)
{
	long	integer;

	integer = 0;
	if (*nptr == '+')
		nptr++;
	while (*nptr)
	{
		integer = integer * 10 + (*nptr - '0');
		if (integer > (long)INT_MAX)
			return (INT_MAX);
		nptr++;
	}
	return (integer);
}
