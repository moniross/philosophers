/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_time.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/06 11:30:48 by mofouzi           #+#    #+#             */
/*   Updated: 2025/07/12 14:21:17 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

size_t	get_current_time(void)
{
	struct timeval	t_sec_usec;

	gettimeofday(&t_sec_usec, NULL);
	return (t_sec_usec.tv_sec * 1000 + t_sec_usec.tv_usec / 1000);
}

int	not_dead(t_philo *philo)
{
	pthread_mutex_lock(philo->dead_flag_lock);
	if (*philo->dead_flag == 1)
	{
		pthread_mutex_unlock(philo->dead_flag_lock);
		return (0);
	}
	pthread_mutex_unlock(philo->dead_flag_lock);
	return (1);
}

int	ft_sleep(size_t time_to_sleep, t_philo *philo)
{
	size_t	start_time;

	start_time = get_current_time();
	while (not_dead(philo))
	{
		if (get_current_time() - start_time >= time_to_sleep)
			break ;
		usleep(50);
	}
	return (0);
}
