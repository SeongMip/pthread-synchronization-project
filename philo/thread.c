/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seongmip <seongmip@student.42gyeongsa      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 19:00:11 by seongmip          #+#    #+#             */
/*   Updated: 2025/01/28 19:00:12 by seongmip         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	*philo_routine(void *philo_void)
{
	t_philo	*p;

	p = (t_philo *)philo_void;
	if (p->num % 2 == 0)
	{
		while (p->info->eat_time >= get_time() - p->info->start_time)
			usleep(100);
	}
	while (p->info->end != 1)
	{
		if (philo_take_forks(philo_void))
			break ;
		if (philo_eat(philo_void))
			break ;
		if (p->info->end == 1)
			break ;
		if (philo_sleep(philo_void))
			break ;
		if (philo_think(philo_void))
			break ;
	}
	return ((void *)0);
}

int	thread_run(t_info *info)
{
	int		i;
	t_philo	*philo;

	i = 0;
	philo = info->philo;
	info->start_time = get_time();
	while (i < info->num_philo)
	{
		philo[i].eat_time = philo->info->start_time;
		if (pthread_create(&info->philo[i].tid, NULL,
				&philo_routine, &(philo[i])))
			return (1);
		i++;
	}
	check_finish(info, philo);
	i = 0;
	while (i < info->num_philo)
		pthread_join(philo[i++].tid, NULL);
	return (0);
}

static int	check_flag(t_info *info)
{
	pthread_mutex_lock(&info->dead_mutex);
	if (!(info->num_philo % 2) && (info->die_time < info->eat_time * 2
			|| info->die_time < info->eat_time + info->sleep_time))
		return (1);
	else if (info->num_philo == 1)
		return (1);
	else if (info->num_philo % 2 && (info->die_time < info->eat_time * 3
			|| info->die_time < info->eat_time + info->sleep_time))
		return (1);
	return (0);
}

static void	check_dead(t_info *info, t_philo *philo, int *i, int flag)
{
	unsigned long long	now;

	*i = 0;
	while (*i < info->num_philo)
	{
		now = get_time();
		pthread_mutex_lock(&info->eat_mutex);
		if ((now - philo[*i].eat_time) >= info->die_time && flag)
		{
			print_noeat(&philo[*i], "dead");
			info->end = 1;
			pthread_mutex_unlock(&info->eat_mutex);
			break ;
		}
		pthread_mutex_unlock(&info->eat_mutex);
		(*i)++;
	}
}

void	check_finish(t_info *info, t_philo *philo)
{
	int					i;
	int					flag;

	i = 0;
	flag = check_flag(info);
	while (!info->end)
	{
		if (i == 0)
			pthread_mutex_unlock(&info->dead_mutex);
		pthread_mutex_lock(&info->dead_mutex);
		if (info->num_philo == info->num_phil_end)
		{
			info->end = 1;
			pthread_mutex_unlock(&info->dead_mutex);
			break ;
		}
		check_dead(info, philo, &i, flag);
		pthread_mutex_unlock(&info->dead_mutex);
		usleep(100);
	}
}
