/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                #42gether                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: riael         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 17:01:09 by riael             #+#    #+#             */
/*   Updated: 2026/12/15 17:50:48 by riael            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "philo.h"

int	main(int argc, char **argv)
{

	t_waiter		waiter_data;
	t_philo			philos[200]; // todo: move 200 to header
	pthread_mutex_t doongles[200]; // todo: default 200 but overwritten at compile 

	if (ft_check_error(argc, argv) == 1)
		return (ft_print_usage());
	ft_init_waiter(&waiter_data, argv, philos) //print warning if more than 200 philos
}
