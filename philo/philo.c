/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seongmip <seongmip@student.42gyeongsa      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/13 17:31:05 by seongmip          #+#    #+#             */
/*   Updated: 2025/01/24 16:44:57 by seongmip         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	destroy_mutex(t_info *info)
{
	int	i;

	i = 0;
	while (i < info->num_philo)
		pthread_mutex_destroy(&(info->forks_mutex[i++]));
	pthread_mutex_destroy(&(info->dead_mutex));
	pthread_mutex_destroy(&(info->eat_mutex));
	pthread_mutex_destroy(&(info->print_mutex));
	free(info->forks_mutex);
	free(info->philo);
}

int	main(int argc, char **argv)
{
	int			i;
	int			argv_num[6];
	t_info		info;

	if (argc < 5 || argc > 6)
		return (1);
	i = 1;
	while (i < argc)
	{
		argv_num[i] = ft_atoi(argv[i]);
		if (argv_num[i] == 0)
			return (1);
		i++;
	}
	if (init_info(&info, argc, argv_num) == 1)
		return (1);
	if (thread_run(&info) == 1)
		return (1);
	destroy_mutex(&info);
	return (0);
}
