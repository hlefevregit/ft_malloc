/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   malloc.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hugo <hugo@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 12:35:36 by hugo              #+#    #+#             */
/*   Updated: 2026/04/28 13:49:48 by hugo             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <string.h>


#define ALIGN16(x)  (((x) + 15) & ~15)

// Dans malloc.h
#define HEAP_SIZE   ALIGN16(sizeof(t_heap))
#define BLOCK_SIZE  ALIGN16(sizeof(t_block))
#define TINY_MAX    128
#define SMALL_MAX   1024
#define TINY_ZONE   (ALIGN16(BLOCK_SIZE + TINY_MAX) * 100)
#define SMALL_ZONE  (ALIGN16(BLOCK_SIZE + SMALL_MAX) * 100)


typedef struct s_block
{
	size_t			size;
	size_t 			free;
	struct s_block* next;
	struct s_block* prev;
} t_block;

typedef struct s_heap
{
	struct s_heap* 	next;
	size_t 			total_size;
	size_t 			free_size;
	size_t			_padding;
} t_heap;

typedef struct s_alloc_heap
{
	t_heap	*tiny;
	t_heap	*small;
	t_heap	*large;
} t_alloc_heap;

extern t_alloc_heap g_alloc_heap;

// malloc.c - helpers
void		*alloc_large(size_t size);
t_block		*find_free_block(t_heap *zone, size_t size);
t_block		*find_block_from_ptr(void *ptr);
void		split_block(t_block *block, size_t size);
void		merge_free_blocks(t_block *block);

// malloc_alloc.c
void		*malloc(size_t size);

// malloc_free.c
void		free(void *ptr);

// malloc_realloc.c
void		*realloc(void *ptr, size_t size);

// utils.c

void		show_alloc_mem(void);