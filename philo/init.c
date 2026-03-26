/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seongmip <seongmip@student.42gyeongsa      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 16:46:07 by seongmip          #+#    #+#             */
/*   Updated: 2025/01/24 16:46:08 by seongmip         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	alloc_philos_forks(t_info *info)
{
	info->philo = (t_philo *)malloc(sizeof(t_philo) * info->num_philo);
	if (info->philo == NULL)
		return (1);
	info->forks_mutex = (pthread_mutex_t *)malloc(sizeof(pthread_mutex_t)
			* info->num_philo);
	if (info->forks_mutex == NULL)
	{
		free(info->philo);
		free(info->forks_mutex);
		return (1);
	}
	return (0);
}

static int	init_philos_forks(t_info *info)
{
	int	i;

	i = 0;
	while (i < info->num_philo)
	{
		info->philo[i].num = i + 1;
		info->philo[i].quota = 0;
		info->philo[i].eat_cnt = 0;
		info->philo[i].info = info;
		info->philo[i].l_fork = &(info->forks_mutex[i]);
		info->philo[i].r_fork = &(info->forks_mutex[(i + 1) % info->num_philo]);
		info->philo[i].tid = 0;
		if (pthread_mutex_init(info->forks_mutex + i, NULL) != 0)
			return (1);
		i++;
	}
	return (0);
}

static int	init_pth_mutex(t_info *info)
{
	if (pthread_mutex_init(&(info->print_mutex), NULL) != 0)
		return (1);
	if (pthread_mutex_init(&(info->dead_mutex), NULL) != 0)
		return (1);
	if (pthread_mutex_init(&(info->eat_mutex), NULL) != 0)
		return (1);
	return (0);
}

int	init_info(t_info *info, int argc, int *argv_num)
{
	info->num_philo = argv_num[1];
	info->die_time = argv_num[2];
	info->eat_time = argv_num[3];
	info->sleep_time = argv_num[4];
	if (argc != 6)
		info->num_must_eat = -1;
	else
		info->num_must_eat = argv_num[5];
	info->num_phil_end = 0;
	info->end = 0;
	if (alloc_philos_forks(info) == 1)
		return (1);
	if (init_philos_forks(info) == 1)
		return (1);
	if (init_pth_mutex(info) != 0)
		return (1);
	return (0);
}
