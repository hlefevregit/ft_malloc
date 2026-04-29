/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   malloc_free.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hugo <hugo@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 14:00:00 by hugo              #+#    #+#             */
/*   Updated: 2026/04/28 15:06:32 by hugo             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "malloc.h"

void	free(void *ptr)
{
	t_block *block;

	if (!ptr)
		return ;

	block = find_block_from_ptr(ptr);
	if (!block)
		return ;

	block->free = 1;
	merge_free_blocks(block);
}
