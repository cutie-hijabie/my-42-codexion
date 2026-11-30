/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_config.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hahel <hayat.ahel@learner.42.tech>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:12:02 by hahel             #+#    #+#             */
/*   Updated: 2026/11/30 22:13:44 by hahel            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../include/codexion.h"
#include <stdbool.h>
#include <string.h>

static bool	parse_scheduler(const char *str, t_scheduler *out)
{
	if (strcmp(str, "fifo") && strcmp(str, "edf"))
		return (false);
	if (!strcmp(str, "fifo"))
		*out = SCHEDULER_FIFO;
	else
		*out = SCHEDULER_EDF;
	return (true);
}

static bool	parse_fields(char **argv, int *out)
{
	int	i;

	i = 0;
	while (i < 7)
	{
		if (!parse_number(argv[i + 1], &out[i]))
			return (false);
		i++;
	}
	return (true);
}
