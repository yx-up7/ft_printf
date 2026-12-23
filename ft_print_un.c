/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_un.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yaabed <yaabed@student.42amman.com>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/15 10:55:29 by yaabed            #+#    #+#             */
/*   Updated: 2026/10/15 14:50:18 by yaabed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	numder_bytes(unsigned int num)
{
	int	count;

	count = 0;
	while (num > 0)
	{
		num = num / 10;
		count++;
	}
	return (count);
}

static void	print_nub(unsigned int nb, int fd)
{
	char	numder;

	if (nb > 0)
	{
		print_nub(nb / 10, fd);
		numder = nb % 10 + '0';
		write(fd, &numder, 1);
	}
}

int	ft_putnbr_unsinged_fd(unsigned int n, int fd)
{
	int	count;

	count = 0;
	if (n == 0)
	{
		write(fd, "0", 1);
		count = 1;
	}
	else
	{
		print_nub(n, fd);
		count += numder_bytes(n);
	}
	return (count);
}

int	ft_print_un(va_list arg)
{
	unsigned int	number;

	number = va_arg(arg, unsigned int);
	return (ft_putnbr_unsinged_fd(number, 1));
}
