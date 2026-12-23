/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_hex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/19 09:53:33 by yaabed            #+#    #+#             */
/*   Updated: 2026/10/19 09:53:37 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	print_hex_xx(unsigned int num, char *base)
{
	int	count;
	int	numder;

	if (num == 0)
	{
		write(1, &base[0], 1);
		return (1);
	}
	count = 0;
	if (num > 0)
	{
		count += print_hex_ptr(num / 16, base);
		numder = num % 16;
		count += write(1, &base[numder], 1);
	}
	return (count);
}

int	ft_print_hex(va_list arg, char version)
{
	unsigned int	number;
	int				count;

	number = va_arg(arg, unsigned int);
	if (version == 'x')
		count = print_hex_xx(number, "0123456789abcdef");
	else
		count = print_hex_xx(number, "0123456789ABCDEF");
	return (count);
}
