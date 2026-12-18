/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_routine.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 15:43:14 by mofouzi           #+#    #+#             */
/*   Updated: 2025/07/14 13:06:40 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	is_died(t_data *data, int i)
{
	size_t	current_time;

	pthread_mutex_lock(&data->dead_flag_lock);
	current_time = get_current_time();
	if (data->dead_flag == 0)
	{
		data->dead_flag = 1;
		pthread_mutex_unlock(&data->dead_flag_lock);
		pthread_mutex_lock(&data->print_lock);
		printf("%ld %d died\n", current_time - data->start_time, i + 1);
		pthread_mutex_unlock(&data->print_lock);
	}
	else
		pthread_mutex_unlock(&data->dead_flag_lock);
}

int	check_philo_die(t_data *data)
{
	int		i;
	size_t	current_time;
	size_t	last_meal;

	i = 0;
	while (i < data->num_of_philos)
	{
		pthread_mutex_lock(&data->last_meal_time_lock);
		last_meal = data->philos[i]->last_meal_time;
		pthread_mutex_unlock(&data->last_meal_time_lock);
		current_time = get_current_time();
		if ((current_time - last_meal) >= data->time_to_die)
		{
			is_died(data, i);
			return (1);
		}
		i++;
	}
	return (0);
}

int	check_is_all_eat(t_data *data)
{
	pthread_mutex_lock(&data->done_lock);
	if (data->done == data->num_of_philos)
	{
		pthread_mutex_unlock(&data->done_lock);
		return (1);
	}
	pthread_mutex_unlock(&data->done_lock);
	return (0);
}

void	*monitor_routine(void *data)
{
	t_data	*global_data;

	global_data = (t_data *)data;
	while (1)
	{
		if (check_philo_die(global_data))
			return (NULL);
		if (check_is_all_eat(global_data))
			return (NULL);
		usleep(50);
	}
	return (NULL);
}
