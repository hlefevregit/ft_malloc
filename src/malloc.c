/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   malloc.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hugo <hugo@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 12:41:02 by hugo              #+#    #+#             */
/*   Updated: 2026/04/28 14:00:00 by hugo             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "malloc.h"

t_alloc_heap g_alloc_heap;

t_heap	*create_zone(size_t zone_size)
{
    t_heap  *zone;
    t_block *first_block;

    zone = mmap(NULL, zone_size,
                PROT_READ | PROT_WRITE,
                MAP_ANONYMOUS | MAP_PRIVATE,
                -1, 0);
    if (zone == MAP_FAILED)
        return (NULL);

    zone->total_size = zone_size;
    zone->next = NULL;

    first_block = (t_block *)((char *)zone + sizeof(t_heap));
    first_block->size = zone_size - sizeof(t_heap) - sizeof(t_block);
    first_block->free = 1;
    first_block->prev = NULL;
    first_block->next = NULL;

    return (zone);
}

t_block	*find_free_block(t_heap *zone, size_t size)
{
	t_block *block;

	while (zone) {
		block = (t_block *)(zone + 1);
		while (block) {
			if (block->free && block->size >= size)
				return (block);
			block = block->next;
		}
		zone = zone->next;
	}
	return (NULL);
}

static size_t   get_page_size(void)
{
#ifdef __APPLE__
    return (getpagesize());
#else
    return (sysconf(_SC_PAGESIZE));
#endif
}

static size_t   align_to_page(size_t size)
{
    size_t  page;

    page = get_page_size();
    return (ALIGN_PAGE(size, page));
}

size_t  get_zone_size(size_t alloc_max)
{
    size_t  min_size;

    min_size = sizeof(t_heap) + 100 * (sizeof(t_block) + alloc_max);
    return (align_to_page(min_size));
}

void	*alloc_large(size_t size)
{
	size_t	alloc_size;
	t_heap	*zone;
	t_block	*block;

	alloc_size = align_to_page(sizeof(t_heap) + sizeof(t_block) + size);

	zone = mmap(NULL, alloc_size, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
	if (zone == MAP_FAILED)
		return (NULL);

	zone->total_size = alloc_size;
	zone->next = NULL;

	block = (t_block *)(zone + 1);
	block->size = size;
	block->free = 0;
	block->next = NULL;
	block->prev = NULL;

	if (!g_alloc_heap.large)
		g_alloc_heap.large = zone;
	else {
		t_heap *cur = g_alloc_heap.large;
		while (cur->next)
			cur = cur->next;
		cur->next = zone;
	}
	return ((void *)(block + 1));
}

void split_block(t_block *block, size_t size)
{
    t_block *new_block;
    size_t   remainder;

    remainder = block->size - size - sizeof(t_block);

    if (block->size < size + sizeof(t_block) + 1)
        return ;

    new_block = (t_block *)((char *)(block + 1) + size);

    new_block->size = remainder;
    new_block->free = 1;
    new_block->prev = block;
    new_block->next = block->next;

    if (block->next)
        block->next->prev = new_block;

    block->next = new_block;
    block->size = size;
}

t_block	*find_block_from_ptr(void *ptr)
{
	t_heap	*zone;
	t_block	*block;

	if (!ptr)
		return (NULL);

	zone = g_alloc_heap.tiny;
	while (zone) {
		block = (t_block *)(zone + 1);
		while (block) {
			if ((void *)(block + 1) == ptr)
				return (block);
			block = block->next;
		}
		zone = zone->next;
	}

	zone = g_alloc_heap.small;
	while (zone) {
		block = (t_block *)(zone + 1);
		while (block) {
			if ((void *)(block + 1) == ptr)
				return (block);
			block = block->next;
		}
		zone = zone->next;
	}

	zone = g_alloc_heap.large;
	while (zone) {
		block = (t_block *)(zone + 1);
		if ((void *)(block + 1) == ptr)
			return (block);
		zone = zone->next;
	}

	return (NULL);
}

void	merge_free_blocks(t_block *block)
{
	if (block->next && block->next->free) {
		block->size += sizeof(t_block) + block->next->size;
		block->next = block->next->next;
		if (block->next)
			block->next->prev = block;
	}
	if (block->prev && block->prev->free) {
		block->prev->size += sizeof(t_block) + block->size;
		block->prev->next = block->next;
		if (block->next)
			block->next->prev = block->prev;
	}
}
