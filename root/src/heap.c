/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hahel <hayat.ahel@learner.42.tech>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:08:34 by hahel             #+#    #+#             */
/*   Updated: 2026/12/01 18:35:42 by hahel            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"
#include <stdbool.h>

static void	heap_up(t_heap *heap, int index, t_scheduler scheduler)
{
	int	parent;

	while (index > 0)
	{
		parent = (index - 1) / 2;
		if (!request_before(heap->requests[index], heap->requests[parent],
				scheduler))
			return ;
		heap_swap(heap, index, parent);
		index = parent;
	}
}

static void	heap_down(t_heap *heap, t_scheduler scheduler)
{
	int	index;
	int	child;

	index = 0;
	while (true)
	{
		child = heap_best_child(heap, index, scheduler);
		if (child == -1)
			return ;
		if (!request_before(heap->requests[child], heap->requests[index],
				scheduler))
			return ;
		heap_swap(heap, child, index);
		index = child;
	}
}

bool	heap_push(t_heap *heap, t_request *request, t_scheduler scheduler)
{
	int	index;

	if (heap->size < 2)
		return (false);
}
