/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_philos.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 15:00:00 by mofouzi           #+#    #+#             */
/*   Updated: 2025/07/14 11:21:09 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_philos(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_of_philos)
	{
		data->philos[i]->id = i + 1;
		data->philos[i]->time_to_die = data->time_to_die;
		data->philos[i]->time_to_eat = data->time_to_eat;
		data->philos[i]->time_to_sleep = data->time_to_sleep;
		data->philos[i]->total_meals = data->total_meals;
		data->philos[i]->start_time = data->start_time;
		data->philos[i]->last_meal_time = data->start_time;
		data->philos[i]->done = &data->done;
		data->philos[i]->meals_eaten_lock = &data->meals_eaten_lock;
		data->philos[i]->dead_flag = &data->dead_flag;
		data->philos[i]->dead_flag_lock = &data->dead_flag_lock;
		data->philos[i]->last_meal_time_lock = &data->last_meal_time_lock;
		data->philos[i]->left_fork = &data->forks[i];
		data->philos[i]->right_fork = &data->forks[(i + 1)
			% data->num_of_philos];
		data->philos[i]->done_lock = &data->done_lock;
		data->philos[i]->print_lock = &data->print_lock;
		i++;
	}
	return (create_threads(data));
}
