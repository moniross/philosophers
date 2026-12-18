/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eat.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 15:39:46 by mofouzi           #+#    #+#             */
/*   Updated: 2025/07/14 11:54:38 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	is_eating(t_philo *philo)
{
	pthread_mutex_lock(philo->print_lock);
	printf("%ld %d is eating\n",
		get_current_time() - philo->start_time, philo->id);
	pthread_mutex_unlock(philo->print_lock);
}

void	update_last_meal_time(t_philo *philo)
{
	pthread_mutex_lock(philo->last_meal_time_lock);
	philo->last_meal_time = get_current_time();
	pthread_mutex_unlock(philo->last_meal_time_lock);
}

int	eat(t_philo *philo)
{
	if (take_forks(philo))
		return (0);
	update_last_meal_time(philo);
	if (check_stop(philo))
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
		return (1);
	}
	is_eating(philo);
	ft_sleep(philo->time_to_eat, philo);
	if (check_stop(philo))
	{
		pthread_mutex_unlock(philo->left_fork);
		pthread_mutex_unlock(philo->right_fork);
		return (1);
	}
	pthread_mutex_lock(philo->meals_eaten_lock);
	philo->meals_eaten++;
	pthread_mutex_unlock(philo->meals_eaten_lock);
	put_down_forks(philo);
	if (check_stop(philo))
		return (1);
	return (0);
}
