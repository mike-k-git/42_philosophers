/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mkugan <mkugan@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 18:59:03 by mkugan            #+#    #+#             */
/*   Updated: 2025/09/22 16:58:43 by mkugan           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <sys/time.h>
# include <sys/wait.h>
# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <semaphore.h>
# include <fcntl.h>
# include <signal.h>
# include <string.h>

# define ACTION_TAKE_FORK		"has taken a fork\n"
# define ACTION_EATING			"is eating\n"
# define ACTION_SLEEPING		"is sleeping\n"
# define ACTION_THINKING		"is thinking\n"
# define ACTION_DIE				"died\n"

# define SEM_FORKS				"/forks"
# define SEM_PRINTER			"/printer"

# define PHILO_DIED				1
# define PHILO_DONE				0

typedef struct s_philo	t_philo;
typedef struct s_sim	t_sim;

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
	t_settings	*settings;
	time_t		start;
	int			running;
	sem_t		*printer;
	sem_t		*forks;
	t_philo		*philos;
}	t_sim;

typedef struct s_philo
{
	t_sim		*sim;
	int			id;
	int			meals;
	long		last_meal_ms;
	pthread_t	local_monitor;
	sem_t		*lock;
	pid_t		pid;
	int			dead;
}	t_philo;

// input processing
int		ft_validate_int(const char *s);
int		ft_atoi(const char *nptr);
char	*ft_itoa(long n);

int		ft_setup(t_sim *sim, int argc, char *argv[]);

// mem.c
int		ft_allocate(t_sim *sim);
void	ft_free(t_sim *sim, int n);

// init.c
int		ft_init_philos(t_sim *sim);
int		ft_fork(t_sim *sim);

// time.c
time_t	ft_get_time_ms(void);

// print.c
int		ft_safe_print(t_philo *p, const char *m);

// philo.c
void	ft_routine(void *p_ptr);
void	ft_routine_one(void *p_ptr);
void	*ft_local_monitor(void *arg);

// actions.c
int		ft_take_forks(t_philo *p);
int		ft_release_forks(t_philo *p);
int		ft_eat(t_philo *p);
void	ft_sleep(t_sim *sim, long ms);
int		ft_take_fork(t_philo *p);

// main.c
void	*ft_monitor(void *arg);

// ft_strings.c
char	*ft_strjoin(char const *s1, char const *s2);

#endif
