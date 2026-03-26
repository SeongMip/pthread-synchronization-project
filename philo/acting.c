/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   acting.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seongmip <seongmip@student.42gyeongsa      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 19:00:06 by seongmip          #+#    #+#             */
/*   Updated: 2025/01/31 19:04:24 by seongmip         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	philo_take_forks(t_philo *p)
{
	pthread_mutex_lock(&p->info->dead_mutex);
	if (p->info->end)
		return (1);
	pthread_mutex_unlock(&p->info->dead_mutex);
	pthread_mutex_lock(p->l_fork);
	print_noeat(p, "has left fork");
	if (p->r_fork == p->l_fork)
	{
		pthread_mutex_unlock(p->l_fork);
		return (1);
	}
	pthread_mutex_lock(p->r_fork);
	print_noeat(p, "has right fork");
	if (p->info->end)
	{
		pthread_mutex_unlock(p->r_fork);
		pthread_mutex_unlock(p->l_fork);
		return (1);
	}
	return (0);
}

static int	wait_eat(t_philo *p)
{
	while (get_time() - p->eat_time < p->info->eat_time)
	{
		pthread_mutex_lock(&p->info->dead_mutex);
		if (p->info->end)
		{
			pthread_mutex_unlock(p->r_fork);
			pthread_mutex_unlock(p->l_fork);
			pthread_mutex_unlock(&p->info->dead_mutex);
			return (1);
		}
		pthread_mutex_unlock(&p->info->dead_mutex);
		usleep(100);
	}
	return (0);
}

int	philo_eat(t_philo *p)
{
	if (print_eat(p, "is eating", 1))
		return (1);
	pthread_mutex_lock(&p->info->eat_mutex);
	p->eat_time = get_time();
	(p->eat_cnt)++;
	if (p->eat_cnt == p->info->num_must_eat && p->quota == 0)
	{
		p->quota = 1;
		p->info->num_phil_end++;
	}
	pthread_mutex_unlock(&p->info->eat_mutex);
	if (wait_eat(p))
		return (1);
	if (p->quota == 1)
	{
		pthread_mutex_unlock(p->r_fork);
		pthread_mutex_unlock(p->l_fork);
		return (1);
	}
	pthread_mutex_unlock(p->r_fork);
	pthread_mutex_unlock(p->l_fork);
	return (0);
}

int	philo_sleep(t_philo *p)
{
	unsigned long long	slp_start_time;

	slp_start_time = get_time();
	pthread_mutex_lock(&p->info->dead_mutex);
	if (p->info->end)
		return (1);
	pthread_mutex_unlock(&p->info->dead_mutex);
	print_noeat(p, "is sleeping");
	while (get_time() - slp_start_time < p->info->sleep_time)
	{
		pthread_mutex_lock(&p->info->dead_mutex);
		if (p->info->end)
		{
			pthread_mutex_unlock(&p->info->dead_mutex);
			return (1);
		}
		pthread_mutex_unlock(&p->info->dead_mutex);
		usleep(100);
	}
	return (0);
}

int	philo_think(t_philo *p)
{
	unsigned long long	thk_start_time;
	unsigned long long	now;

	thk_start_time = get_time();
	print_noeat(p, "is thinking");
	now = get_time();
	while (now - thk_start_time < p->info->die_time
		- p->info->eat_time - p->info->sleep_time)
	{
		now = get_time();
		pthread_mutex_lock(&p->info->dead_mutex);
		if (p->info->end)
		{
			pthread_mutex_unlock(&p->info->dead_mutex);
			return (1);
		}
		pthread_mutex_unlock(&p->info->dead_mutex);
		usleep(100);
	}
	return (0);
}
