/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: radahman <radahman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 18:22:56 by radahman          #+#    #+#             */
/*   Updated: 2025/08/18 13:45:45 by radahman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	launch_threads(pthread_t *threads, t_data *data)
{
	int	i;

	i = 0;
	while (i < data->n_philo)
	{
		if (pthread_create(&threads[i], NULL, routine, &data->philos[i]) != 0)
		{
			cleanup(data);
			exit_error("Thread creation failed");
			return ;
		}
		i++;
	}
}

static void	wait_and_cleanup(pthread_t *threads, t_data *data)
{
	int	i;

	i = 0;
	while (i < data->n_philo)
		pthread_join(threads[i++], NULL);
	free(threads);
	cleanup(data);
}

int	main(int argc, char **argv)
{
	t_data		data;
	pthread_t	*threads;

	if (argc != 5 && argc != 6)
		return (exit_error("Wrong number of element"));
	if (!init_data(&data, argc, argv))
		return (1);
	if (data.n_philo > 200)
		return (exit_error("Number of philo can't be more than 200"));
	if (!init_philos(&data))
		return (cleanup(&data), 1);
	threads = malloc(sizeof(pthread_t) * data.n_philo);
	if (!threads)
		return (cleanup(&data), exit_error("Malloc failed"));
	launch_threads(threads, &data);
	monitor(&data);
	wait_and_cleanup(threads, &data);
	return (0);
}
