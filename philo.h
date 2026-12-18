/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 11:39:22 by mofouzi           #+#    #+#             */
/*   Updated: 2025/07/14 10:38:24 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <pthread.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_philo
{
	int					id;
	pthread_t			thread;
	size_t				time_to_die;
	size_t				time_to_eat;
	size_t				time_to_sleep;
	size_t				total_meals;
	size_t				meals_eaten;
	size_t				last_meal_time;
	size_t				start_time;
	int					*dead_flag;
	pthread_mutex_t		*left_fork;
	pthread_mutex_t		*right_fork;
	pthread_mutex_t		*print_lock;
	pthread_mutex_t		*dead_flag_lock;
	pthread_mutex_t		*last_meal_time_lock;
	pthread_mutex_t		*meals_eaten_lock;
	int					*done;
	pthread_mutex_t		*done_lock;
}	t_philo;

typedef struct s_data
{
	int					num_of_philos;
	size_t				time_to_die;
	size_t				time_to_eat;
	size_t				time_to_sleep;
	size_t				total_meals;
	size_t				start_time;
	int					dead_flag;
	pthread_t			monitor_thread;
	pthread_mutex_t		*forks;
	pthread_mutex_t		print_lock;
	pthread_mutex_t		dead_flag_lock;
	pthread_mutex_t		last_meal_time_lock;
	pthread_mutex_t		meals_eaten_lock;
	int					done;
	pthread_mutex_t		done_lock;
	t_philo				**philos;
	int					print_flag;
	int					dead;
	int					last_meal_flag;
	int					meals_flag;
	int					done_flag;
	int					*forks_flag;
}	t_data;

size_t		ft_atoi(const char *str, int *flag_error);
void		ft_free(t_philo **arr, int nb);
void		ft_cleanup(t_data *data);
size_t		get_current_time(void);
int			ft_sleep(size_t time_to_sleep, t_philo *philo);
int			ft_philo(int argc, char **argv);
void		*philo_routine(void *ph);
void		*monitor_routine(void *data);
int			check_error_flag(int error_flag, char *str);
int			create_threads(t_data *data);
int			init_data(int argc, char **argv, t_data *data);
int			allocate_philos(t_data	*data);
int			init_mutex(t_data *data);
int			init_philos(t_data *data);
int			allocate_forks(t_data *data);
int			eat(t_philo *philo);
int			check_stop(t_philo *philo);
int			take_forks(t_philo *philo);
void		put_down_forks(t_philo *philo);

#endif
