/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   malloc_realloc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hugo <hugo@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 14:00:00 by hugo              #+#    #+#             */
/*   Updated: 2026/04/28 15:06:32 by hugo             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "malloc.h"
#include <string.h>

void	*realloc(void *ptr, size_t size)
{
	t_block	*block;
	void	*new_ptr;
	size_t	aligned;
	size_t	copy_size;

	if (!ptr)
		return (malloc(size));

	if (size == 0) {
		free(ptr);
		return (NULL);
	}

	block = find_block_from_ptr(ptr);
	if (!block)
		return (NULL);

	aligned = ALIGN16(size);

	if (aligned <= block->size) {
		if (aligned < block->size)
			split_block(block, aligned);
		return (ptr);
	}

	if (block->next && block->next->free && block->size + sizeof(t_block) + block->next->size >= aligned) {
		block->size += sizeof(t_block) + block->next->size;
		block->next = block->next->next;
		if (block->next)
			block->next->prev = block;
		split_block(block, aligned);
		return (ptr);
	}

	new_ptr = malloc(size);
	if (!new_ptr)
		return (NULL);

	copy_size = block->size < size ? block->size : size;
	memcpy(new_ptr, ptr, copy_size);
	free(ptr);

	return (new_ptr);
}
