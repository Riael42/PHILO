/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_usage.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: riael <#42gether | home@42berlin>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/11/20 16:18:02 by riael             #+#    #+#             */
/*   Updated: 2026/12/23 08:38:00 by riael            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_print_usage(void)
{
	printf("|Usage: ./philosophers number_of_coders time_to_burnout      |\n"
	       "|              time_to_compile time_to_debug time_to_refactor  |\n"
	       "|              number_of_compiles dongle_cooldown scheduler     |\n"
	       "|                                                              |\n"
	       "|number_of_coders:    number of coders and number of dongles   |\n"
	       "|time_to_burnout:     ms before a coder burns out w/o compile  |\n"
	       "|time_to_compile:     ms to compile (holds two dongles)        |\n"
	       "|time_to_debug:       ms spent debugging                       |\n"
	       "|time_to_refactor:    ms spent refactoring, then recompiles    |\n"
	       "|number_of_compiles:  compiles required before simulation stops|\n"
	       "|dongle_cooldown:     ms a dongle is unavailable after release |\n"
	       "|scheduler:           fifo or edf (FIFO or Earliest Deadline)  |\n"
	       "|                                                              |\n");
	return (0);
}
