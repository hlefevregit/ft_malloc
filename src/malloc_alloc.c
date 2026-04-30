/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   malloc_alloc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hugo <hugo@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 14:00:00 by hugo              #+#    #+#             */
/*   Updated: 2026/04/28 14:00:00 by hugo             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "malloc.h"

void	*malloc(size_t size)
{
	size_t	aligned;
	t_heap	**list;
	size_t	zone_size;
	t_block	*block;
	t_heap	*new_zone;

	if (size == 0)
		return (NULL);

	aligned = ALIGN16(size);

	if (aligned <= TINY_MAX) {
		list = &g_alloc_heap.tiny;
		zone_size = get_zone_size(TINY_MAX);
	} else if (aligned <= SMALL_MAX) {
		list = &g_alloc_heap.small;
		zone_size = get_zone_size(SMALL_MAX);
	} else {
		return (alloc_large(aligned));
	}

	block = find_free_block(*list, aligned);
	if (!block) {
		new_zone = create_zone(zone_size);
		if (!new_zone)
			return (NULL);
		if (!*list)
			*list = new_zone;
		else {
			t_heap *cur = *list;
			while (cur->next)
				cur = cur->next;
			cur->next = new_zone;
		}
		block = (t_block *)(new_zone + 1);
	}

	split_block(block, aligned);
	block->free = 0;
	return (void *)(block + 1);
}
