/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 11:39:31 by mofouzi           #+#    #+#             */
/*   Updated: 2025/07/11 16:08:01 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_custom_sleep(size_t time_to_die)
{
	size_t	start_time;

	start_time = get_current_time();
	while (1)
	{
		if (get_current_time() - start_time >= time_to_die)
			break ;
		usleep(50);
	}
}

void	handle_one_philo(t_data *data)
{
	printf("0 1 has taken a fork\n");
	ft_custom_sleep(data->time_to_die);
	printf("%ld 1 died\n", get_current_time() - data->start_time);
}

int	ft_philo(int argc, char **argv)
{
	t_data	*data;

	data = malloc(sizeof(t_data));
	if (!data)
		return (printf("Failed to allocate memory\n"), 1);
	if (init_data(argc, argv, data))
		return (free(data), 1);
	if (data->num_of_philos == 1)
	{
		handle_one_philo(data);
		return (free(data), 0);
	}
	if (allocate_forks(data))
		return (free(data), 1);
	if (allocate_philos(data))
		return (free(data->forks), free(data), 1);
	if (init_mutex(data))
		return (ft_cleanup(data), 1);
	if (init_philos(data))
		return (ft_cleanup(data), 1);
	ft_cleanup(data);
	return (0);
}

int	main(int argc, char **argv)
{
	if (argc != 5 && argc != 6)
	{
		printf("Error: invalid number of arguments\n");
		return (1);
	}
	if (ft_philo(argc, argv))
		return (1);
	return (0);
}
