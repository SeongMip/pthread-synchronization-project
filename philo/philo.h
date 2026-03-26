/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: seongmip <seongmip@student.42gyeongsa      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/08 14:27:44 by seongmip          #+#    #+#             */
/*   Updated: 2025/02/08 14:27:45 by seongmip         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>
# include <pthread.h>
# include <string.h>

typedef struct s_philo
{
	int						num;
	int						quota;
	int						eat_cnt;
	unsigned long long		eat_time;
	struct s_info			*info;
	pthread_mutex_t			*r_fork;
	pthread_mutex_t			*l_fork;
	pthread_t				tid;
}							t_philo;

typedef struct s_info
{
	int						num_philo;
	unsigned long long		die_time;
	unsigned long long		eat_time;
	unsigned long long		sleep_time;
	int						num_must_eat;
	int						num_phil_end;
	int						end;
	unsigned long long		start_time;
	pthread_mutex_t			dead_mutex;
	pthread_mutex_t			eat_mutex;
	pthread_mutex_t			print_mutex;
	pthread_mutex_t			*forks_mutex;
	t_philo					*philo;
}							t_info;

int					ft_atoi(const char *str);
int					init_info(t_info *info, int argc, int *argv_num);
int					thread_run(t_info *info);
int					philo_sleep(t_philo *p);
int					philo_think(t_philo *p);
int					philo_eat(t_philo *p);
int					philo_take_forks(t_philo *p);
unsigned long long	get_time(void);
int					print_eat(t_philo *p, char *str, int i);
int					print_noeat(t_philo *p, char *str);
void				check_finish(t_info *info, t_philo *philo);

#endif
