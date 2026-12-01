/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hahel <hayat.ahel@learner.42.tech>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 08:06:14 by hahel             #+#    #+#             */
/*   Updated: 2026/12/01 10:37:32 by hahel            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../include/codexion.h"

bool	time_now(int64_t *out_us)
{
	struct timespec	sample;
	int64_t			extra_us;

	if (clock_gettime(CLOCK_MONOTONIC, &sample))
		return (false);
	extra_us = sample.tv_nsec / 1000;
	if (sample.tv_sec > (INT64_MAX - extra_us) / 1000000)
		return (false);
	*out_us = sample.tv_sec * 1000000 + extra_us;
	return (true);
}

bool	time_add(int64_t timestamp_us, int64_t duration_us, int64_t *out_us)
{
	if (timestamp_us < 0 || duration_us < 0)
		return (false);
	if (duration_us > INT64_MAX - timestamp_us)
		return (false);
	*out_us = timestamp_us + duration_us;
	return (true);
}

void	pause_until(int64_t now_us, int64_t finish_us)
{
	int64_t	remaining_us;

	if (now_us >= finish_us)
		return ;
	remaining_us = finish_us - now_us;
	if (remaining_us > 250)
		remaining_us = 250;
	usleep(remaining_us);
}

int64_t	elapsed_ms(int64_t now_us, int64_t start_us)
{
	if (now_us <= start_us)
		return (0);
	return ((now_us - start_us) / 1000);
}
