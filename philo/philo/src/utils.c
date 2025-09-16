/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: radahman <radahman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 18:22:53 by radahman          #+#    #+#             */
/*   Updated: 2025/08/06 18:26:48 by radahman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	ft_putnbr_fd(long n, int fd)
{
	char	c;

	if (n >= 10)
		ft_putnbr_fd(n / 10, fd);
	c = '0' + (n % 10);
	if (write(fd, &c, 1) < 0)
		return (0);
	return (1);
}

static int	ft_putstr_fd(const char *str, int fd)
{
	size_t	len;

	len = 0;
	while (str[len])
		len++;
	if (write(fd, str, len) < 0)
		return (0);
	return (1);
}

long	get_time(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) != 0)
		return (-1);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	sleep_ms(long duration)
{
	long	start;
	long	now;
	long	rem;

	start = get_time();
	now = 0;
	if (start < 0)
		return ;
	while (1)
	{
		now = get_time();
		if (now < 0 || now - start >= duration)
			break ;
		rem = duration - (now - start);
		if (rem > 10)
			usleep(500);
		else
			usleep(100);
	}
}

void	print_state(t_philo *philo, const char *msg)
{
	long	timestamp;
	int		should_print;

	pthread_mutex_lock(&philo->data->stop_lock);
	should_print = !philo->data->stop;
	pthread_mutex_unlock(&philo->data->stop_lock);
	
	if (should_print)
	{
		pthread_mutex_lock(&philo->data->print_lock);
		timestamp = get_time() - philo->data->start_time;
		ft_putnbr_fd(timestamp, 1);
		write(1, " ", 1);
		ft_putnbr_fd(philo->id, 1);
		write(1, " ", 1);
		ft_putstr_fd(msg, 1);
		write(1, "\n", 1);
		pthread_mutex_unlock(&philo->data->print_lock);
	}
}
