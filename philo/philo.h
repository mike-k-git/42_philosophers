/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 18:59:03 by mkugan            #+#    #+#             */
/*   Updated: 2025/09/18 13:48:28 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <sys/time.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>

# define ACTION_TAKE_FORK		"has taken a fork\n"
# define ACTION_EATING			"is eating\n"
# define ACTION_SLEEPING		"is sleeping\n"
# define ACTION_THINKING		"is thinking\n"
# define ACTION_DIE				"died\n"

typedef struct s_philo	t_philo;
typedef struct s_sim	t_sim;

typedef struct s_fork
{
	int				state;
	pthread_mutex_t	lock;
}	t_fork;

typedef struct s_settings
{
	int		n;
	time_t	die;
	time_t	eat;
	time_t	sleep;
	time_t	think;
	int		meals;
}	t_settings;

typedef struct s_sim
{
	t_settings		*settings;
	time_t			start;
	int				running;
	pthread_mutex_t	state_lock;
	pthread_mutex_t	printer;
	t_fork			*forks;
	pthread_t		*threads;
	t_philo			*philos;
	pthread_t		monitor;
}	t_sim;

// lock is used to acquire 'meals' and 'last_meal_ms' safe
typedef struct s_philo
{
	t_sim			*sim;
	int				id;
	int				meals;
	int				left_fork;
	int				has_left_fork;
	int				right_fork;
	int				has_right_fork;
	long			last_meal_ms;
	pthread_mutex_t	meals_lock;
	pthread_mutex_t	last_meal_lock;
}	t_philo;

// input processing
int		ft_validate_int(const char *s);
int		ft_atoi(const char *nptr);

int		ft_setup(t_sim *sim, int argc, char *argv[]);

// mem.c
int		ft_allocate(t_sim *sim);
void	ft_free(t_sim *sim);

// init.c
int		ft_init_forks(t_sim *sim);
int		ft_init_philos(t_sim *sim);
int		ft_init_threads(t_sim *sim);

// time.c
long	ft_get_time(t_sim *sim);
time_t	ft_get_time_ms(void);

// sim.c
int		ft_is_running(t_sim *sim);
int		ft_all_done(t_sim *sim);
void	ft_stop(t_sim *sim);

// print.c
void	ft_safe_print_error(t_sim *sim, const char *m);
void	ft_safe_print(t_philo *p, const char *m);

// philo.c
void	*ft_routine(void *p_ptr);

// actions.c
void	ft_take_forks(t_philo *p);
void	ft_release_fork(t_philo *p);
void	ft_eat(t_philo *p);
void	ft_sleep(t_sim *sim, long ms);

// main.c
void	*ft_monitor(void *arg);

#endif
