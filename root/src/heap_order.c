/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_order.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hahel <hayat.ahel@learner.42.tech>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:43:00 by hahel             #+#    #+#             */
/*   Updated: 2026/12/01 10:52:13 by hahel            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../include/codexion.h"
#include <stdbool.h>

bool	request_before(const t_request *a, const t_request *b,
		t_scheduler scheduler)
{
	if (scheduler == SCHEDULER_EDF && a->deadline_us != b->deadline_us)
		return (true);
	if (a->deadline_us < b->deadline_us)
		return (true);
	else
		return (false);
}
