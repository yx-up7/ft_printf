/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_ptr.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 09:53:53 by yaabed            #+#    #+#             */
/*   Updated: 2026/10/19 09:53:55 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_hex_ptr(uintptr_t addreas, char *base)
{
	int	count;
	int	numder;

	count = 0;
	if (addreas > 0)
	{
		count += print_hex_ptr(addreas / 16, base);
		numder = addreas % 16;
		count += write(1, &base[numder], 1);
	}
	return (count);
}

int	ft_print_ptr(va_list arg)
{
	uintptr_t	addreas;
	void		*pointer;
	int			count;

	count = 0;
	pointer = va_arg(arg, void *);
	if (pointer == NULL)
	{
		count = write(1, "(nil)", 5);
	}
	else
	{
		addreas = (uintptr_t) pointer;
		count = write(1, "0x", 2);
		count += print_hex_ptr(addreas, "0123456789abcdef");
	}
	return (count);
}
