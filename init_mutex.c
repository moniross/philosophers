/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mutex.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/10 16:02:34 by mofouzi           #+#    #+#             */
/*   Updated: 2025/07/14 15:59:15 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_flags(t_data *data)
{
	int	i;

	i = 0;
	data->print_flag = 0;
	data->dead = 0;
	data->last_meal_flag = 0;
	data->meals_flag = 0;
	data->done_flag = 0;
	data->forks_flag = malloc(sizeof(int *) * data->num_of_philos);
	if (!data->forks_flag)
	{
		printf("Failed to allocate memory for forks\n");
		return (1);
	}
	while (i < data->num_of_philos)
	{
		data->forks_flag[i] = 0;
		i++;
	}
	return (0);
}

int	init_mutex_forks(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_of_philos)
	{
		if (pthread_mutex_init(&data->forks[i], NULL))
			return (1);
		data->forks_flag[i] = 1;
		i++;
	}
	return (0);
}

int	init_mutex(t_data *data)
{
	if (init_flags(data))
		return (1);
	if (pthread_mutex_init(&data->print_lock, NULL))
		return (1);
	data->print_flag = 1;
	if (pthread_mutex_init(&data->dead_flag_lock, NULL))
		return (1);
	data->dead = 1;
	if (pthread_mutex_init(&data->last_meal_time_lock, NULL))
		return (1);
	data->last_meal_flag = 1;
	if (pthread_mutex_init(&data->meals_eaten_lock, NULL))
		return (1);
	data->meals_flag = 1;
	if (pthread_mutex_init(&data->done_lock, NULL))
		return (1);
	data->done_flag = 1;
	if (init_mutex_forks(data))
		return (1);
	return (0);
}
