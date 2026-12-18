/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 12:39:31 by mofouzi           #+#    #+#             */
/*   Updated: 2025/07/10 16:02:47 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	init_data(int argc, char **argv, t_data *data)
{
	int	error_flag;

	error_flag = 0;
	data->num_of_philos = ft_atoi(argv[1], &error_flag);
	if (check_error_flag(error_flag, "invalide number of philosophers"))
		return (1);
	data->time_to_die = ft_atoi(argv[2], &error_flag);
	if (check_error_flag(error_flag, "invalide time to die"))
		return (1);
	data->time_to_eat = ft_atoi(argv[3], &error_flag);
	if (check_error_flag(error_flag, "invalide time to eat"))
		return (1);
	data->time_to_sleep = ft_atoi(argv[4], &error_flag);
	if (check_error_flag(error_flag, "invalide time to sleep"))
		return (1);
	if (argc == 6)
		data->total_meals = ft_atoi(argv[5], &error_flag);
	else
		data->total_meals = -1;
	if (check_error_flag(error_flag, "invalide number of meals"))
		return (1);
	data->dead_flag = 0;
	data->start_time = get_current_time();
	data->done = 0;
	return (0);
}

int	allocate_forks(t_data *data)
{
	data->forks = malloc(sizeof(pthread_mutex_t) * data->num_of_philos);
	if (!data->forks)
	{
		printf("Failed to allocate memory for forks\n");
		return (1);
	}
	return (0);
}

int	allocate_philos(t_data *data)
{
	int	i;

	data->philos = malloc(sizeof(t_philo *) * (data->num_of_philos + 1));
	if (!data->philos)
	{
		printf("Failed to allocate memory for philosophers\n");
		return (1);
	}
	i = 0;
	while (i < data->num_of_philos)
	{
		data->philos[i] = malloc(sizeof(t_philo));
		if (!data->philos[i])
		{
			ft_free(data->philos, i);
			printf("Failed to allocate memory for philosopher %d\n", i);
			return (1);
		}
		i++;
	}
	return (0);
}

int	init_philos(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->num_of_philos)
	{
		data->philos[i]->id = i + 1;
		data->philos[i]->start_time = data->start_time;
		data->philos[i]->time_to_die = data->time_to_die;
		data->philos[i]->time_to_eat = data->time_to_eat;
		data->philos[i]->time_to_sleep = data->time_to_sleep;
		data->philos[i]->total_meals = data->total_meals;
		data->philos[i]->last_meal_time = data->start_time;
		data->philos[i]->done_lock = &data->done_lock;
		data->philos[i]->done = &data->done;
		data->philos[i]->meals_eaten_lock = &data->meals_eaten_lock;
		data->philos[i]->dead_flag = &data->dead_flag;
		data->philos[i]->dead_flag_lock = &data->dead_flag_lock;
		data->philos[i]->last_meal_time_lock = &data->last_meal_time_lock;
		data->philos[i]->left_fork = &data->forks[i];
		data->philos[i]->right_fork = &data->forks[(i + 1)
			% data->num_of_philos];
		data->philos[i]->print_lock = &data->print_lock;
		i++;
	}
	return (create_threads(data));
}
