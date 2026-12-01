/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_order.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hahel <hayat.ahel@learner.42.tech>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:43:00 by hahel             #+#    #+#             */
/*   Updated: 2026/12/01 15:58:48 by hahel            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../include/codexion.h"
#include <stdbool.h>

bool	request_before(const t_request *a, const t_request *b,
		t_scheduler scheduler)
{
	if (scheduler == SCHEDULER_EDF && a->deadline_us != b->deadline_us)
		return (a->deadline_us < b->deadline_us);
	if (a->arrival_seq != b->arrival_seq)
		return (a->arrival_seq < b->arrival_seq);
	if (a->coder_id < b->coder_id)
		return (true);
	return (false);
}

void	heap_swap(t_heap *heap, int first, int second)
{
	t_request	*saved;

	saved = heap->requests[first];
	heap->requests[first] = heap->requests[second];
	heap->requests[second] = saved;
}

int	heap_best_child(const t_heap *heap, int parent, t_scheduler scheduler)
{
	int	left;
	int	right;

	left = parent * 2 + 1;
	right = left + 1;
	if (left >= heap->size)
		return (-1);
	if (right >= heap->size)
		return (left);
	if (request_before(heap->requests[right], heap->requests[left], scheduler))
		return (right);
	else
		return (left);
}
