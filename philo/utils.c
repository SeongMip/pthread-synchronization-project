/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seongmip <seongmip@student.42gyeongsa      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 19:00:15 by seongmip          #+#    #+#             */
/*   Updated: 2025/01/28 19:00:16 by seongmip         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	is_dead(char *str)
{
	int	flag;

	flag = 0;
	if (str[0] == 'd')
		flag++;
	if (str[1] == 'e')
		flag++;
	if (str[2] == 'a')
		flag++;
	if (str[3] == 'd')
		flag++;
	if (flag == 4)
		return (0);
	return (1);
}

int	print_eat(t_philo *p, char *str, int i)
{
	pthread_mutex_lock(&(p->info->print_mutex));
	if (p->info->end)
	{
		if (i == 1)
		{
			pthread_mutex_unlock(p->l_fork);
			pthread_mutex_unlock(p->r_fork);
			pthread_mutex_unlock((&p->info->print_mutex));
		}
		return (1);
	}
	if (is_dead(str) == 0)
	{
		printf("%llu\t%d\t%s\t[1]\n",
			get_time() - p->info->start_time, p->num, str);
		return (0);
	}
	printf("%llu\t%d\t%s\t[%d]\n",
		get_time() - p->info->start_time, p->num, str, p->eat_cnt);
	pthread_mutex_unlock((&p->info->print_mutex));
	return (0);
}

int	print_noeat(t_philo *p, char *str)
{
	pthread_mutex_lock(&(p->info->print_mutex));
	printf("%llu\t%d\t%s\t\n",
		get_time() - p->info->start_time, p->num, str);
	pthread_mutex_unlock(&(p->info->print_mutex));
	return (0);
}

unsigned long long	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

int	ft_atoi(const char *str)
{
	unsigned int	rtn;
	int				sign;

	rtn = 0;
	sign = 1;
	while (*str == ' ' || (*str >= '\t' && *str <= '\r'))
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	while (*str >= '0' && *str <= '9')
	{
		rtn = 10 * rtn + (*str - '0');
		str++;
	}
	return ((int)rtn * sign);
}
