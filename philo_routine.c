/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_routine.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 15:42:56 by mofouzi           #+#    #+#             */
/*   Updated: 2025/07/14 12:16:30 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	check_stop(t_philo *philo)
{
	pthread_mutex_lock(philo->dead_flag_lock);
	if (*philo->dead_flag == 1)
	{
		pthread_mutex_unlock(philo->dead_flag_lock);
		return (1);
	}
	pthread_mutex_unlock(philo->dead_flag_lock);
	pthread_mutex_lock(philo->meals_eaten_lock);
	if (philo->total_meals > 0 && philo->meals_eaten >= philo->total_meals)
	{
		pthread_mutex_unlock(philo->meals_eaten_lock);
		pthread_mutex_lock(philo->done_lock);
		(*philo->done)++;
		pthread_mutex_unlock(philo->done_lock);
		return (1);
	}
	pthread_mutex_unlock(philo->meals_eaten_lock);
	return (0);
}

int	dream(t_philo *philo)
{
	pthread_mutex_lock(philo->print_lock);
	if (check_stop(philo))
	{
		pthread_mutex_unlock(philo->print_lock);
		return (1);
	}
	printf("%ld %d is sleeping\n", get_current_time()
		- philo->start_time, philo->id);
	pthread_mutex_unlock(philo->print_lock);
	ft_sleep(philo->time_to_sleep, philo);
	if (check_stop(philo))
		return (1);
	return (0);
}

int	think(t_philo *philo)
{
	if (check_stop(philo))
		return (1);
	pthread_mutex_lock(philo->print_lock);
	if (check_stop(philo))
	{
		pthread_mutex_unlock(philo->print_lock);
		return (1);
	}
	printf("%ld %d is thinking\n", get_current_time()
		- philo->start_time, philo->id);
	pthread_mutex_unlock(philo->print_lock);
	usleep(200);
	return (0);
}

void	*philo_routine(void *ph)
{
	t_philo	*philo;

	philo = (t_philo *)ph;
	pthread_mutex_lock(philo->last_meal_time_lock);
	philo->last_meal_time = get_current_time();
	pthread_mutex_unlock(philo->last_meal_time_lock);
	if (philo->id % 2 == 0)
		usleep(500);
	philo->meals_eaten = 0;
	while (1)
	{
		if (check_stop(philo))
			break ;
		if (eat(philo))
			break ;
		if (dream(philo))
			break ;
		if (think(philo))
			break ;
	}
	return (NULL);
}
