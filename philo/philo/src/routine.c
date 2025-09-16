/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: radahman <radahman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 18:22:47 by radahman          #+#    #+#             */
/*   Updated: 2025/08/06 18:55:00 by radahman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	handle_single_philo(t_philo *ph)
{
	t_data	*data;

	data = ph->data;
	pthread_mutex_lock(ph->left_fork);
	print_state(ph, "has taken a fork");
	sleep_ms(data->time_to_die);
	print_state(ph, "died");
	pthread_mutex_lock(&data->stop_lock);
	data->stop = 1;
	pthread_mutex_unlock(&data->stop_lock);
}

static void	repeat_cycle(t_philo *ph)
{
	take_forks(ph);
	eating(ph);
	put_forks(ph);
	sleeping(ph);
	thinking(ph);
}

void	*routine(void *arg)
{
	t_philo		*ph;
	t_data		*data;
	int			stop;

	ph = (t_philo *)arg;
	data = ph->data;
	if (data->n_philo == 1)
	{
		handle_single_philo(ph);
		return (NULL);
	}
	if (ph->id % 2 == 0)
		usleep(1000);
	while (1)
	{
		pthread_mutex_lock(&data->stop_lock);
		stop = data->stop;
		if (data->must_eat > 0 && ph->meals_eaten >= data->must_eat)
		{
			pthread_mutex_unlock(&data->stop_lock);
			break;
		}
		pthread_mutex_unlock(&data->stop_lock);
		if (stop)
			break ;
		repeat_cycle(ph);
	}
	return (NULL);
}
