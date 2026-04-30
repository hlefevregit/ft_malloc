/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   malloc_free.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hugo <hugo@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 14:00:00 by hugo              #+#    #+#             */
/*   Updated: 2026/04/28 14:00:00 by hugo             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "malloc.h"

static int	zone_is_empty(t_heap *zone)
{
	t_block	*block;

	block = (t_block *)(zone + 1);
	while (block)
	{
		if (!block->free)
			return (0);
		block = block->next;
	}
	return (1);
}

static void	free_large(void *ptr)
{
	t_heap	*zone;
	t_heap	*prev;
	t_block	*block;

	zone = g_alloc_heap.large;
	prev = NULL;
	while (zone)
	{
		block = (t_block *)(zone + 1);
		if ((void *)(block + 1) == ptr)
		{
			if (prev)
				prev->next = zone->next;
			else
				g_alloc_heap.large = zone->next;
			munmap(zone, zone->total_size);
			return ;
		}
		prev = zone;
		zone = zone->next;
	}
}

static void	release_empty_zone(t_heap **list, t_heap *zone)
{
	t_heap	*cur;
	t_heap	*prev;

	cur = *list;
	prev = NULL;
	while (cur)
	{
		if (cur == zone)
		{
			if (prev)
				prev->next = cur->next;
			else
				*list = cur->next;
			munmap(zone, zone->total_size);
			return ;
		}
		prev = cur;
		cur = cur->next;
	}
}

void	free(void *ptr)
{
	t_block	*block;
	t_heap	*zone;

	if (!ptr)
		return ;

	zone = g_alloc_heap.large;
	while (zone)
	{
		block = (t_block *)(zone + 1);
		if ((void *)(block + 1) == ptr)
		{
			free_large(ptr);
			return ;
		}
		zone = zone->next;
	}

	block = find_block_from_ptr(ptr);
	if (!block)
		return ;

	block->free = 1;
	merge_free_blocks(block);

	zone = g_alloc_heap.tiny;
	while (zone)
	{
		if (zone_is_empty(zone))
		{
			release_empty_zone(&g_alloc_heap.tiny, zone);
			return ;
		}
		zone = zone->next;
	}

	zone = g_alloc_heap.small;
	while (zone)
	{
		if (zone_is_empty(zone))
		{
			release_empty_zone(&g_alloc_heap.small, zone);
			return ;
		}
		zone = zone->next;
	}
}
