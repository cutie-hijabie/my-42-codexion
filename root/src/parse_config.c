/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_config.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hahel <hayat.ahel@learner.42.tech>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 17:12:02 by hahel             #+#    #+#             */
/*   Updated: 2026/12/01 07:36:07 by hahel            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../include/codexion.h"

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

static bool	validate_config(int coder_count)
{
	if (coder_count < 1)
		return (false);
	if ((size_t)coder_count > SIZE_MAX / sizeof(t_coder))
		return (false);
	if ((size_t)coder_count > SIZE_MAX / sizeof(t_dongle))
		return (false);
	return (true);
}

bool	parse_config(int argc, char **argv, t_config *out)
{
	int			values[7];
	t_scheduler	scheduler;

	if (argc != 9)
		return (false);
	if (!parse_fields(argv, values))
		return (false);
	if (!validate_config(values[0]))
		return (false);
	if (!parse_scheduler(argv[8], &scheduler))
		return (false);
	out->coder_count = values[0];
	out->compiles_required = values[5];
	out->burnout_us = (int64_t)values[1] * 1000;
	out->compile_us = (int64_t)values[2] * 1000;
	out->debug_us = (int64_t)values[3] * 1000;
	out->refactor_us = (int64_t)values[4] * 1000;
	out->cooldown_us = (int64_t)values[6] * 1000;
	out->scheduler = scheduler;
	return (true);
}
