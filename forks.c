/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   forks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 10:35:56 by mofouzi           #+#    #+#             */
/*   Updated: 2025/07/14 12:16:11 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	take_left_fork(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	if (check_stop(philo))
	{
		pthread_mutex_unlock(philo->left_fork);
		return (1);
	}
	pthread_mutex_lock(philo->print_lock);
	if (check_stop(philo))
	{
		pthread_mutex_unlock(philo->print_lock);
		pthread_mutex_unlock(philo->left_fork);
		return (1);
	}
	printf("%ld %d has taken a fork\n",
		get_current_time() - philo->start_time, philo->id);
	pthread_mutex_unlock(philo->print_lock);
	return (0);
}

int	take_right_fork(t_philo *philo)
{
	pthread_mutex_lock(philo->right_fork);
	if (check_stop(philo))
	{
		pthread_mutex_unlock(philo->right_fork);
		return (1);
	}
	pthread_mutex_lock(philo->print_lock);
	if (check_stop(philo))
	{
		pthread_mutex_unlock(philo->print_lock);
		pthread_mutex_unlock(philo->right_fork);
		return (1);
	}
	printf("%ld %d has taken a fork\n",
		get_current_time() - philo->start_time, philo->id);
	pthread_mutex_unlock(philo->print_lock);
	return (0);
}

int	take_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		if (take_left_fork(philo))
			return (1);
		if (take_right_fork(philo))
		{
			pthread_mutex_unlock(philo->left_fork);
			return (1);
		}
	}
	else
	{
		if (take_right_fork(philo))
			return (1);
		if (take_left_fork(philo))
		{
			pthread_mutex_unlock(philo->right_fork);
			return (1);
		}
	}
	return (0);
}

void	put_down_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_unlock(philo->left_fork);
		usleep(100);
		pthread_mutex_unlock(philo->right_fork);
	}
	else
	{
		pthread_mutex_unlock(philo->right_fork);
		usleep(100);
		pthread_mutex_unlock(philo->left_fork);
	}
}
