/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_cleanup.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 14:25:50 by mofouzi           #+#    #+#             */
/*   Updated: 2025/07/14 16:07:29 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_free(t_philo **arr, int nb)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (i < nb)
	{
		free(arr[i]);
		i++;
	}
	free(arr);
	arr = NULL;
}

void	ft_destroy(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_of_philos)
	{
		if (data->forks_flag[i])
			pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	free(data->forks);
	if (data->print_flag)
		pthread_mutex_destroy(&data->print_lock);
	if (data->dead)
		pthread_mutex_destroy(&data->dead_flag_lock);
	if (data->last_meal_flag)
		pthread_mutex_destroy(&data->last_meal_time_lock);
	if (data->meals_flag)
		pthread_mutex_destroy(&data->meals_eaten_lock);
	if (data->done_flag)
		pthread_mutex_destroy(&data->done_lock);
}

void	ft_cleanup(t_data *data)
{
	ft_destroy(data);
	free(data->forks_flag);
	ft_free(data->philos, data->num_of_philos);
	free(data);
}

int	check_error_flag(int error_flag, char *str)
{
	if (error_flag == 1)
	{
		printf("%s\n", str);
		return (1);
	}
	return (0);
}
