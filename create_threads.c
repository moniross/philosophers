/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_threads.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/09 15:25:33 by mofouzi           #+#    #+#             */
/*   Updated: 2025/07/14 15:58:42 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	cleanup_threads(t_data *data, int created_threads)
{
	int	i;
	int	res;

	pthread_mutex_lock(&data->dead_flag_lock);
	data->dead_flag = 1;
	pthread_mutex_unlock(&data->dead_flag_lock);
	i = 0;
	while (i < created_threads)
	{
		res = pthread_join(data->philos[i]->thread, NULL);
		if (res != 0)
		{
			printf("pthread_join failed\n");
			pthread_detach(data->philos[i]->thread);
		}
		i++;
	}
}

void	detach_remaining_threads(t_data *data, int i)
{
	while (i < data->num_of_philos)
	{
		pthread_detach(data->philos[i]->thread);
		i++;
	}
}

int	join_threads(t_data *data)
{
	int	i;
	int	res;

	i = 0;
	while (i < data->num_of_philos)
	{
		res = pthread_join(data->philos[i]->thread, NULL);
		if (res != 0)
		{
			detach_remaining_threads(data, i);
			pthread_detach(data->monitor_thread);
			return (printf("pthread_join failed\n"), 1);
		}
		i++;
	}
	res = pthread_join(data->monitor_thread, NULL);
	if (res != 0)
	{
		pthread_detach(data->monitor_thread);
		return (printf("pthread_join failed\n"), 1);
	}
	return (0);
}

int	create_threads(t_data *data)
{
	int	i;
	int	created_threads;
	int	res;

	created_threads = 0;
	if (pthread_create(&data->monitor_thread, NULL, monitor_routine, data))
		return (printf("pthread_create failed\n"), 1);
	i = 0;
	while (i < data->num_of_philos)
	{
		res = pthread_create(&data->philos[i]->thread, NULL, philo_routine,
				data->philos[i]);
		if (res != 0)
		{
			cleanup_threads(data, created_threads);
			pthread_join(data->monitor_thread, NULL);
			return (printf("pthread_create failed\n"), 1);
		}
		created_threads++;
		i++;
	}
	return (join_threads(data));
}
