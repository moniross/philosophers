/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/04 14:09:22 by mofouzi           #+#    #+#             */
/*   Updated: 2025/07/14 14:32:49 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	ft_helper(const char *str, int *i, int *sign)
{
	while (str[*i] == 32 || (str[*i] >= 9 && str[*i] <= 13))
		(*i)++;
	if (str[*i] == '-' || str[*i] == '+')
	{
		if (str[*i] == '-')
			*sign = -1;
		(*i)++;
	}
}

int	ft_isdigit(const char *str, int i)
{
	while (str[i] != '\0')
	{
		if (str[i] >= '0' && str[i] <= '9')
		{
			return (1);
		}
		i++;
	}
	return (0);
}

int	ft_isdigit_spaces(const char *str, int i)
{
	while (str[i] != '\0')
	{
		if ((str[i] < '0' || str[i] > '9')
			&& str[i] != 32
			&& str[i] != 9
			&& str[i] != 10
			&& str[i] != 11
			&& str[i] != 13
			&& str[i] != 13)
		{
			return (1);
		}
		i++;
	}
	return (0);
}

size_t	ft_atoi(const char *str, int *flag_error)
{
	size_t	res;
	int		i;
	int		sign;
	size_t	check_max;

	sign = 1;
	i = 0;
	res = 0;
	ft_helper(str, &i, &sign);
	if (ft_isdigit_spaces(str, i))
		return (*flag_error = 1, 1);
	if (sign == -1)
		return (*flag_error = 1, 1);
	check_max = 0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = (res * 10) + str[i] - '0';
		if (res < check_max)
			return (*flag_error = 1, 1);
		check_max = res;
		i++;
	}
	if (res == 0 || ft_isdigit(str, i))
		*flag_error = 1;
	return (res);
}
