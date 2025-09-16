/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: radahman <radahman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 18:22:35 by radahman          #+#    #+#             */
/*   Updated: 2025/08/18 16:33:57 by radahman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	check_death(t_data *data)
{
	int	i;
	long	last_meal;

	i = 0;
	while (i < data->n_philo)
	{
		pthread_mutex_lock(&data->stop_lock);
		last_meal = data->philos[i].last_meal;
		pthread_mutex_unlock(&data->stop_lock);
		if (get_time() - last_meal > data->time_to_die)
		{
			pthread_mutex_lock(&data->print_lock);
			printf("%ld %d died\n", get_time() - data->start_time, data->philos[i].id);
			pthread_mutex_unlock(&data->print_lock);
			pthread_mutex_lock(&data->stop_lock);
			data->stop = 1;
			pthread_mutex_unlock(&data->stop_lock);
			return (1);
		}
		i++;
	}
	return (0);
}

static int	check_quota(t_data *data)
{
	int	done;
	int	i;
	int	meals;

	done = 0;
	i = 0;
	if (data->must_eat <= 0)
		return (0);
	while (i < data->n_philo)
	{
		pthread_mutex_lock(&data->stop_lock);
		meals = data->philos[i].meals_eaten;
		pthread_mutex_unlock(&data->stop_lock);
		if (meals >= data->must_eat)
			done++;
		i++;
	}
	return (done == data->n_philo);
}

void	monitor(t_data *data)
{
	while (1)
	{
		usleep(1000);
		if (check_death(data) || check_quota(data))
			break ;
	}
}
