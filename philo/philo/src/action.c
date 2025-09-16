/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: radahman <radahman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 18:22:41 by radahman          #+#    #+#             */
/*   Updated: 2025/08/06 18:22:42 by radahman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	take_forks(t_philo *ph)
{
	if (ph->id % 2 == 0)
	{
		pthread_mutex_lock(ph->right_fork);
		print_state(ph, "has taken a fork");
		pthread_mutex_lock(ph->left_fork);
		print_state(ph, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(ph->left_fork);
		print_state(ph, "has taken a fork");
		pthread_mutex_lock(ph->right_fork);
		print_state(ph, "has taken a fork");
	}
}

void	put_forks(t_philo *ph)
{
	pthread_mutex_unlock(ph->left_fork);
	pthread_mutex_unlock(ph->right_fork);
}

void	eating(t_philo *ph)
{
	t_data	*data;

	data = ph->data;
	pthread_mutex_lock(&data->stop_lock);
	ph->last_meal = get_time();
	pthread_mutex_unlock(&data->stop_lock);
	print_state(ph, "is eating");
	sleep_ms(data->time_to_eat);
	pthread_mutex_lock(&data->stop_lock);
	ph->meals_eaten++;
	pthread_mutex_unlock(&data->stop_lock);
}

void	sleeping(t_philo *ph)
{
	t_data	*data;

	data = ph->data;
	print_state(ph, "is sleeping");
	sleep_ms(data->time_to_sleep);
}

void	thinking(t_philo *ph)
{
	print_state(ph, "is thinking");
	usleep(100);
}
