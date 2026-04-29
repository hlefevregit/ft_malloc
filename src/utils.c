/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hugo <hugo@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 13:31:15 by hugo              #+#    #+#             */
/*   Updated: 2026/04/28 13:32:53 by hugo             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include "malloc.h"

static void     ft_putchar(char c)
{
	write(1, &c, 1);
}

static void     ft_putstr(const char *str)
{
	while (*str)
		ft_putchar(*str++);
}

// Affiche un size_t en décimal
static void     ft_putnbr(size_t n)
{
	if (n >= 10)
		ft_putnbr(n / 10);
	ft_putchar('0' + (n % 10));
}

// Affiche un pointeur en hexadécimal : "0x1A2B3C..."
static void     ft_puthex(unsigned long n)
{
	char    *base = "0123456789ABCDEF";

	ft_putstr("0x");
	if (n == 0)
	{
		ft_putchar('0');
		return ;
	}
	// Trouver le bon nombre de chiffres
	unsigned long   tmp = n;
	int             digits = 0;
	while (tmp)
	{
		digits++;
		tmp >>= 4;
	}
	// Afficher de gauche à droite
	while (digits--)
		ft_putchar(base[(n >> (digits * 4)) & 0xF]);
}

// Affiche tous les blocs occupés d'une liste de zones
static size_t   show_zone(t_heap *zone, const char *label)
{
    t_block         *block;
    size_t          total;
    unsigned long   start;
    unsigned long   end;

    total = 0;
    while (zone)
    {
        ft_putstr(label);
        ft_putstr(" : ");
        ft_puthex((unsigned long)zone);
        ft_putchar('\n');

        block = (t_block *)(zone + 1);
        while (block)
        {
            if (!block->free)
            {
                start = (unsigned long)(block + 1);
                end   = start + block->size;

                ft_puthex(start);
                ft_putstr(" - ");
                ft_puthex(end);
                ft_putstr(" : ");
                ft_putnbr(block->size);
                ft_putstr(" bytes\n");

                total += block->size;
            }
            block = block->next;
        }
        zone = zone->next;
    }
    return (total);
}

void    show_alloc_mem(void)
{
    size_t  total;

    total = 0;
    total += show_zone(g_alloc_heap.tiny,  "TINY");
    total += show_zone(g_alloc_heap.small, "SMALL");
    total += show_zone(g_alloc_heap.large, "LARGE");

    ft_putstr("Total : ");
    ft_putnbr(total);
    ft_putstr(" bytes\n");
}