/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   malloc_alloc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hugo <hugo@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 14:00:00 by hugo              #+#    #+#             */
/*   Updated: 2026/04/28 15:06:32 by hugo             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "malloc.h"
#include <sys/mman.h>

void	*malloc(size_t size)
{
	size_t	aligned;
	t_heap	**list;
	size_t	zone_size;
	t_block	*block;
	t_heap	*new_zone;

	if (size == 0) {
		return (NULL);
	}

	aligned = ALIGN16(size);

	if (aligned <= TINY_MAX) {
		list = &g_alloc_heap.tiny;
		zone_size = TINY_ZONE;
	} else if (aligned <= SMALL_MAX) {
		list = &g_alloc_heap.small;
		zone_size = SMALL_ZONE;
	} else {
		return (alloc_large(aligned));
	}

	block = find_free_block(*list, aligned);
	if (!block) {
		void *ptr = mmap(NULL, zone_size,
				PROT_READ | PROT_WRITE,
				MAP_ANONYMOUS | MAP_PRIVATE,
				-1, 0);
		if (ptr == MAP_FAILED)
			return (NULL);
		new_zone = (t_heap *)ptr;
		new_zone->total_size = zone_size;
		new_zone->next = NULL;

		t_block *first_block = (t_block *)((char *)new_zone + sizeof(t_heap));
		first_block->size = zone_size - sizeof(t_heap) - sizeof(t_block);
		first_block->free = 1;
		first_block->prev = NULL;
		first_block->next = NULL;

		if (!*list)
			*list = new_zone;
		else {
			t_heap *cur = *list;
			while (cur->next)
				cur = cur->next;
			cur->next = new_zone;
		}
		block = first_block;
	}

	split_block(block, aligned);
	block->free = 0;
	return (void *)(block + 1);
}
